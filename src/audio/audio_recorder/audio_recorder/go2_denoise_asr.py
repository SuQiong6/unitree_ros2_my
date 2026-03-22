import argparse
import threading
import sys
import select
import termios
import tty
from pathlib import Path
import struct
import torch

import numpy as np
import rclpy
from rclpy.node import Node
from unitree_go.msg import AudioData


class AudioRecorder(Node):
    def __init__(self, topic: str):
        super().__init__("audiosender_recorder")
        self._lock = threading.Lock()
        self._pkts: list[bytes] = []
        self._bytes_total = 0
        self._stop = threading.Event()

        self.create_subscription(AudioData, topic, self._cb, 10)
        self.get_logger().info(
            f"Subscribed: {topic}. Recording... (press 'b' OR Enter to stop)"
        )

    def _cb(self, msg: AudioData):
        pkt = bytes(msg.data)
        with self._lock:
            self._pkts.append(pkt)
            self._bytes_total += len(pkt)

    def stop(self):
        self._stop.set()

    def stopped(self):
        return self._stop.is_set()

    def dump(self):
        with self._lock:
            return list(self._pkts), self._bytes_total


# ---------- stop triggers: b or Enter (no pynput) ----------
def wait_keypress_b(stop_event, stop_fn, target_key="b"):
    """Linux TTY: press 'b' to stop (no Enter needed). Exits when stop_event is set."""
    if not sys.stdin.isatty():
        return
    fd = sys.stdin.fileno()
    old = termios.tcgetattr(fd)
    try:
        tty.setcbreak(fd)
        while not stop_event.is_set():
            r, _, _ = select.select([sys.stdin], [], [], 0.1)
            if r:
                ch = sys.stdin.read(1)
                if ch == target_key:
                    stop_fn()
                    stop_event.set()
                    break
    finally:
        termios.tcsetattr(fd, termios.TCSADRAIN, old)


def wait_enter(stop_fn):
    """Always works: press Enter to stop."""
    try:
        input()  # 等待回车
        stop_fn()
    except Exception:
        pass


def save_packetized(pkts: list[bytes], path: Path):
    """
    保存为自定义包格式： [u32_len][bytes]...
    不丢 msg 边界。
    """
    with path.open("wb") as f:
        for p in pkts:
            f.write(struct.pack("<I", len(p)))
            f.write(p)


def try_decode_opus(pkts: list[bytes], out_wav: Path):
    """
    尝试把每个 ROS msg.data 当作一个 Opus packet 解码。
    成功写 wav 并返回 (sr, channels, pcm_int16)。
    """
    import opuslib
    import soundfile as sf

    channels = 1

    for sr in (16000, 24000, 48000):
        try:
            dec = opuslib.Decoder(sr, channels)
            frame_size = int(sr * 0.12)  # 120ms upper bound
            pcm_chunks = []
            for p in pkts:
                pcm_b = dec.decode(p, frame_size, decode_fec=False)
                pcm_i16 = np.frombuffer(pcm_b, dtype="<i2")
                pcm_chunks.append(pcm_i16)

            pcm = (
                np.concatenate(pcm_chunks)
                if pcm_chunks
                else np.zeros((0,), dtype=np.int16)
            )

            if pcm.size < sr * 0.2:
                continue
            if np.std(pcm.astype(np.float32)) < 200:
                continue

            out_wav.parent.mkdir(parents=True, exist_ok=True)
            sf.write(str(out_wav), pcm, sr, subtype="PCM_16")
            return sr, channels, pcm
        except Exception:
            continue

    return None


# ---------- denoise + enhance ----------
def enhance_voice(pcm_i16: np.ndarray, sr: int) -> np.ndarray:
    """
    输入 int16 mono，输出 float32 [-1, 1] 的增强音频
    """
    from scipy import signal

    x = pcm_i16.astype(np.float32) / 32768.0

    # highpass remove motor rumble
    b, a = signal.butter(2, 80.0 / (sr / 2), btype="highpass")
    x = signal.lfilter(b, a, x)

    # spectral denoise (optional)
    try:
        import noisereduce as nr

        n = max(1, min(len(x) // 4, int(sr * 0.5)))
        noise_clip = x[:n]
        x = nr.reduce_noise(
            y=x, sr=sr, y_noise=noise_clip, stationary=True, prop_decrease=1.0
        )
    except Exception:
        pass

    # light compressor + normalize
    thr_db = -26.0
    ratio = 3.0
    makeup_db = 6.0
    thr = 10 ** (thr_db / 20)
    absx = np.abs(x)
    over = absx > thr
    y = np.copy(x)
    y[over] = np.sign(x[over]) * (thr + (absx[over] - thr) / ratio)
    y *= 10 ** (makeup_db / 20)

    # RMS normalize to about -18 dBFS
    eps = 1e-9
    rms = np.sqrt(np.mean(y**2) + eps)
    cur_db = 20 * np.log10(rms + eps)
    gain = 10 ** ((-18.0 - cur_db) / 20)
    y *= gain

    return np.clip(y, -1.0, 1.0).astype(np.float32)


# ---------- ASR ----------
def asr_zh(audio_f32: np.ndarray, sr: int, model_size: str):
    """
    audio_f32: mono float32 [-1,1]
    """
    from scipy import signal

    # resample to 16k for whisper models
    if sr != 16000:
        audio_16k = signal.resample_poly(audio_f32, 16000, sr).astype(np.float32)
    else:
        audio_16k = audio_f32.astype(np.float32)

    # faster-whisper first
    try:
        raise RuntimeError("skip faster-whisper on Jetson")  # 强制跳过
        from faster_whisper import WhisperModel

        model = WhisperModel(model_size, device="auto", compute_type="auto")
        segments, _info = model.transcribe(
            audio_16k,
            language="zh",
            task="transcribe",
            vad_filter=True,
            beam_size=5,
        )
        return "".join([s.text for s in segments]).strip()
    except Exception as e_fw:
        print(f"[WARN] faster-whisper unavailable: {e_fw}")

    # openai-whisper fallback
    try:
        import whisper

        print("[ASR] loading model...")
        # model = whisper.load_model(model_size)
        model = whisper.load_model(
            model_size, device="cuda" if torch.cuda.is_available() else "cpu"
        )
        # result = model.transcribe(
        #     audio_16k, language="zh", task="transcribe", fp16=False
        # )
        print("[ASR] transcribing...")
        result = model.transcribe(
            audio_16k, language="zh", task="transcribe", fp16=False
        )
        return (result.get("text") or "").strip()
    except Exception as e_w:
        raise RuntimeError(f"ASR failed: {e_w}")


def to_simplified(text: str) -> str:
    try:
        from opencc import OpenCC

        return OpenCC("t2s").convert(text)
    except Exception:
        return text


def safe_shutdown():
    try:
        if rclpy.ok():
            rclpy.shutdown()
    except Exception:
        pass


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--topic", default="/audiosender")
    parser.add_argument("--outdir", default="./audio_out")
    parser.add_argument(
        "--model", default="small", help="tiny/base/small/medium/large-v3"
    )
    args = parser.parse_args()

    rclpy.init()
    node = AudioRecorder(args.topic)

    # stop listeners
    # stop_event = threading.Event()

    # t_b = threading.Thread(
    #     target=wait_keypress_b, args=(stop_event, node.stop), daemon=True
    # )
    # t_b.start()
    # t_enter = threading.Thread(target=wait_enter, args=(node.stop,), daemon=True)
    # t_enter.start()

    fd = None
    old = None
    use_tty = sys.stdin.isatty()

    try:
        if use_tty:
            fd = sys.stdin.fileno()
            old = termios.tcgetattr(fd)
            tty.setcbreak(fd)  # 主线程设置，主线程恢复
        while rclpy.ok() and not node.stopped():
            rclpy.spin_once(node, timeout_sec=0.1)
            # 非阻塞检查键盘
            if use_tty:
                r, _, _ = select.select([sys.stdin], [], [], 0.0)
                if r:
                    ch = sys.stdin.read(1)
                    if ch == "b" or ch == "\n" or ch == "\r":
                        node.stop()
                        break
    except KeyboardInterrupt:
        node.stop()
    finally:
        # stop_event.set()
        # 一定恢复终端
        if use_tty and old is not None:
            termios.tcsetattr(fd, termios.TCSADRAIN, old)

        pkts, total = node.dump()

        outdir = Path(args.outdir)
        outdir.mkdir(parents=True, exist_ok=True)

        pkt_path = outdir / "audiosender.pkts"
        save_packetized(pkts, pkt_path)

        print("\nStopped.")
        print(f"  packets: {len(pkts)}")
        print(f"  bytes  : {total}")
        print(f"Saved packetized stream: {pkt_path}")

        wav_path = outdir / "decoded.wav"
        ret = try_decode_opus(pkts, wav_path)

        if ret is None:
            print(
                "[ERROR] Opus decode failed. 可能不是 Opus，或 msg.data 不是单包 Opus packet。"
            )
            print("至少已保存 audiosender.pkts，后面换解码器很好处理。")
        else:
            import soundfile as sf

            sr, ch, pcm_i16 = ret
            print(f"[OK] Decoded as Opus -> WAV: {wav_path}  (sr={sr}, ch={ch})")

            # denoise + enhance
            enhanced = enhance_voice(pcm_i16, sr)
            enh_wav = outdir / "enhanced.wav"
            sf.write(str(enh_wav), enhanced, sr, subtype="PCM_16")
            print(f"[OK] Enhanced WAV saved: {enh_wav}")

            # ASR
            print("[ASR] transcribing (zh)...")
            text = asr_zh(enhanced, sr, model_size=args.model)
            text = to_simplified(text)
            print("\n========== ASR (中文) ==========")
            print(text)
            print("================================\n")

        try:
            node.destroy_node()
        except Exception:
            pass
        safe_shutdown()


if __name__ == "__main__":
    main()

import argparse
import threading
import sys
import select
import termios
import tty
from pathlib import Path
import struct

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
        self.get_logger().info(f"Subscribed: {topic}. Recording... (press 'b' to stop)")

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


def wait_keypress_b(stop_fn):
    if not sys.stdin.isatty():
        # stdin 非 TTY 时无法单键读取：退化为 Ctrl+C 停止
        return

    fd = sys.stdin.fileno()
    old = termios.tcgetattr(fd)
    try:
        tty.setcbreak(fd)
        while True:
            r, _, _ = select.select([sys.stdin], [], [], 0.1)
            if r:
                ch = sys.stdin.read(1)
                if ch == "b":
                    stop_fn()
                    break
    finally:
        termios.tcsetattr(fd, termios.TCSADRAIN, old)


def save_packetized(pkts: list[bytes], path: Path):
    """
    保存为自定义包格式： [u32_len][bytes]...
    这样不会丢失消息边界，后面你要换解码器也容易。
    """
    with path.open("wb") as f:
        for p in pkts:
            f.write(struct.pack("<I", len(p)))
            f.write(p)


def try_decode_opus(pkts: list[bytes], out_wav: Path):
    """
    尝试把每个 ROS 消息的 data 当作 Opus packet 来解码。
    如果成功，写出 wav 并返回 (sr, channels, samples_ndarray)。
    """
    import opuslib
    import soundfile as sf

    channels = 1

    # Opus 常见输出采样率（解码器支持 8/12/16/24/48k）
    for sr in (16000, 24000, 48000):
        try:
            dec = opuslib.Decoder(sr, channels)
            frame_size = int(sr * 0.12)  # 120ms 上限，足够兜底
            pcm_chunks = []
            for p in pkts:
                # opuslib.decode 返回 PCM16LE bytes
                pcm_b = dec.decode(p, frame_size, decode_fec=False)
                pcm_i16 = np.frombuffer(pcm_b, dtype="<i2")
                pcm_chunks.append(pcm_i16)

            pcm = (
                np.concatenate(pcm_chunks)
                if pcm_chunks
                else np.zeros((0,), dtype=np.int16)
            )

            # 做个简单“像不像语音”的检查：不是全是噪声/全零就行
            if pcm.size < sr * 0.2:
                # 太短也可能是没录到
                continue
            if np.std(pcm.astype(np.float32)) < 200:  # 几乎静音
                continue

            out_wav.parent.mkdir(parents=True, exist_ok=True)
            sf.write(str(out_wav), pcm, sr, subtype="PCM_16")
            return sr, channels, pcm

        except Exception:
            continue

    return None


def play_wav_best_effort(wav_path: Path):
    try:
        import soundfile as sf
        import sounddevice as sd

        data, sr = sf.read(str(wav_path), dtype="float32", always_2d=True)
        sd.play(data, sr)
        sd.wait()
    except Exception as e:
        print(f"[WARN] Play failed (maybe no audio device / headless): {e}")
        print(f"[INFO] WAV saved at: {wav_path}")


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
    args = parser.parse_args()

    rclpy.init()
    node = AudioRecorder(args.topic)

    t = threading.Thread(target=wait_keypress_b, args=(node.stop,), daemon=True)
    t.start()

    try:
        while rclpy.ok() and not node.stopped():
            rclpy.spin_once(node, timeout_sec=0.1)
    except KeyboardInterrupt:
        node.stop()
    finally:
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
                "[ERROR] Opus decode failed. 说明它可能不是 Opus，或每条 msg.data 不是单个 Opus packet。"
            )
            print(
                "你现在至少已经把“带边界的原始包”保存下来了（audiosender.pkts），后面换解码器很好处理。"
            )
        else:
            sr, ch, _ = ret
            print(f"[OK] Decoded as Opus -> WAV: {wav_path}  (sr={sr}, ch={ch})")
            print("Playing decoded.wav ...")
            play_wav_best_effort(wav_path)

        try:
            node.destroy_node()
        except Exception:
            pass
        safe_shutdown()


if __name__ == "__main__":
    main()

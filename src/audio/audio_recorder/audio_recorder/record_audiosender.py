import threading
import argparse
import wave
from pathlib import Path

import rclpy
from rclpy.node import Node

from unitree_go.msg import AudioData


class AudioRecorder(Node):
    def __init__(self, topic: str):
        super().__init__("audiosender_recorder")

        self._lock = threading.Lock()
        self._chunks: list[bytes] = []
        self._bytes_total = 0
        self._stop_event = threading.Event()

        self._sub = self.create_subscription(AudioData, topic, self._cb, 10)
        self.get_logger().info(f"Subscribed: {topic}. Recording... (press 'b' to stop)")

    def _cb(self, msg: AudioData):
        # msg.data 通常是 sequence<uint8>
        data = bytes(msg.data)

        with self._lock:
            self._chunks.append(data)
            self._bytes_total += len(data)

    def stop(self):
        self._stop_event.set()

    def stopped(self) -> bool:
        return self._stop_event.is_set()

    def dump_raw(self) -> bytes:
        with self._lock:
            return b"".join(self._chunks)

    def stats(self):
        with self._lock:
            return len(self._chunks), self._bytes_total


def keyboard_listener(stop_fn):
    """监听键盘，按 b 立即停止（无需回车）"""
    from pynput import keyboard

    def on_press(key):
        try:
            if key.char == "b":
                stop_fn()
                return False
        except Exception:
            pass
        return True

    with keyboard.Listener(on_press=on_press) as listener:
        listener.join()


def write_wav_from_pcm16le(raw: bytes, wav_path: Path, sample_rate: int, channels: int):
    """
    以 PCM16LE 假设写 WAV（每个采样 2 字节）
    注意：如果 raw 不是 pcm16le（比如 opus/aac），这里写出的 wav 会是噪音。
    """
    wav_path.parent.mkdir(parents=True, exist_ok=True)
    with wave.open(str(wav_path), "wb") as wf:
        wf.setnchannels(channels)
        wf.setsampwidth(2)  # 16-bit
        wf.setframerate(sample_rate)
        wf.writeframes(raw)


def play_wav(wav_path: Path):
    import soundfile as sf
    import sounddevice as sd

    data, sr = sf.read(str(wav_path), dtype="float32", always_2d=True)
    sd.play(data, sr)
    sd.wait()


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--topic", default="/audiosender")
    parser.add_argument("--outdir", default="./audio_out")
    parser.add_argument("--sample_rate", type=int, default=16000)
    parser.add_argument("--channels", type=int, default=1)
    args = parser.parse_args()

    rclpy.init()
    node = AudioRecorder(args.topic)

    # 后台监听键盘 b
    t = threading.Thread(target=keyboard_listener, args=(node.stop,), daemon=True)
    t.start()

    try:
        while rclpy.ok() and not node.stopped():
            rclpy.spin_once(node, timeout_sec=0.1)
    finally:
        chunks, total = node.stats()
        raw = node.dump_raw()

        outdir = Path(args.outdir)
        outdir.mkdir(parents=True, exist_ok=True)

        raw_path = outdir / "raw.bin"
        wav_path = outdir / "out.wav"

        raw_path.write_bytes(raw)
        write_wav_from_pcm16le(raw, wav_path, args.sample_rate, args.channels)

        print(f"\nStopped.")
        print(f"  chunks: {chunks}")
        print(f"  bytes : {total}")
        print(f"Saved: {raw_path}")
        print(
            f"Wrote: {wav_path}  (assume PCM16LE, {args.sample_rate}Hz, ch={args.channels})"
        )

        print("Playing out.wav ...")
        try:
            play_wav(wav_path)
        except Exception as e:
            print(f"Play failed: {e}")
            print("你也可以用 ffplay/audacity 打开 out.wav 看看。")

        node.destroy_node()
        rclpy.shutdown()


if __name__ == "__main__":
    main()

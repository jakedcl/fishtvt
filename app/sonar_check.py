#!/usr/bin/env python3
"""Capture OpenEcho TUSS4470 frames over USB and summarize them.

Frame: 0xAA, depth u16 LE, temp i16 (x100), vDrv u16 (x100),
NUM_SAMPLES u8 samples, checksum u8 (XOR of everything after 0xAA).

Usage:
  python sonar_check.py [--port P] [--seconds 5] [--save air.npy]
  python sonar_check.py --compare air.npy water.npy

Close the OpenEcho viewer first; only one program can hold the port.
"""
import argparse
import struct
import sys
import time

import numpy as np

NUM_SAMPLES = 1800
BLINDZONE = 100
US_PER_SAMPLE = 13.2
SOUND_MPS = 1440.0  # water; use ~343 for air
FRAME_LEN = 1 + 6 + NUM_SAMPLES + 1


def idx_to_m(i, c=SOUND_MPS):
    return i * US_PER_SAMPLE * 1e-6 * c / 2


def capture(port, seconds, baud=250000):
    import serial

    frames, bad = [], 0
    with serial.Serial(port, baud, timeout=0.2) as ser:
        time.sleep(2.0)  # opening the port resets the Uno
        ser.reset_input_buffer()
        buf = bytearray()
        end = time.time() + seconds
        while time.time() < end:
            buf += ser.read(4096)
            while True:
                start = buf.find(0xAA)
                if start < 0:
                    buf.clear()
                    break
                if len(buf) - start < FRAME_LEN:
                    del buf[:start]
                    break
                pkt = buf[start:start + FRAME_LEN]
                payload = pkt[1:-1]
                x = 0
                for b in payload:
                    x ^= b
                if x != pkt[-1]:
                    bad += 1
                    del buf[:start + 1]  # resync on next 0xAA
                    continue
                depth, temp, vdrv = struct.unpack_from("<HhH", pkt, 1)
                samples = np.frombuffer(bytes(pkt[7:-1]), dtype=np.uint8)
                frames.append((depth, temp / 100, vdrv / 100, samples))
                del buf[:start + FRAME_LEN]
    return frames, bad


def analyze(profile):
    """profile: mean samples per index. Returns floor, spread, ringdown end, peaks."""
    tail = profile[BLINDZONE:]
    floor = float(np.median(tail))
    mad = float(np.median(np.abs(tail - floor))) or 1.0
    thresh = floor + 6 * mad
    # ringdown: first index after which the signal stays under thresh for 20 samples
    ring_end = None
    run = 0
    for i, v in enumerate(profile):
        run = run + 1 if v < thresh else 0
        if run >= 20:
            ring_end = i - 19
            break
    peaks = []
    i = BLINDZONE
    while i < len(profile):
        if profile[i] > thresh:
            j = i
            while j < len(profile) and profile[j] > thresh:
                j += 1
            k = i + int(np.argmax(profile[i:j]))
            peaks.append((k, float(profile[k]), j - i))
            i = j
        else:
            i += 1
    peaks.sort(key=lambda p: -p[1])
    return floor, mad, thresh, ring_end, peaks


def report(name, arr, depths=None):
    if len(arr) == 0:
        print(f"== {name}: 0 frames ==")
        print("no frames to analyze")
        sys.exit("cannot analyze an empty capture")
    profile = arr.mean(axis=0)
    floor, mad, thresh, ring_end, peaks = analyze(profile)
    print(f"== {name}: {len(arr)} frames ==")
    print(f"first 10 samples (mean): {np.round(profile[:10]).astype(int).tolist()}")
    print(f"max in samples 0-25: {profile[:25].max():.0f}")
    print(f"noise floor after {BLINDZONE}: median {floor:.1f}, MAD {mad:.1f}, "
          f"peak threshold {thresh:.1f}")
    print(f"per-frame std after {BLINDZONE} (mean): {arr[:, BLINDZONE:].std(axis=1).mean():.1f}")
    if ring_end is not None:
        print(f"ringdown ends ~sample {ring_end} "
              f"(~{idx_to_m(ring_end):.2f} m water, {idx_to_m(ring_end, 343):.2f} m air)")
    if peaks:
        print("peaks above threshold after blind zone (strongest first):")
        for k, v, w in peaks[:8]:
            print(f"  sample {k:4d}  level {v:6.1f}  width {w:3d}  "
                  f"-> {idx_to_m(k):.2f} m water / {idx_to_m(k, 343):.3f} m air")
    else:
        print("no peaks above threshold after blind zone")
    if depths is not None and len(depths):
        d = np.array(depths)
        vals, counts = np.unique(d, return_counts=True)
        top = sorted(zip(counts, vals), reverse=True)[:5]
        print("firmware depth_index most common: "
              + ", ".join(f"{v} (x{c})" for c, v in top))
    return profile


def positive_seconds(value):
    """argparse type: --seconds must be a number greater than 0."""
    try:
        v = float(value)
    except ValueError:
        raise argparse.ArgumentTypeError(f"must be a number, got {value!r}")
    if v <= 0:
        raise argparse.ArgumentTypeError("must be greater than 0")
    return v


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--port", default="/dev/cu.usbmodem114101")
    ap.add_argument("--seconds", type=positive_seconds, default=5,
                    help="capture duration in seconds (must be greater than 0)")
    ap.add_argument("--save", help="save all frames' samples to this .npy")
    ap.add_argument("--compare", nargs=2, metavar=("A", "B"))
    a = ap.parse_args()

    if a.compare:
        A, B = (np.load(p) for p in a.compare)
        pa = report(a.compare[0], A)
        pb = report(a.compare[1], B)
        diff = pb - pa
        print("== B minus A (mean profile) ==")
        for lo, hi in [(0, 25), (25, 50), (50, 100), (100, 300), (300, 1000), (1000, NUM_SAMPLES)]:
            print(f"  samples {lo:4d}-{hi:4d}: A {pa[lo:hi].mean():6.1f}  "
                  f"B {pb[lo:hi].mean():6.1f}  diff {diff[lo:hi].mean():+6.1f}")
        return

    frames, bad = capture(a.port, a.seconds)
    print(f"good frames {len(frames)}, bad checksums {bad}, "
          f"rate {len(frames) / a.seconds:.1f}/s")
    if not frames:
        sys.exit("no frames decoded")
    temps = {f[1] for f in frames}
    vdrvs = {f[2] for f in frames}
    print(f"temp field values {sorted(temps)[:3]}, vDrv field values {sorted(vdrvs)[:3]}")
    arr = np.stack([f[3] for f in frames])
    report("capture", arr, [f[0] for f in frames])
    if a.save:
        np.save(a.save, arr)
        print(f"saved {arr.shape} to {a.save}")


if __name__ == "__main__":
    main()

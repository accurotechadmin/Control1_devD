#!/usr/bin/env python3
"""Verify raw ESP32-P4 image placement and payloads before publication."""
import json
import pathlib
import sys

image = pathlib.Path(sys.argv[1]).read_bytes()
build = pathlib.Path(sys.argv[2])
files = json.loads((build / "flasher_args.json").read_text())["flash_files"]
offsets = {int(offset, 0): name for offset, name in files.items()}
if set(offsets) != {0x2000, 0x8000, 0x10000}:
    raise SystemExit("Unexpected flash manifest")
assert image[:0x2000] == b"\xff" * 0x2000, "Missing prefix padding"
assert image[0x2000] == 0xe9, "Invalid bootloader image header"
assert image[0x8000:0x8002] == b"\xaa\x50", "Invalid partition table magic"
assert image[0x10000] == 0xe9, "Invalid application image header"
for offset in (0x8000, 0x10000):
    expected = (build / offsets[offset]).read_bytes()
    assert image[offset:offset + len(expected)] == expected, f"Payload mismatch at {offset:#x}"
assert len(image) == 0x10000 + (build / offsets[0x10000]).stat().st_size
print("Merged image validation passed: bootloader 0x2000, partition table 0x8000, app 0x10000")
print("Flash the standalone image at 0x0; padding overwrites P4 NVS in the covered range.")

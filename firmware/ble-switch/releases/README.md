# Control platform firmware

One compiled P4 application is supplied in two forms. Select the correct file for the actual device and layout; these files are the same application, not separate versions.

| File | Flash address | Size (bytes) | SHA-256 |
| --- | --- | ---: | --- |
| [control-flash-0x0.bin](control-flash-0x0.bin) | 0x0, merged | 1,666,928 | 7841483fbe339576578dce34849f2f4cdebe5fbf0d58506e27096803a2810b4b |
| [control-app-0x10000.bin](control-app-0x10000.bin) | 0x10000, app only | 1,601,392 | de94ab64323cc88cfa209078c340944c0e039afa1614614ffad85b0fc3b19e12 |

Build: ESP-IDF 5.5.7; ESP32-P4; [resolved dependency lock](../dependencies.lock); generated flash arguments DIO, 40 MHz, 16 MB. [Source checksum manifest](SOURCE-SHA256SUMS.txt) records the exact code, target configuration, tests and lock supplied with the binary. The image carries an immutable compile-time version identifier (as in ESP-IDF app metadata); file checksums establish its identity.

Verification: portable core suite passed, target build passed, build package integrity and SHA-256 payloads checked; independently compared source file bytes and dependency lock, and verified application file equals merged app payload at 0x10000, partition magic AA 50 at 0x8000, bootloader and application magic E9 at 0x2000 and 0x10000. The current source copy's portable tests were also run successfully. No physical test of this exact image is asserted here; see [status](../../../STATUS.md).

**Merged image overwrites P4 layout and NVS.** App-only requires an already matching valid factory layout. Neither updates C6. Do not flash at the wrong offset or full-erase the chip. Follow [build/flash procedure](../../../docs/BUILD.md) and [validation](../../../docs/VALIDATION.md) before applying a firmware image.

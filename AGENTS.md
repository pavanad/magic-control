# Repository notes

- This is a PlatformIO Arduino firmware project for the M5StickC PLUS2. The sole configured environment is `m5stack-stickc-plus2` in `platformio.ini`; application entrypoint is `src/main.cpp` (`setup()` / `loop()`).
- Build with `pio run` (or `pio run -e m5stack-stickc-plus2`); upload with `pio run -t upload`. PlatformIO output is under `.pio/` and should not be committed.
- `pio test` runs the PlatformIO test runner, but `test/` currently contains only its stock README; no project tests are defined yet.
- `platformio.ini` hard-codes `monitor_port` to one specific macOS USB serial device and sets monitor speed to 115200. If serial monitoring fails on another machine, update/remove `monitor_port` for the local device; use `pio device monitor` to open the monitor.
- `src/` contains firmware sources, `include/` shared headers, and each private library in `lib/` should have its own subdirectory (PlatformIO library discovery convention).

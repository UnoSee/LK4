# OpenCode Agent Instructions

## Repository Context
- **Project**: University assignment ("Studi Kasus - Implementasi IoT", Lembar Kerja 4).
- **Core Doc**: `LK 4- Data Tanpa Makna.pdf` (assignment brief).
- **Goal**: IoT sensor data storage (currently implemented with Firebase Realtime Database).
- **Tech Stack**: ESP32, Arduino framework, PlatformIO, Wokwi simulation.

## Developer Commands
- **Build**: `pio run`
- **Monitor**: `pio device monitor`
- **Upload**: `pio run -t upload` (for physical hardware)
- **Clean**: `pio run -t clean`

## Simulation (Wokwi)
- Uses `wokwi.toml` and `diagram.json`.
- Firmware paths: `.pio/build/esp32dev/firmware.bin` and `.elf`.
- WiFi SSID: `Wokwi-GUEST` (password: empty) is hardcoded for simulation.

## Secrets & Config
- **File**: `include/secrets.h` (git-ignored).
- **Setup**: Copy `include/secrets_example.h` to `include/secrets.h`.
- **Firebase**: Requires `FIREBASE_HOST` and `FIREBASE_AUTH` (Legacy Token).

## Database Structure
- **Path**: `/sensors/waterflow`
- **Fields**:
  - `flow_rate` (float): Current flow in L/min.
  - `total_volume` (float): Accumulated volume in L.
  - `timestamp` (string): ISO8601 UTC.
- **Method**: Pushed as JSON with unique ID.

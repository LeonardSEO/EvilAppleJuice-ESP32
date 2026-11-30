# EvilAppleJuice ESP32

**The most effective iOS BLE spam tool — 42 device profiles, modern NimBLE stack, and multi-board support.**

A refined, high-performance fork of [AppleJuice](https://github.com/ECTO-1A/AppleJuice) that broadcasts Apple device advertisements to spam iPhones with fake AirPods, Beats, and AppleTV pairing notifications.

## Why This Fork?

| Feature | Original AppleJuice | EvilAppleJuice ESP32 |
|---|---|---|
| BLE Stack | Legacy Bluedroid / NimBLE 1.x | **NimBLE-Arduino 2.5.2** |
| Device Profiles | 13 | **42** (including AirPods Pro 3, Vision Pro) |
| Board Support | Single ESP32 board | **15 ESP32-C3 boards** |
| Build System | Arduino IDE only | **PlatformIO + Arduino CLI** |
| Power Optimization | None | **`-Os` size optimization** |
| MAC Randomization | Basic | **Per-advertisement randomization** |
| Maintainability | Single large file | **Modular architecture** |

This fork fixes compatibility with modern ESP32 toolchains, expands the device roster with newer Apple hardware, and implements proper hardware abstraction for multi-board deployment.

---

## Live Demos

### iPhone Duo Demo

| AirPods Spam | Software Update |
|---|---|
| <video controls width="250" src="https://github.com/user-attachments/assets/b3b8fe10-3fdd-43fc-b2ff-6ea477925c15"></video> | <video controls width="250" src="https://github.com/user-attachments/assets/c1ad62b4-e6a4-4f0c-bdf8-b65021da2789"></video> |

### Older iPhones

| iPhone 15s (latest) | Older iPhones |
|---|---|
| <video controls width="250" src="https://user-images.githubusercontent.com/6680615/274864225-53ed6d7c-0569-4f22-b55b-bc9973c4bc93.mp4"></video> | <video controls width="250" src="https://user-images.githubusercontent.com/6680615/274864287-c6e871fd-9fdf-4507-ae21-a566beead5cc.mp4"></video> |

### Full Demo Video

Single ESP32 vs. iPhone 14 Pro @ iOS 16.6.1

https://github.com/ECTO-1A/AppleJuice/assets/6680615/47466ed6-03c9-43b2-a0d0-aac2e2aaa228

---

## How It Works

<a href="https://youtu.be/y2WbXvp2viI?t=17m6s"><img width="960" height="540" alt="COSCUР 2025 Talk" src="https://github.com/user-attachments/assets/20795ed7-55e9-4cfc-979a-fff85cf88eca" /></a>

I presented how this works at COSCUP 2025. The talk is available on their YouTube channel: [Watch the presentation](https://youtu.be/y2WbXvp2viI?t=17m6s)

The ESP32 broadcasts raw BLE advertisement packets that iOS interprets as nearby Apple devices. With per-advertisement MAC randomization and randomized advertising intervals, it's nearly impossible for iOS to deduplicate or ignore the notifications.

## Supported Devices (42 Profiles)

### Audio Devices (31)
AirPods, AirPods Pro, AirPods Pro 2, AirPods Pro 3 (guess), AirPods Max, AirPods Max 2 (guess), Powerbeats, Powerbeats Pro, Beats X, Beats Solo 3, Beats Studio 3, Beats Fit Pro, Beats Studio Buds, and 15 more — including newer unreleased models with educated guess model IDs.

### Setup/Pairing Devices (11)
AppleTV Setup, Transfer Number, AppleTV Pair, Setup New Phone, HomePod Setup, AppleTV HomeKit Setup, AppleTV Keyboard Setup, TV Color Balance, AppleTV New User, Vision Pro, AppleTV Network Setup.

## Tested On

✅ **Working:**
- iPhone 15 (iOS 17.1.2)
- iPhone 14 Pro Max (iOS 17.2 beta 3)
- iPhone 14 Pro (iOS 16.6.1)
- iPhone 13 Pro (iOS 17.4)
- iPhone 11 (iOS 16.6.1)
- iPhone X (iOS 14.8) — limited device list
- iPad Pro 11 (iPadOS 17.3)

❌ **Not Working:**
- iPhone 4S (iOS 10.3)

⚠️ **Notes:**
- Notifications don't appear if keyboard or camera is open
- Requires Bluetooth to be enabled in Settings (not just Quick Settings)

## Hardware Support

This project supports 15 ESP32-C3 board configurations:

| Board | Status |
|---|---|
| AirM2M LuatOS CORE (USB & CH343) | Build-tested |
| ESP32-C3 SuperMini (4 variants) | Build-tested |
| Seeed Studio XIAO ESP32C3 | Build-tested |
| Lolin C3 Mini (V1 & V2) | Build-tested |
| Lolin C3 Pico | Build-tested |
| Espressif DevKitM & DevKitC | Build-tested |
| Adafruit QT Py ESP32C3 | Build-tested |
| Elecrow C3 Mini | Build-tested |
| Waveshare C3 Zero | Build-tested |

## Quick Start

### Prerequisites
- ESP32-C3 development board (4MB flash recommended)
- PlatformIO (CLI or VS Code extension)

### Build & Flash

```bash
# Install PlatformIO dependencies and build default board (LuatOS USB)
pio run -e luatos_usb

# Upload to your board (adjust port)
pio run -e luatos_usb --upload --upload-port /dev/ttyACM0

# Monitor serial output
pio device monitor -p /dev/ttyACM0 --baud 115200
```

### Build for Other Boards

```bash
# List all available environments
pio list

# Build for a specific board
pio run -e xiao_esp32c3
pio run -e esp32c3_devkitm
```

### Arduino CLI (Alternative)

```bash
# Compile for AirM2M CORE ESP32C3
arduino-cli compile --fqbn esp32:esp32:AirM2M_CORE_ESP32C3 EvilAppleJuice-ESP32-INO -v

# Upload (adjust port)
arduino-cli upload -p /dev/ttyACM0 --fqbn esp32:esp32:AirM2M_CORE_ESP32C3 EvilAppleJuice-ESP32-INO -v
```

## Architecture

```
src/
├── main.cpp              # Entry point, state machine
├── ble_manager.cpp       # NimBLE-Arduino 2.5.2 BLE advertising
├── button_manager.cpp    # Debounced button input handling
├── led_manager.cpp       # RGB LED status indicators
├── storage_manager.cpp   # NVS-based persistent mode storage
├── devices.cpp           # Apple device packet generation
└── diagnostics.cpp       # Memory & performance monitoring

include/
├── board_config.h        # Compile-time hardware abstraction
└── [module headers]      # Interface definitions
```

## Technical Details

- **BLE Stack:** NimBLE-Arduino 2.5.2 (broadcast-only advertiser)
- **Optimization:** `-Os` size optimization with section garbage collection
- **Power:** 9dBm max transmit power for extended range
- **MAC Randomization:** New random address per advertisement
- **Advertising Interval:** 20ms (0x20 BLE time units)
- **Firmware Size:** ~500KB across all board variants

## Credits

- [ECTO-1A](https://github.com/ECTO-1A/AppleJuice) — Original AppleJuice project and BLE advertisement research
- [ronaldstoner](https://github.com/ronaldstoner) — Initial ESP32-Arduino port
- [simondankelmann](https://github.com/simondankelmann) — New advertising message research for iOS notification triggers
- [h2zero](https://github.com/h2zero/NimBLE-Arduino) — NimBLE-Arduino library

## License

MIT License — see [LICENSE](LICENSE) file.

---

**Pro tip:** With the randomization optimizations, a single ESP32 can render an iPhone nearly unusable — generating a new notification immediately after each dismissal.
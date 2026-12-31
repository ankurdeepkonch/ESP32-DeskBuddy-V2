# DeskBuddy V2 ("Mimo") — Smart ESP32-C3 Desktop Companion

A compact, Wi-Fi-enabled desktop companion robot built around an **ESP32-C3 Super Mini** microcontroller, a **1.3-inch SH1106 monochrome OLED display**, and a **TTP223 capacitive touch sensor**. Powered by a rechargeable 3.7V Li-Po battery with USB-C charging, DeskBuddy ("Mimo") combines physics-driven animated robot eyes, live weather and NTP clocks, an NVS-backed Pomodoro focus timer, and a self-hosted glassmorphism web control panel accessible by scanning a boot-time QR code.

---

## Features

- **Physics-Driven Animated Companion Eyes:** Spring-damper eye and pupil motion with continuous sinusoidal breathing, randomized natural blinking, and saccadic gaze shifts across **9 distinct moods** (*Normal, Happy, Surprised, Sleepy, Angry, Sad, Excited, Love, and Suspicious*) using custom `PROGMEM` icon overlays and procedural eyelid masks.
- **Time-Aware Auto-Cycling Moods:** Automatically cycles through expressions every 10 seconds when untouched, with a 50% late-night bias (11:00 PM – 5:00 AM) toward the *Sleepy* state.
- **Instant Boot QR Code & Zero-Config Discovery:** Dynamically generates a scannable inverted QR code directly on the OLED upon Wi-Fi connection using the ESP32's native `esp_qrcode` engine, alongside mDNS support (`http://deskbuddy.local`).
- **7 Interactive OLED Screens:**
  1. **Companion Eyes:** Live physics-animated facial expressions.
  2. **Digital Clock:** NTP-synchronized 12-hour clock (`IST-5:30`) with inline AM/PM indicator and formatted date.
  3. **Live Weather:** Real-time temperature, "Feels Like" reading, humidity percentage, condition description, and 32×32 pixel weather bitmaps via OpenWeatherMap.
  4. **World Clock:** Dual-timezone split display comparing **India (UTC+5:30)** and **Sydney (UTC+11:00)**.
  5. **3-Day Forecast:** Three-column +24h / +48h / +72h weather outlook with mini icons and projected temperatures.
  6. **Pomodoro Productivity Timer:** Customizable Focus (1–180 min) and Break (1–60 min) durations saved in Non-Volatile Storage (NVS), lifetime completed-session tracking, and automatic OLED wake with a 4-pulse inverted visual flash alert (`FOCUS DONE!` / `BREAK DONE!`).
  7. **Remote Message & Daily Quotes:** Displays custom messages (up to 80 characters) pushed from the web dashboard, falling back to 6 offline motivational quotes stored in Flash when cleared.
- **Self-Hosted Glassmorphism Web Dashboard:** Single-page HTML/CSS/JS control panel served straight from ESP32 Flash (`PROGMEM`) over HTTP Port 80, featuring live 1.5-second JSON state synchronization, screen switching, mood overrides, Pomodoro presets/steppers, and remote OLED messaging.
- **Debounced Touch Navigation & Power Saving:** Software-debounced TTP223 touch control with a 1-pixel bottom hold-progress bar (`450 ms` hold to advance screens), 60-second OLED auto-sleep to prevent burn-in and conserve battery, Wi-Fi modem sleep, and reduced 5 dBm RF transmit power.

---

## Components Required

| Component | Specification / Details | Qty |
|---|---|---|
| **Microcontroller** | ESP32-C3 Super Mini (32-bit RISC-V, 2.4 GHz Wi-Fi, 4 MB Flash, USB-C) | 1 |
| **OLED Display** | 1.3-inch Monochrome I2C OLED (128×64 px, **SH1106** driver, I2C address `0x3C`) | 1 |
| **Touch Sensor** | TTP223 Capacitive Touch Sensor Module (Active-HIGH output) | 1 |
| **Battery** | 3.7V 480mAh Li-Po Pouch Battery (Model `451722`) | 1 |
| **Charging Module** | TP4056 USB-C Li-Po Charger with DW01A + 8205A Protection Circuit | 1 |
| **Power Switch** | Miniature SPDT Slide Switch (in-line power cutoff) | 1 |
| **Wiring** | 24 AWG Insulated Hookup Wire (soldered connections) | As needed |
| **Prototype Mount** | Cardboard Rapid-Prototyping Backplate *(3D-printed enclosure planned for V3)* | 1 |

---

## Hardware Pinout & Wiring Diagram

### 1. Signal & Peripheral Connections

| Module | Module Pin | ESP32-C3 Super Mini Pin | Notes |
|---|---|---|---|
| **1.3" SH1106 OLED** | `GND` | `G` (GND) | Common ground |
| **1.3" SH1106 OLED** | `VCC` | `3V` (3.3V) | Regulated 3.3V logic power |
| **1.3" SH1106 OLED** | `SCK` (SCL) | `GPIO 9` (`SCL_PIN`) | I2C Clock @ 400 kHz |
| **1.3" SH1106 OLED** | `SDA` | `GPIO 8` (`SDA_PIN`) | I2C Data @ 400 kHz |
| **TTP223 Touch Sensor** | `GND` | `G` (GND) | Common ground |
| **TTP223 Touch Sensor** | `VCC` | `3V` (3.3V) | 3.3V supply avoids 5V GPIO stress |
| **TTP223 Touch Sensor** | `I/O` (SIG) | `GPIO 7` (`TOUCH_PIN`) | Configured with `INPUT_PULLDOWN` |

### 2. Power & Charging Path

| Source | Terminal | Destination | Notes |
|---|---|---|---|
| **Li-Po Battery (451722)** | `+` (Red) | TP4056 `B+` | Direct cell positive |
| **Li-Po Battery (451722)** | `-` (Black) | TP4056 `B-` | Direct cell negative |
| **TP4056 Output** | `OUT+` | Slide Switch (Common) | Protected battery output |
| **Slide Switch** | Switched Out | ESP32-C3 `5V` (VIN) | Feeds on-board 3.3V LDO regulator |
| **TP4056 Output** | `OUT-` | ESP32-C3 `G` (GND) | Common system ground |

> **Hardware Safety Warning:** Always toggle the battery **Slide Switch OFF** before connecting a USB-C cable directly to the ESP32-C3 for code uploading. Never power the `5V` pin from both the battery and a laptop USB port simultaneously.

---

## Software Requirements

- **Arduino IDE** (v2.x recommended)
- **Board Support Package:** `esp32` by Espressif Systems (v3.x+ required for built-in `<qrcode.h>` / `esp_qrcode` support)
- **External Libraries** (install via Arduino Library Manager):
  - `Adafruit SH110X` (installs `Adafruit GFX Library` and `Adafruit BusIO` automatically)
  - `Arduino_JSON` (by Arduino)
- **Built-in ESP32 Core Libraries:** `Wire`, `WiFi`, `HTTPClient`, `WebServer`, `ESPmDNS`, `Preferences`, `qrcode.h`, `time.h`

---

## Repository Structure

To compile cleanly in the Arduino IDE without include-path errors, all `.ino` and `.h` files live inside a single sketch folder matching the main `.ino` filename:

```text
DeskBuddy_V2/
├── DeskBuddy_V2.ino                 # Main setup/loop, debounced touch state machine & OLED render dispatch
├── config.h                         # Pin definitions, Wi-Fi/API config, bot nickname, constants & global state
├── bitmaps.h                        # 32x32 & 16x16 PROGMEM weather/mood bitmaps and offline quotes
├── eyes.h                           # Spring-damper eye physics, blinking, saccades, 9 moods & eyelid masks
├── pages.h                          # Boot animation, QR code generator, clocks, weather, forecast & message UI
├── pomodoro.h                       # NVS-persisted Pomodoro timer state machine & 4-flash inverted alerts
├── web_ui.h                         # Embedded glassmorphism web dashboard, mDNS & REST API endpoints
└── wifi_weather.h                   # Low-power Wi-Fi STA manager, NTP sync & OpenWeatherMap JSON parser
docs/
└── DeskBuddy_V2_Project_Report.pdf  # Complete engineering project report (PDF)
images/
├── prototype.jpg                    # Hardware build displaying live Boot QR Code (also video demo thumbnail)
├── webui_top.png                    # Web Control Panel screenshot (Status, Screens & Mood)
└── webui_bottom.png                 # Web Control Panel screenshot (Pomodoro & Remote Message)
README.md
```

---

## Setup & Installation Procedure

### 1. Configure Credentials & Personalization
Download the repository, open `DeskBuddy_V2/config.h`, and update the configuration constants with your own network credentials, OpenWeatherMap API key, city, and nickname:

```cpp
// Wi-Fi & API Settings
const char* WIFI_SSID    = "YOUR_WIFI_SSID";
const char* WIFI_PASS    = "YOUR_WIFI_PASSWORD";
const char* CITY         = "Bengaluru";
const char* COUNTRY_CODE = "IN";
const char* API_KEY      = "YOUR_OPENWEATHERMAP_API_KEY";
const char* NTP_SERVER   = "pool.ntp.org";
const char* TZ_STRING    = "IST-5:30";

// Bot Nickname displayed on boot
#define BOT_NAME "Mimo"
```

> **Security Tip:** Never commit your personal Wi-Fi password or active OpenWeatherMap API key to a public GitHub repository. Replace them with placeholders before pushing.

### 2. Configure Arduino IDE Board Settings
Open `DeskBuddy_V2.ino` in the Arduino IDE and select:
- **Board:** `ESP32C3 Dev Module`
- **USB CDC On Boot:** `Enabled` *(required for Serial Monitor output over native USB)*
- **CPU Frequency:** `160MHz (WiFi)`
- **Flash Size:** `4MB (32Mb)`
- **Partition Scheme:** `Default 4MB with spiffs` *(or `Huge APP (3MB No OTA)` if extending assets)*

### 3. Flash the Firmware
1. Turn the hardware **battery slide switch OFF**.
2. Connect the ESP32-C3 Super Mini to your computer using a USB-C data cable.
3. Select the detected COM / serial port in Arduino IDE and click **Upload**.
4. Open the Serial Monitor at **115200 baud** to verify Wi-Fi connection and view the assigned local IP address.
5. Disconnect USB-C and switch the battery power **ON** for cordless operation.

---

## How It Works

### Firmware Architecture & Execution Loop
On boot, the ESP32-C3 initializes the I2C bus at 400 kHz, configures GPIO 7 with an internal pulldown resistor, restores saved Pomodoro durations and completed session counts from NVS Flash (`Preferences`), and plays the expanding iris animation followed by `"Hello, I am Mimo"`. It then connects to Wi-Fi in Station Mode (`WIFI_STA`) with modem sleep enabled and TX power capped at `5 dBm` to reduce current draw on the 480mAh Li-Po cell.

Once connected, the firmware synchronizes UTC time via NTP (`pool.ntp.org`), fetches current weather and 3-day forecast JSON payloads from OpenWeatherMap, starts the mDNS responder (`deskbuddy.local`) and HTTP server on Port 80, and renders a live scannable **Boot QR Code** encoding `http://<local-ip>/`.

Inside `loop()` (running at ~50 FPS with a 20 ms frame delay when awake):
1. **`updateTouch()`** samples the TTP223 sensor with 60 ms press confirmation and 60 ms release debounce, drives the 1-pixel bottom hold-progress bar (`450 ms`), handles display wake/sleep (`60 s` inactivity timeout), and advances pages forward.
2. **`updatePomodoro()`** ticks down active Focus/Break timers every 1000 ms, writes completed focus sessions to NVS Flash, auto-wakes the OLED on expiration, and triggers the 4-flash inverted visual banner.
3. **`maintainNetwork()`** refreshes weather every 10 minutes and silently attempts non-blocking Wi-Fi reconnection every 15 seconds if disconnected.
4. **`server.handleClient()`** processes incoming HTTP requests from the web dashboard without blocking OLED rendering.

### On-Device Touch Controls

| Action | Trigger | Behavior |
|---|---|---|
| **Start from Boot QR** | Any touch on QR screen | Exits Boot QR screen and enters Companion Eyes (`PAGE_EYES`) |
| **Next Screen** | Hold touch sensor (`450 ms`) | Fills 1px bottom progress bar and cycles forward through all 7 pages |
| **Wake Sleeping OLED** | Any touch or Web UI command | Sends `SH110X_DISPLAYON` and resets the 60-second inactivity timer |
| **Dismiss Break Alert** | Quick tap during `BREAK DONE!` | Clears alert banner and advances to the next screen |

---

## Web Control Panel: Architecture, Connection & Usage Procedure

### How the Embedded Website Works (Zero External Hosting)
DeskBuddy V2 does not require any cloud server, external hosting, or dedicated mobile app. The entire responsive single-page dashboard (HTML, CSS, inline SVG icons, and JavaScript) is stored inside the ESP32-C3's onboard Flash memory (`WEB_UI[] PROGMEM` in `web_ui.h`) and served directly over local Wi-Fi on HTTP Port 80 via the `WebServer` library.

- **Self-Hosted Glassmorphism UI:** Built with translucent glass cards (`backdrop-filter: blur(10px)`), high-contrast accent tiles, and responsive mobile-first grids (`Orbitron` and `Poppins` fonts with automatic system-font fallback when offline).
- **Live Two-Way State Synchronization:** While open, the web app polls `/api/status` every **1.5 seconds**, synchronizing the active screen highlight, mood lock, live Pomodoro countdown, and alert status. Polling pauses automatically when the browser tab is backgrounded (`document.hidden`), and input fields avoid overwriting while actively edited.
- **Instant Wake & Priority Override:** Every web command (`page`, `mood`, `pomo`, `msg`, `qr`) wakes a sleeping OLED, exits the Boot QR screen, and updates the display immediately.

### Step-by-Step Connection Procedure

1. **Connect to the Same Wi-Fi Network:** Join the same 2.4 GHz Wi-Fi network configured in `config.h` on your phone, tablet, or laptop.
2. **Power On DeskBuddy:** Slide the battery switch **ON**. Wait through the `"Hello, I am Mimo"` boot greeting and `"Connecting..."` screen.
3. **Locate the Boot QR Screen:** Once connected, the OLED automatically renders an inverted scannable QR code on the left and the local IP address on the right.
4. **Open the Control Panel (3 Methods):**
   - **Method A — Scan QR Code (Recommended):** Point your phone camera at the OLED's Boot QR code and tap the detected URL.
   - **Method B — mDNS Hostname:** Enter `http://deskbuddy.local` in any browser.
   - **Method C — Direct IP Address:** Type the IP shown on the OLED (e.g., `http://10.48.162.64/`) into your browser.
5. **Recall QR Anytime:** If you already exited the Boot QR screen via touch, tap **Show QR** at the top of the Web UI to redisplay the scannable QR code on the OLED.

### Dashboard Controls Walkthrough

| Dashboard Card | Available Controls | Effect on DeskBuddy |
|---|---|---|
| **Top Status Bar** | Live status badge (`Online · <Screen>`) & **Show QR** button | Displays real-time hardware state with a pulsing indicator; **Show QR** brings the QR screen back onto the OLED. |
| **Screens** | 7 direct-jump tiles (`Eyes`, `Clock`, `Weather`, `World Time`, `Forecast`, `Pomodoro`, `Message`) | Jumps directly to the chosen screen, wakes a sleeping OLED, and clears any active `BREAK DONE!` alert. |
| **Mood** | **Auto Cycle Moods** + 4 instant overrides (`Happy`, `Sleepy`, `Angry`, `Love`) | Switches to the Eyes screen and either locks the chosen emotion or resumes automatic 10-second mood cycling. |
| **Pomodoro** | Live `MM:SS` readout, phase/state badges, `Done` counter, 4 presets (`15/5`, `25/5`, `45/10`, `50/10`), Focus (`1–180 min`) & Break (`1–60 min`) steppers, **Apply Custom Time**, **Start/Pause**, **Reset** | Saves custom Focus/Break durations permanently to NVS Flash and controls the session remotely so accidental desk-sensor touches never interrupt focus time. |
| **Send Message to OLED** | 80-character text field with live `0/80` counter, **Send**, **Clear** | Displays a custom message on the OLED (`MESSAGE` view); clicking **Clear** restores the 6 offline motivational quotes (`DAILY QUOTE` view). |

### Frontend-to-Firmware Request Lifecycle

1. **Trigger:** User taps a button on the web dashboard (e.g., `45 / 10` Pomodoro preset or `Send` message).
2. **HTTP Request:** Client JavaScript sends an asynchronous `fetch()` call to the corresponding REST endpoint (e.g., `/api/pomo?a=set&focus=45&break=10`).
3. **Firmware Execution:** `server.handleClient()` parses query parameters, updates global state (and persists timer changes to NVS Flash), wakes the OLED via `wakeScreenNow()`, and returns `200 OK`.
4. **Feedback & Sync:** The browser displays a brief bottom toast confirmation and runs an immediate `/api/status` sync so the UI mirrors the hardware within milliseconds.

### Local REST API Reference

| Endpoint | Method | Parameters | Description |
|---|---|---|---|
| `/` | `GET` | — | Serves the embedded glassmorphism HTML/CSS/JS control panel |
| `/api/status` | `GET` | — | Returns live JSON state (`page`, `mood`, `auto`, `pomoRun`, `pomoBreak`, `pomoRem`, `pomoDone`, `focusMin`, `breakMin`, `alert`, `qr`) |
| `/api/page` | `GET` | `p` (`0`–`6`) | Switches the active OLED screen and wakes the display |
| `/api/mood` | `GET` | `m` (`-1` or `0`–`8`) | Sets a fixed eye mood (`0`–`8`) or re-enables 10s auto-cycling (`-1`) |
| `/api/pomo` | `GET` | `a` (`toggle`\|`reset`\|`set`), `focus`, `break` | Starts/pauses, resets, or updates & persists custom Pomodoro durations |
| `/api/msg` | `GET` | `t` (string, max 80 chars) | Displays a custom message on `PAGE_MESSAGE` (empty string restores offline quotes) |
| `/api/qr` | `GET` | — | Displays the scannable Web Control QR code on the OLED |

---

## Web Interface Screenshots

| Screens & Mood Control | Pomodoro & Remote OLED Messaging |
| :---: | :---: |
| ![DeskBuddy Web Control Panel - Top](images/webui_top.jpeg) | ![DeskBuddy Web Control Panel - Bottom](images/webui_bottom.jpeg) |

---

## Video Demonstration

[![Watch the DeskBuddy V2 Demo](images/prototype.png)](https://youtu.be/aYCSHdZG6Yk)

*Click the image above to watch the live DeskBuddy V2 ("Mimo") hardware & Web Control Panel demo on YouTube.*

---

## Project Documentation

Read or download the complete technical engineering report covering system architecture, power safety, embedded web hosting, applicable ISO/IEC standards, advantages, limitations, and the Version 3 roadmap:

- [DeskBuddy V2 ("Mimo") Technical Project Report (PDF)](docs/DeskBuddy_V2_Project_Report.pdf)

---

## Troubleshooting

- **OLED stays blank:** Verify `SDA` is wired to `GPIO 8` and `SCL` to `GPIO 9`, and confirm the display uses the **SH1106** driver at I2C address `0x3C` (not an SSD1306 panel).
- **Cannot open `http://deskbuddy.local`:** Some Android devices and restricted university/hotspot networks block mDNS. Scan the **Boot QR Code** or type the raw IP address shown on the OLED directly into your browser.
- **False touch triggers:** Ensure the TTP223 is powered from `3V` (not `5V`), keep the sensor pad away from the battery/charger traces, and verify `pinMode(TOUCH_PIN, INPUT_PULLDOWN)` is active.
- **Upload fails over USB-C:** Confirm the battery slide switch is turned **OFF**, hold the `BOOT` button on the ESP32-C3 while tapping `RST`, then retry uploading.

---

## Limitations & Known Constraints

- **Prototype Enclosure:** The current Version 2 build is mounted on an open-frame cardboard backplate for hardware validation and live circuit inspection rather than a rigid protective shell.
- **Hardcoded Wi-Fi Credentials:** Network SSID, password, city, and OpenWeatherMap API key are currently compiled via `config.h` rather than configured through a captive-portal Wi-Fi Manager.
- **No Audio Feedback:** Pomodoro alerts rely exclusively on visual OLED inversion flashes (`FOCUS DONE!` / `BREAK DONE!`) because no piezo buzzer is installed in this revision.
- **Continuous Wi-Fi Power Budget:** Active Wi-Fi polling and web server hosting draw noticeably more current than deep-sleep IoT sensors, limiting cordless runtime on a 480mAh cell.
- **No Battery Percentage Readout:** The ESP32-C3 does not include an external voltage divider to sample Li-Po cell voltage via ADC.

---

## Future Improvements

- **Custom 3D-Printed Enclosure:** Design and fabricate a compact, snap-fit 3D-printed desktop housing (with dedicated cutouts for the 1.3" OLED bezel, flush capacitive touch zone, USB-C charging port, and slide switch) to replace the cardboard rapid-prototype mount.
- **Captive-Portal Wi-Fi Provisioning:** Integrate a Wi-Fi Manager portal so users can configure SSID, password, city, and timezone from a smartphone without reflashing code.
- **Hardware Battery Gauge:** Add a high-impedance voltage divider to an ESP32-C3 ADC pin to display real-time battery percentage and low-battery warnings on the OLED and Web UI.
- **Audio & Haptic Cues:** Add a passive piezo buzzer or miniature coin vibration motor for subtle eye-expression chirps and Pomodoro completion chimes.
- **Over-the-Air (OTA) Firmware Updates:** Enable wireless firmware updates directly through the existing web interface once sealed inside a 3D-printed enclosure.

---

## Author

**Ankur Deep Konch**
- Portfolio: [ankurdeepkonch.vercel.app](https://ankurdeepkonch.vercel.app)
- GitHub: [github.com/ankurdeepkonch](https://github.com/ankurdeepkonch)
- LinkedIn: [linkedin.com/in/ankurdeepkonch](https://linkedin.com/in/ankurdeepkonch)
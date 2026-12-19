# Samar Watch: guide for judges

Everything you need to check our working MVP is on this page.

## Quick links

| What | Link |
|---|---|
| Demo video (hardware + app working) | https://youtu.be/TnZBbGEOgV4 |
| Live app | https://hehe3846.github.io/Samar-Watch/ |
| Pitch deck | [Samar Watch pitch deck.pdf](Samar%20Watch%20pitch%20deck.pdf) |
| Partnership video and tester letters | [media folder](media) |

## 1. Hardware: proof it works

- **Demo video:** shows the sensor kit in the soil and its readings appearing in the app: https://youtu.be/TnZBbGEOgV4
- **Photos** in the [images folder](images):
  - `testing of the prototype 1.jpeg` and `testing of the prototype 2.jpeg`: the palm-frond guard with its QR tag and the sensor kit in the sand
  - `wiring.jpeg`: the ESP32, breadboard, soil-moisture sensor and DS18B20 temperature probe
  - `serial monitor.jpeg`: real readings printed by the ESP32 and sent to our Google Sheet
- **Partnership video:** the reserve owner describes the testing on her Samar trees, with Arabic and English subtitles ([media folder](media)).

## 2. How it works

### Data flow

```mermaid
flowchart LR
    A[Soil-moisture sensor] --> C[ESP32]
    B[DS18B20 soil-temperature probe] --> C
    C -- "HTTPS POST (JSON) every 10 min" --> D[Google Apps Script web app]
    E[Phone: scan sapling QR code] --> F[Samar Watch web app]
    F -- "human check, Green Score, damage report" --> D
    D --> G[(Google Sheet)]
    G -- "GET (JSON)" --> F
    F --> H[Samar Risk Index]
    H --> I[Save First list]
```

### Data structure (Google Sheet tabs)

| Tab | Columns | Written by |
|---|---|---|
| `saplings` | tree_id, name, species, lat, lon, guard, olla, planted, notes | App (register a sapling) |
| `readings` | timestamp, tree_id, moisture_pct, soil_temp_c | ESP32 sensor kit |
| `checks` | timestamp, tree_id, status, confidence, damage, source, notes, green_score | App (human check, photo, damage report) |

Every write must include our API key, which the Apps Script checks before saving.

## 3. Technical notes

### ESP32 code: [`esp32/samar_watch_sensor.ino`](esp32/samar_watch_sensor.ino)
- `readMoistureRaw()`: averages several analog readings from the moisture sensor on GPIO 34.
- `readTempC()`: reads the DS18B20 probe on GPIO 4 (OneWire).
- `sendReading()`: converts the raw moisture value to a percentage using our calibration (`DRY_RAW`, `WET_RAW`, measured in real dry and wet soil) and sends it with the temperature as JSON to the Apps Script over Wi-Fi.
- Sends every 10 minutes. The BOOT button switches which sapling ID the kit is reporting for.

### Backend: [`backend/apps_script.gs`](backend/apps_script.gs)
- `doPost()`: checks the API key and adds a row to the right tab (`reading`, `check` or `sapling`).
- `doGet()`: checks the API key and returns all three tabs as JSON for the app.

### Web app: [`index.html`](index.html)
A single HTML file hosted on GitHub Pages, using Leaflet (map), Chart.js (charts) and qrcodejs (QR codes).

### How to run it
1. **Try the app:** open https://hehe3846.github.io/Samar-Watch/ on a phone or laptop. Open a sapling to see its readings, submit a human check, take a photo for a Green Score or report damage. The Overview page shows the Save First list.
2. **Run your own copy:** follow the Setup section in the [README](README.md): create the Google Sheet, deploy `apps_script.gs`, add its URL and key to `index.html`, then upload `samar_watch_sensor.ino` to an ESP32 with your Wi-Fi details.

## 4. Novelty: what is new and where to see it

| What | Where to see it |
|---|---|
| **Green Score:** measures leaf health from an ordinary phone photo using the Excess Green index (2G − R − B on normalised colours), with no AI training needed. A drop of 10+ points between photos flags a declining sapling. | `greenScore()` in `index.html`; sapling page → Photo check |
| **Samar Risk Index:** combines soil dryness (50%), soil heat (30%) and plant health from human checks (20%) into one score, then ranks saplings High / Medium / Low. | `riskParts()` and `riskScore()` in `index.html` |
| **Save First list:** turns the risk scores into a priority list, so teams know which saplings to visit and water first. | Overview page of the app |
| **QR record for every sapling:** anyone, such as volunteers or eco club students, can log a check without an account. Sensors only need to be on selected saplings or clusters, which keeps costs low. | Sapling pages and the QR codes page |
| **Woven palm-frond guard with reflective tape:** a physical guard made from local material, combined with the digital monitoring. | Photos in [images](images) and the demo video |

Tree-tracking apps already record trees by hand, and soil sensors exist for farms. As far as we could find, none combine a physical guard, live soil sensing, photo-based health checks and an automatic priority list for desert restoration.

## 5. What is real and what is simulated

| Part | Status |
|---|---|
| Soil-moisture and soil-temperature readings | **Real.** Sent by our ESP32 to the Google Sheet. Readings appear live while the kit is powered and connected to Wi-Fi (a phone hotspot); otherwise the app shows the latest saved readings. |
| Human checks, damage reports and Green Scores | **Real.** Saved to the Google Sheet when submitted in the app. The Green Score is calculated on the phone; only the score is saved, not the photo. |
| Samar Risk Index and Save First list | **Real calculation**, using the data in the Sheet. |
| Sapling locations on the map | **Simulated.** Real coordinates chosen for the demo, not the plants' actual planting spots. |
| Test plants | **Stand-in plants** in pots, plus testing at the partner reserve. |
| AI health check (Teachable Machine) | **Not active.** The app supports it, but no trained model is connected, so the Green Score is used. |
| LoRa radio, solar gateway and buried olla pots | **Not built yet.** Planned for the field version (see Future work in the README). |

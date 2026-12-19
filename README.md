# Samar-Watch
Protecting and tracking native sapling survival in Al Dhafra, Tatweer Hackathon
**Planting campaigns count trees planted. Samar Watch counts trees alive.**

Tatweer Hackathon Edition 2 | Track 1: Environment | Al Dhafra
Team: Green Majlis

## Problem
Restoration teams in the Liwa desert plant native Ghaf and Samar saplings, but not every sapling survives. Young saplings face extreme heat, fast-drying soil, wind-blown sand, grazing animals, and accidental damage from off-road driving and camping. Once planting is done, teams have no simple, affordable way to protect saplings or check on their condition, so struggling or damaged trees go unnoticed until it's too late, and limited water is spread evenly instead of reaching the plants that need it most. As a result, campaigns count trees planted, not trees that survive.

## Team
- Eshal Riaz (Team Leader)
- Maryum Sikandar
- Rehab Kiani
- Muntaha Ijaz

## Links
- *Live app:* https://hehe3846.github.io/Samar-Watch/
- *Demo video:* https://youtu.be/TnZBbGEOgV4
- Pitch deck: [Samar Watch pitch deck](Samar%20Watch%20pitch%20deck.pdf)
- *Partnership video:* [Watch here](https://youtu.be/WHP-n8ZhvWg)
- *For judges:* [JUDGES.md](JUDGES.md)

## How to try it
1. Open the live app: https://hehe3846.github.io/Samar-Watch/
2. Tap a sapling on the map or the Overview list to see its soil readings, Green Score and risk level.
3. On a sapling's page, submit a human check, upload a plant photo to get a Green Score, or report vehicle damage.
4. The Overview page shows the Save First list, with the most at-risk saplings first.
5. Watch the demo video to see the sensor kit sending live readings: https://youtu.be/TnZBbGEOgV4
  
## What works today
- *Live soil readings:* an ESP32 with a soil-moisture sensor and a soil-temperature probe sends readings to a Google Sheet, which the app shows for each sapling.
- *QR code per sapling:* scanning it opens that sapling's page.
- *Human check:* anyone who scans can mark a sapling as healthy, stressed or dead.
- *Green Score:* a phone photo is analysed for how much of the plant is healthy green (0 to 100). A drop of 10 points flags the sapling as declining.
- *Vehicle damage reports:* reported in two taps.
- *Samar Risk Index and Save First list:* combines soil dryness, heat and plant health to rank saplings by priority.
- *Map and Evidence pages:* saplings on a map, readings over time, and the Save First list on the Overview page.
- *Palm-frond guard:* a woven guard placed around each sapling.

## How it works
Soil sensors → ESP32 → Wi-Fi → Google Apps Script → Google Sheet → Web app

## Repository contents
| Path | What it is |
|---|---|
| JUDGES.md | Guide for judges: proof, diagram, technical notes, novelty, what is real |
| index.html | The Samar Watch web app (hosted on GitHub Pages) |
| esp32/samar_watch_sensor.ino | Arduino code for the ESP32 sensor kit |
| backend/apps_script.gs | Google Apps Script that saves and serves data from the Google Sheet |
| images/ | Photos of the prototype and wiring |
| media/ | Partnership video and tester letters |
| Samar Watch pitch deck.pdf | Our pitch deck |

## Hardware
- ESP32 DevKit (CP2102, 30-pin)
- Soil-moisture sensor module (analog output)
- DS18B20 waterproof soil-temperature probe
- 4.7 kΩ resistor (pull-up for the DS18B20)
- Breadboard and jumper wires
- Micro-USB data cable and power bank
- Woven palm-frond guard

### Wiring
| Part | Wire | ESP32 / breadboard |
|---|---|---|
| Moisture sensor | VCC | 3.3V (breadboard + rail) |
| Moisture sensor | GND | GND |
| Moisture sensor | A0 (analog out) | GPIO 34 |
| DS18B20 probe | Red | 3.3V (breadboard + rail) |
| DS18B20 probe | Black | GND |
| DS18B20 probe | Yellow (data) | GPIO 4 |
| 4.7 kΩ resistor | Between data and 3.3V | Breadboard |

## Setup
1. *Google Sheet:* create a Sheet with tabs saplings, readings and checks. Open *Extensions → Apps Script*, paste backend/apps_script.gs, set your own API_KEY, and deploy it as a web app.
2. *App:* in index.html, set SCRIPT_URL and API_KEY in the CONFIG block.
3. *ESP32:* in Arduino IDE, install *esp32 by Espressif Systems* and the *OneWire* and *DallasTemperature* libraries. In samar_watch_sensor.ino, set your Wi-Fi (2.4 GHz), SCRIPT_URL, API_KEY and TREE_IDS, then upload.
4. *Calibrate:* read the raw moisture value in dry and wet soil from the Serial Monitor (115200 baud) and set DRY_RAW and WET_RAW.

## Testing
We tested the working prototype and app with two people outside our team:
1. *Biology teacher* with a postgraduate qualification in Botany and research experience.
2. *School Headmistress and former Eco Club head*, who tested the app on site.

*What we learned*
- Different native species need different amounts of water, so we plan species-specific moisture and temperature limits instead of one warning for all plants.
- Tracking the Green Score over several weeks and comparing it with how the plant looks will make health checks more reliable.
- The QR scan, health check and Save First list were quick to understand, which shows the app is suitable for eco club students and volunteers.
- We upgraded our moisture sensor during testing and calibrated it in real dry and wet soil.

*Notes:* the prototype was tested on stand-in plants, and the map locations are a simulation using real coordinates.

## Changes since Milestone 3
- *Partnership proof:* We added a partnership video from the owner of the Nad Al Dhahab reserve, where we tested our prototype on her Samar trees. We added Arabic and English subtitles to it. You can find it in the [media folder](media).
- *Tester feedback:* We added letters from our two testers, a Biology teacher and our school's Headmistress. We removed their names for privacy.
- *Pitch deck:* We made an 8-slide pitch deck and added it to the repo.
- *Clearer sensor coverage:* We made it clearer how the sensors work: every sapling gets a QR code, but the soil sensors are only on some saplings or groups of saplings. This keeps the cost low.
- *Researched existing tools:* We looked at other tools that already exist, like tree-tracking apps. They track trees by checking them by hand, while Samar Watch also protects the sapling, reads the soil live and shows which saplings to save first.
- *README updates:* We added links to our demo video, pitch deck and partnership video, and fixed the problem statement so everything in it is accurate.

## Cost and who runs it
- *Sensor kit:* about AED 103.87 in total, made up of:
  - ESP32 board: AED 28.99
  - Soil-moisture sensor: AED 20.00
  - DS18B20 temperature probe: AED 15.49
  - 4.7 kΩ resistor: AED 0.50
  - Breadboard: AED 9.70
  - Jumper wires: AED 19.19
  - Micro-USB cable: AED 10.00

- One kit can cover a cluster of saplings.
- *Guard:* natural palm leaves plus reflective tape (AED 22.99), so drivers can see the sapling at night.
- *App and data:* free, running on Google Sheets and GitHub Pages.
- *Who runs it:* restoration and planting teams install the guards and sensor kits; volunteers, eco clubs and farm owners scan QR codes during visits; team leaders use the Save First list to decide where to go first.

## Future work
- *LoRa radio and a solar-powered gateway* with a SIM card, so readings can be sent from the desert where there is no Wi-Fi, and stored if the signal drops.
- *Buried clay olla pots* for sites without irrigation, to water roots slowly underground.
- *Species-specific thresholds* for Ghaf, Samar and other native plants.
- *Sealed, corrosion-resistant sensor casings* for long-term field use

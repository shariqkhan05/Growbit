# Growbit Basic firmware v1.0.0

ESP32 DevKit + capacitive soil sensor + DHT11 (Basic) or DHT22 (Plus/Auto) + LDR + status LED.
Wiring must match config.h (soil AOUT=GPIO34, soil power=GPIO25, DHT=GPIO4, LDR node=GPIO35, LED=GPIO2).

## 1. Set up Arduino IDE (once)
1. Install ESP32 board support: Boards Manager, search "esp32" by Espressif, install.
2. Library Manager: install "DHT sensor library" and "Adafruit Unified Sensor" (both Adafruit).
3. Tools > Board > "ESP32 Dev Module". Select the COM port.

## 2. Add your settings
**Passwords (keep them private):** copy `secrets.example.h` to `secrets.h` and fill in your own values. `secrets.h` is git-ignored, so it is never uploaded to GitHub.
- WIFI_SSID / WIFI_PASS (2.4 GHz network only)
- API_KEY and OTA_PASSWORD: choose long random values
- AP_PASS: at least 8 characters

**Other settings:** edit `config.h` (it only holds placeholders, never put real passwords in it).
- DHT_TYPE: DHT11 for the Basic unit, DHT22 for Plus and Auto (as in design document DD-GB-001)
- TZ_OFFSET_S: your time zone

## 3. Upload
Open Growbit_Basic.ino (keep all 4 files in the same folder), press Upload. If the IDE shows "Connecting...", hold the BOOT button on the board until upload starts.
Open Serial Monitor at 115200 baud: you will see the IP address and one line per measurement.

## 4. Use
- The device serves your Growbit web app itself (same design, English and Urdu) with live data. Open it from the same Wi-Fi.
- Browse to http://growbit.local (or the IP shown). Phone and device must be on the same Wi-Fi.
- If the router is unreachable for 60 s the device opens the network "Growbit-Setup": join it and open http://192.168.4.1.
- Pick the plant, press "Set dry" with the probe in air, then "Set wet" with the probe in a glass of water (to the marked line). Do this once.

## Plants
Six profiles in plants.h: basil (default), mint, chilli, tomato, money plant, aloe vera. The web app shows the same six.

## LED
| Pattern | Meaning |
|---|---|
| short flash every 3 s | all good |
| double flash | needs water |
| slow blink | other warning (heat, cold, light, too wet, dry air) |
| fast blink | sensor fault (check wiring) |
| medium blink | no Wi-Fi (and nothing else wrong) |

## REST API (for your own web app)
Reading needs no key. Commands need `key=<API_KEY>` in the form body (x-www-form-urlencoded).

| Method | Path | Purpose |
|---|---|---|
| GET | /api/status | everything: readings, plant, advice, calibration, wifi, faults |
| GET | /api/plants | plant library |
| GET | /api/history?n=48 | last readings (up to 144, every 10 min, kept in RAM) |
| POST | /api/plant | id=tomato |
| POST | /api/settings | interval=30 (10 to 3600) and/or led=0/1 |
| POST | /api/calibrate | point=dry / wet / reset |
| POST | /api/measure | measure now |
| POST | /api/reboot | restart |

Example: `fetch('http://growbit.local/api/status').then(r=>r.json())`

Important: your published website (the https link) shows demo data only. A web page served over https:// cannot call http://growbit.local (browser mixed-content rule). Either open your web app over http on the same Wi-Fi, or use the cloud option below.

## Cloud option (Firebase Realtime Database)
1. Create a Firebase project and a Realtime Database. Copy its URL into FIREBASE_URL (no trailing slash).
2. Put a database secret or token in FIREBASE_AUTH, and set database rules so only you can write.
3. The device writes `/growbit/<DEVICE_ID>/latest` (same JSON as /api/status plus a server timestamp `ts`), appends `/history`, and every 20 s reads `/growbit/<DEVICE_ID>/command`.
4. Your web app sends a command by writing, for example:
   `{"plant":"mint","interval":60,"led":true,"action":"measure"}`
   action can be measure, calibrate_dry, calibrate_wet, calibrate_reset, reboot. The device deletes the command after reading it.
5. If `ts` is old, the device is offline.
Notes: history grows forever, so prune it in Firebase or query with limitToLast. The device encrypts traffic but does not verify the server certificate (setInsecure), so keep the secret out of shared code and rotate it if leaked.

## Reliability features
Probe powered only while measuring (less corrosion), trimmed-mean ADC sampling, 3-strikes sensor fault detection, hysteresis on all advice, no light nagging at night, Wi-Fi retry with back-off, fallback setup network, 30 s watchdog, reset reason reported (power-on, brownout, watchdog, crash), settings saved to flash only when changed, wireless updates (OTA) with password, brute-force lockout on the control key.

## Honest limits
- Tested only in a simulation on a PC (logic, JSON, API, cloud calls). Not yet run on real hardware, so expect to fix small things on first upload (that is normal).
- Plant thresholds in plants.h are sensible starting values, not lab data. Adjust after watching a real plant.
- Light percentage depends on your LDR and resistor, so tune LIGHT_* values and each plant's lightMin/lightMax.
- Keep the LDR and DHT22 away from heat from the ESP32 board.


## Files
Growbit_Design_Document.html is the engineering design document (DD-GB-001), for reference only. It is not uploaded to the device.
Growbit_Website.html is the same web app as dashboard.h, built for opening on a phone or computer or hosting online.

## The Growbit website (Growbit_Website.html)
Same design as your website, but it talks to the real device. Two ways to connect, chosen in the "Connection" card at the top of the dashboard. Settings are remembered in the browser.

**A. Home Wi-Fi (direct)**: no account needed.
1. Download Growbit_Website.html to the phone or computer and open it in the browser (it must be a downloaded copy or an http page, not an https link).
2. Mode "Home Wi-Fi". Address: growbit.local (or the IP from the Serial Monitor if growbit.local does not work, which happens on some Android phones). Control key = your API_KEY (from secrets.h). Press Save and connect.
(You can also just open http://growbit.local, where the device serves the same app by itself.)

**B. Cloud (Firebase)**: works from anywhere and from an https website.
1. Create a Firebase project, add a Realtime Database, copy its URL.
2. Paste firebase_rules.json into the database Rules tab and publish. It lets anyone read your data but only the device (using the secret) write readings; the website may only write commands.
3. In config.h set FIREBASE_URL and FIREBASE_AUTH (Project settings > Service accounts > Database secrets). Upload again.
4. On the website choose Cloud, paste the database URL, leave the secret blank, device ID growbit-1, Save and connect.
5. Commands (plant, measure, calibrate) reach the device within about 20 seconds. If readings are older than 3 minutes the site shows "Cannot reach the device".
To host the website online (for example GitHub Pages or Firebase Hosting) just upload Growbit_Website.html and use Cloud mode.

## Open source
Growbit is released under the MIT License (see `LICENSE`). You are free to use, modify and share it. Contributions are welcome: see `CONTRIBUTING.md`.
Before publishing your own fork, check that no real Wi-Fi name, password, API key or Firebase secret is in any committed file.

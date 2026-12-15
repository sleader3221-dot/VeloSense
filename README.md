# VeloSense: low-cost retrofit blind-spot warning for Indian two-wheelers

Code, notebook and supporting files for the research paper
**"VeloSense: A Low-Cost Retrofit Blind-Spot Warning System for Indian Two-Wheelers — Prototype Validation and a Comparative Study Against Existing Rider-Assistance Systems."**

Karthik M A (1MS24EE029) · Adarsh M (1MS24EE032)
Department of Electrical and Electronics Engineering, M S Ramaiah Institute of Technology, Bengaluru
Course: Research Methodology & IPR (24AL58)

[![Open In Colab](https://colab.research.google.com/assets/colab-badge.svg)](https://colab.research.google.com/github/sleader3221-dot/VeloSense/blob/main/notebook/VeloSense_Analysis.ipynb)

VeloSense watches the rear-lateral blind zone of a motorcycle or scooter. It grades the hazard as SAFE (> 250 cm), WARNING (101–250 cm) or DANGER (≤ 100 cm), and warns the rider through an LED pod at the mirror, a buzzer, a vibration motor and a Bluetooth phone app. The Gen 0 prototype (ESP32 + HC-SR04, ₹645 bill of materials) works on the bench. The Gen 1 design (BSD-Moto v1.0) adds 24 GHz radar, two-stage time-to-collision (TTC) alerting and IMU-based lean and shock suppression, and has been tested in simulation.

## Repository layout

| Path | What it is | Paper reference |
|---|---|---|
| [`paper/VeloSense_Research_Paper.pdf`](paper/VeloSense_Research_Paper.pdf) | The research paper with its front sheet | — |
| [`notebook/VeloSense_Analysis.ipynb`](notebook/VeloSense_Analysis.ipynb) | Colab notebook that reproduces every calculation in the paper | Sections 4, 6.3, 6.4, 9; Tables 4, 6–10 |
| [`firmware/VeloSense_Gen0/VeloSense_Gen0.ino`](firmware/VeloSense_Gen0/VeloSense_Gen0.ino) | Complete Gen 0 firmware (ESP32, Arduino core) | Listing 1; Section 6.1 |
| [`firmware/gen1/VeloSense_Gen1_alert_logic.h`](firmware/gen1/VeloSense_Gen1_alert_logic.h) | Gen 1 two-stage TTC and IMU-hold alert logic | Listing 2; Figure 4; Table 6 |
| [`simulation/BSD-Moto_v1_Simulation.html`](simulation/BSD-Moto_v1_Simulation.html) | Interactive 3D simulation of the Gen 1 board | Section 6.2; Figures 8–9 |
| [`docs/VeloSense_Technical_Annex.pdf`](docs/VeloSense_Technical_Annex.pdf) | Annexes A–I: BOMs, pin map, power budget, firmware, test sheets | "Technical Annex" |
| [`docs/photos/`](docs/photos/) | Photographs of the Gen 0 prototype | Figures 5–6 |

## Running the code

**Notebook.** [Open `notebook/VeloSense_Analysis.ipynb` in Google Colab](https://colab.research.google.com/github/sleader3221-dot/VeloSense/blob/main/notebook/VeloSense_Analysis.ipynb) and choose *Runtime → Run all*. It uses only numpy, pandas and matplotlib. Section 7 analyses bench logs from the firmware; its demonstration data is synthetic and clearly labelled, not measured.

**Gen 0 firmware.** Use Arduino IDE 2.x with the *esp32 by Espressif Systems* package and select *ESP32 Dev Module*. Pin map:

| Signal | ESP32 pin |
|---|---|
| HC-SR04 TRIG | GPIO5 |
| HC-SR04 ECHO (1 kΩ / 2 kΩ divider) | GPIO18 |
| Green LED | GPIO25 |
| Red LED | GPIO26 |
| Active buzzer | GPIO27 |
| Vibration motor (NPN driver) | GPIO33 |

The Bluetooth device name is `VeloSense`. The app receives `SAFE`, `WARNING` or `DANGER` whenever the zone changes. The USB serial port (115200 baud) logs `time_ms,distance_cm,zone` for bench tests T1–T3.

**Simulation.** Open the HTML file in Chrome or Edge. It loads three.js from a CDN, so it needs an internet connection.

## Status

- Gen 0 has been built and verified on the bench on USB power. It has not yet been ridden on a motorcycle.
- Gen 1 has been designed and simulated, but not fabricated. The simulation's design-rule and Gerber screens are illustrations.
- No detection-rate, false-alarm or crash-reduction results are claimed. Validation tests T1–T10 are defined in Section 9 of the paper.

## Rights

© 2026 the authors. All rights reserved. No open-source licence is granted. See the paper's "Intellectual property position" discussion.

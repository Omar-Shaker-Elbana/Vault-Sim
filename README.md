# 🔐 Vault Protection System — PIN Authentication with Arduino

A hardware-level secure vault access system built on **Arduino UNO R3**, simulated on **Tinkercad** and deployed on physical hardware. Features a 4-digit PIN entry mechanism, LED feedback, buzzer alarm, and an optional LCD display.

> 📍 German International University — Computer Organization, Spring 2026

---

## 🔗 Links

| Resource | Link |
|---|---|
| 🧪 Tinkercad Simulation | [View Circuit](https://www.tinkercad.com/things/53JaScZgng0-co-project?sharecode=MpJv8l3LplFI9FXys1HRW71HQsxGmTt1FUejbJDAEJU) |
| 💻 Source Code | This repository |

---

## 📌 Overview

The system mimics a real-world vault access panel. The user enters a 4-digit PIN using four push buttons — one button per digit. Pressing a button `n` times sets that digit to `n`. Once the PIN is entered, the user presses a dedicated **Enter** button to trigger the comparison against a secret PIN stored in the program.

The system enforces a **3-attempt lockout policy**: after three consecutive incorrect entries, it enters a **blocked mode** — red LED stays on and the buzzer triggers an alarm.

---

## ✨ Features

- **4-digit PIN entry** via push buttons (press `n` times → digit = `n`)
- **Auto-increment on hold** — holding a button continuously cycles the digit (0 → 9 → 0)
- **Auto-reset at 10 presses** — digit wraps back to `0`
- **Enter button** — single press-and-release triggers PIN comparison (prevents double counting)
- **Green LED** — constant on when correct PIN is entered (vault unlocked)
- **Red LED** — blinks on each incorrect attempt
- **Blocked Mode** — after 3 failed attempts: red LED on + buzzer alarm (permanent until reset)
- **Bonus — LCD Display** — tracks live digit input, displays:
  - `Pin Accepted` on success
  - `Pin Rejected` on failure
  - `Alarm!` on blocked mode

---

## 🔄 System State Machine

```
                    ┌─────────────────────┐
                    │    Entering PIN      │  ← reset / power on
                    │  (4 digit buttons)   │
                    └────────┬────────────┘
                             │ Enter button pressed & released
                             ▼
                    ┌─────────────────────┐
                    │     Check PIN        │
                    └────────┬────────────┘
                   ┌─────────┴──────────┐
                   ▼                    ▼
          ┌──────────────┐     ┌───────────────────┐
          │  Accept PIN  │     │   Reject PIN       │
          │ Green LED ON │     │ Red LED Blinks     │
          │ (stay here)  │     │ trial_count++      │
          └──────────────┘     └────────┬──────────┘
                                        │
                           ┌────────────┴──────────────┐
                           │ trial_count < 3            │ trial_count == 3
                           ▼                            ▼
                   ┌──────────────┐          ┌──────────────────────┐
                   │ Entering PIN │          │    Blocked Mode       │
                   │  (try again) │          │ Red LED ON + Buzzer   │
                   └──────────────┘          │   (permanent alarm)   │
                                             └──────────────────────┘
```

---

## 🔧 Hardware Components

| Component | Quantity | Notes |
|---|---|---|
| Arduino UNO R3 | 1 | Microcontroller |
| Push Buttons | 5 | 4× PIN digits + 1× Enter |
| Green LED | 1 | Vault unlocked indicator |
| Red LED | 1 | Error / alarm indicator |
| Buzzer (5V) | 1 | Alarm on lockout |
| 330Ω Resistors | 2 | LED current limiting |
| 10kΩ Resistors | 2 | Optional pull-down for buttons |
| Breadboard | 1 | |
| Jumper Wires (M-M) | As needed | |
| LCD + I2C Module | 1 | Bonus feature |
| Jumper Wires (M-F) | As needed | For LCD |
| 9V Battery + Kit | 1 | Power supply |

---

## 📸 Circuit

![Vault System IRL](Side_final.jpg)

> Tinkercad simulation preview and full schematic available at the link above.

---

## 🚀 Getting Started

### Prerequisites
- [Arduino IDE](https://www.arduino.cc/en/software)
- Arduino UNO R3 + USB programming cable
- All hardware components listed above

### Setup

1. **Clone the repo**
   ```bash
   git clone https://github.com/YOUR_USERNAME/vault-protection-system.git
   cd vault-protection-system
   ```

2. **Open the sketch**
   Open `vault_protection.ino` in Arduino IDE.

3. **Set your PIN**
   In the sketch, locate the secret PIN variable and update it to the last 4 digits of your student ID:
   ```cpp
   int secretPIN[4] = {X, X, X, X}; // Replace with your PIN
   ```

4. **Wire the circuit**
   Follow the Tinkercad schematic for wiring. Pin mappings are defined at the top of the sketch.

5. **Upload**
   Connect your Arduino via USB and click **Upload** in the IDE.

---

## 📁 File Structure

```
vault-protection-system/
├── vault_protection.ino     # Main Arduino sketch
├── README.md
└── circuit/
    └── tinkercad_export/    # Tinkercad design files
```

---

## 👥 Team

Built by — GIU Computer Science & Informatics, Spring 2026

| [Mark Tamer] |
| [Omar Shaker] |
| [Carlos Emad] |
| [Carlos Emad] |

---

## 📄 License

MIT License — feel free to use, fork, and build on this.

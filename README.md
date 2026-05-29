# VRAH — Villa Rolands Automatiske Historieforteller

An automated **story-telling device** powered by Arduino, combining LED effects, sound, and servo control to create immersive atmospheric scenes and narratives.

## Overview

VRAH is a modular Arduino project that brings stories to life through synchronized lighting, audio cues, and mechanical effects. Control multi-colored LEDs, active/passive buzzers, and a servo motor via simple text-based commands to trigger pre-programmed scenes or custom effects.

## Hardware Features

- **5 LED channels** (Red, Yellow, Blue, Green, White) with digital or PWM control
- **2 Buzzer types** (Active: fixed tone | Passive: variable frequency)
- **1 Servo motor** for mechanical storytelling elements
- **Arduino Uno R3** microcontroller with specialized pin mapping to avoid timer conflicts

### Scene Library

Pre-programmed atmospheric effects:
- **Thunder, Fire, Spooky** — elemental scenes with light & sound
- **Jump Scare, Creaking Door** — suspense and narrative moments
- **Heartbeat Pulse, Wind Sweep** — ambient soundscapes
- **Night Atmosphere, Calm Night, Chase** — dynamic mood settings

## Project Structure

```
VRAH/
├── Arduino/                    # Main firmware
│   ├── Scripts/
│   │   └── VRAH.ino           # Arduino sketch with scene definitions
│   └── Docs/
│       ├── VRAH wiring.md     # Pin mapping & hardware setup
│       └── story_machine_wiring_diagram.svg
├── API/                        # Backend API (optional controller)
├── MCP/                        # Additional modules/protocols
└── README.md                   # This file
```

## Quick Start

### 1. Hardware Setup

Refer to [Arduino/Docs/VRAH wiring.md](./Arduino/Docs/VRAH%20wiring.md) for:
- Pin assignments and component wiring
- LED resistor values and power connections
- Servo and buzzer configurations
- Timer conflict resolution

### 2. Load the Sketch

1. Open `Arduino/Scripts/VRAH.ino` in the Arduino IDE
2. Select **Tools → Board → Arduino Uno**
3. Connect your Arduino via USB
4. Upload the sketch

### 3. Send Commands

Open the Serial Monitor (9600 baud) and send commands:

```
L:R:1          → Red LED on
L:B:128        → Blue LED 50% brightness
SV:90          → Servo to 90°
SC:THUNDER     → Trigger thunder scene
TN:440:500     → 440Hz tone for 500ms
```

**Full command reference** available in [VRAH wiring.md](./Arduino/Docs/VRAH%20wiring.md#command-protocol)

### Command-Line Interface (CLI)

A simple Python CLI is implemented in `API/cli.py` so you can send commands directly to the Arduino over USB without using the Serial Monitor.

Example usage:

```
python API/cli.py SC:THUNDER
python API/cli.py L:R:1
python API/cli.py SV:90:S
```

The CLI auto-detects a connected Arduino-compatible serial port and forwards the command over 9600 baud. The supported command set is documented in `COMMANDS.md`.

> Note: The CLI requires Python and the `pyserial` package (`pip install pyserial`).

## Requirements

- **Hardware:**
  - Arduino Uno R3 (or compatible)
  - 5× LEDs (330Ω resistors)
  - 2× Buzzers (active & passive)
  - 1× SG90 Servo motor
  - Breadboard & jumper wires
  - USB cable for programming

- **Software:**
  - Arduino IDE 1.8.x or later
  - Servo library (included with IDE)

## Key Technical Notes

- **Memory constraint:** 2KB SRAM — use `F()` macro for string literals
- **Timer conflicts:** Servo uses Timer1; tone() uses Timer2; Blue/Green LEDs safely use Timer0
- **Serial protocol:** 9600 baud, text commands with colon delimiters

## API & Extended Control

The `API/` folder contains optional REST/HTTP endpoints for remote story triggering. The `MCP/` folder holds additional protocol modules for integration with larger systems.

## License
[MIT](./LICENSE)

## Author

[KRI77](https://github.com/kri77)

---

For detailed electrical diagrams, see [story_machine_wiring_diagram.svg](./Arduino/Docs/story_machine_wiring_diagram.svg)

# VRAH — Component Documentation

## Project Overview
Component overview for the automatic story teller VRAH - Villa Roland Automatiske Historieforteller
---

## Components

### LEDs
| Color | Pin | Type     | Resistor |
|-------|-----|----------|----------|
| Red   | 2   | Digital  | 330Ω     |
| Yellow| 4   | Digital  | 330Ω     |
| Blue  | 5~  | PWM ✦    | 330Ω     |
| Green | 6~  | PWM ✦    | 330Ω     |
| White | 10  | Digital  | 330Ω     |

PWM = supports brightness fading via analogWrite()

### Buzzers
| Type    | Pin | Notes                          |
|---------|-----|--------------------------------|
| Active  | 7   | Fixed tone, on/off only        |
| Passive | 8   | Variable tone, use tone()      |

### Servo Motor
| Wire colour       | Connect to |
|-------------------|------------|
| Black             | GND        |
| Red               | 5V         |
| White             | Pin 9~     |

---

## Full Pin Map
| Pin  | Component       | Control method   |
|------|-----------------|------------------|
| 2    | Red LED         | digitalWrite()   |
| 4    | Yellow LED      | digitalWrite()   |
| 5~   | Blue LED        | analogWrite()    |
| 6~   | Green LED       | analogWrite()    |
| 7    | Active buzzer   | digitalWrite()   |
| 8    | Passive buzzer  | tone()           |
| 9~   | Servo (signal)  | Servo library    |
| 10   | White LED       | digitalWrite()   |
| 5V   | Servo (power)   | —                |
| GND  | All components  | —                |

---

## Wiring Rules
- All LED short legs (−) connected to GND rail on breadboard
- All LED long legs (+) with a 330Ω resistor before the Arduino pin
- Active buzzer: S=PIN 7 , + connected to 5V rail on the breadboard, - connected to the GND rail
- Passive buzzer: S=PIN 8 , + connected to 5V rail on the breadboard, - connected to the GND rail
- Servo: Controller=PIN 9 , + connected to 5V rail on the breadboard, - connected to the GND rail

---

## Important Constraints — Arduino Uno R3

### Timer Conflicts
| Issue                                    | Cause       | Solution                          |
|------------------------------------------|-------------|-----------------------------------|
| Servo disables PWM on pins 9 & 10       | Timer1      | Only use pin 9 for servo          |
| tone() disables analogWrite on pins 3 & 11 | Timer2   | Put fading LEDs on pins 5 & 6     |
| Blue and Green LEDs on pins 5 & 6       | Timer0 safe | No conflicts — fading works fine  |

### Memory
- Only 2KB SRAM — use F() macro for all string literals
- Example: `Serial.println(F("OK"));` not `Serial.println("OK");`

---

## Command Protocol
| Command      | Effect                          |
|--------------|---------------------------------|
| L:R:1        | Red LED on                      |
| L:R:0        | Red LED off                     |
| L:B:128      | Blue LED 50% brightness         |
| L:G:80       | Green LED dim                   |
| L:ALL:0      | All LEDs off                    |
| SV:90        | Servo to 90° (fast)             |
| SV:0:S       | Servo to 0° (slow)              |
| TN:440:500   | Passive buzzer 440Hz for 500ms  |
| BZ:1         | Active buzzer on                |
| BZ:0         | Active buzzer off               |
| SC:THUNDER   | Thunder scene                   |
| SC:FIRE      | Fire flicker scene              |
| SC:SPOOKY    | Spooky green + eerie tone       |
| SC:JUMP      | Jump scare                      |
| SC:CREAK     | Creaking door                   |
| SC:HEART     | Heartbeat pulse                 |
| SC:NIGHT     | Night atmosphere (blue fade)    |
| SC:WIND      | Wind sound sweep                |
| SC:CALM      | Calm night                      |
| SC:CHASE     | High paced chase                |
| SC:OFF       | Everything off                  |

---


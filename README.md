# Bluetooth Home Automation (Single Channel, Arduino)

A small Arduino project that switches one relay from a phone over Bluetooth. A serial Bluetooth module receives a single character, and the Arduino turns the relay on or off.

> **Status:** firmware is available in this repository. Photos, a demo video and recorded test results have not been added yet (see [Demo](#demo)). This README describes what the code does, not tested range or reliability.

## Overview

The phone connects to the Bluetooth module and sends one character at a time:

| Character received | Action |
|---|---|
| `1` | Relay ON |
| `0` | Relay OFF |
| anything else | ignored |

The sketch prints `RELAY ON` / `RELAY OFF` to the USB serial monitor so you can see what was received.

## Features

- One-channel relay control from a phone
- Relay is **off** at power-up and after every reset
- Status messages on the USB serial monitor (9600 baud)
- Sends `System Ready` to the Bluetooth side at start-up
- Short, readable code with no libraries to install

## Hardware

Items marked **(to confirm)** are not recorded in the project files, so they are left open on purpose.

| Component | Notes |
|---|---|
| Arduino-compatible board | **(to confirm)** model. The sketch uses digital pins 2, 3 and 8 and `SoftwareSerial` |
| Serial Bluetooth module | UART module running at 9600 baud. Exact module (for example HC-05 / HC-06) **(to confirm)** |
| Relay module | Switched **ON by a LOW signal** (active-low), judging by the code. Exact module **(to confirm)** |
| Load / device being switched | **(to confirm)** |
| Phone app | Any app that can send the characters `1` and `0` over Bluetooth serial. App used **(to confirm)** |
| Power supply, jumper wires | **(to confirm)** |

## Pin configuration

| Arduino pin | Connected to | Direction |
|---|---|---|
| D2 (`BT_RX`) | Bluetooth module `TXD` | Input to Arduino |
| D3 (`BT_TX`) | Bluetooth module `RXD` | Output from Arduino |
| D8 (`DEVICE_PIN`) | Relay module `IN` | Output |

Grounds of the Arduino, Bluetooth module and relay module must be common. See [`docs/wiring.md`](docs/wiring.md).

## Working principle

1. At start-up the relay pin is driven **HIGH**, which switches an active-low relay module **off**.
2. The sketch listens on a software serial port (pins 2 and 3, 9600 baud).
3. When `1` arrives, the pin is driven **LOW** (relay on). When `0` arrives, it is driven **HIGH** (relay off).
4. The state is kept in the `deviceState` variable and printed to the USB serial monitor.

## Software requirements

- [Arduino IDE](https://www.arduino.cc/en/software) (or `arduino-cli`)
- `SoftwareSerial` library (included with the Arduino IDE; no extra install)
- A phone with a Bluetooth serial terminal / controller app

## Setup and run

1. Wire the circuit as in the pin table.
2. Open `firmware/home_automation_single_channel/home_automation_single_channel.ino` in the Arduino IDE.
3. Select your board and port under **Tools**.
4. Upload the sketch.
5. Pair your phone with the Bluetooth module (pairing PIN depends on the module).
6. Open a Bluetooth serial app, connect, and send `1` to switch the relay on and `0` to switch it off.
7. Open the Serial Monitor at **9600 baud** to see `RELAY ON` / `RELAY OFF`.

> The sketch has not been compiled or run as part of preparing this repository; the original project was only reorganised and commented.

## Safety

If the relay switches mains-voltage equipment, the wiring must be done safely: use a relay module rated for the load, keep mains wiring insulated and enclosed, and never work on it while it is powered. If you are not experienced with mains wiring, test with a low-voltage load first.

## Repository structure

```
bluetooth-home-automation-arduino/
├── firmware/
│   └── home_automation_single_channel/
│       └── home_automation_single_channel.ino   # main sketch
├── docs/
│   ├── wiring.md                                # connection diagram
│   └── images/                                  # photos / screenshots (to be added)
├── .gitignore
├── LICENSE
└── README.md
```

## Notes on the code

Points noticed while documenting the sketch. The code is unchanged; these are open items, not test results.

- The relay state is not reported back to the phone; only `System Ready` is sent at start-up. The ON/OFF messages go to the USB serial monitor only.
- The relay always starts OFF after a reset or power loss, so a previously ON state is not restored.
- Commands are single characters, so line endings sent by some terminal apps (`\n`, `\r`) are simply ignored.
- The Arduino's `D3` output is 5 V, while some Bluetooth modules expect 3.3 V on their `RXD` pin. How the original build handled this is not recorded.

## Demo

- Photo of the setup: _to be added_ (`docs/images/`)
- Phone app screenshot: _to be added_
- Demo video: _to be added_

## License

Released under the [MIT License](LICENSE).

## Author

Maintained by [@tejasmore10](https://github.com/tejasmore10).

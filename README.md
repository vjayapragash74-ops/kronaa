
# KRONA V3 — Independent AI Voice Assistant

KRONA V3 is a standalone AI assistant project using two ESP8266 ESP-12E NodeMCU boards and a Gemini-powered cloud server.

## Hardware

- 2 × ESP8266 ESP-12E NodeMCU
- 1 × ST7735 TFT display
- 2 × TTP223 touch sensors
- 1 × INMP441 I2S microphone
- 1 × MAX98357A I2S amplifier
- 1 × 8Ω 3W speaker
- 1 × 3.7V rechargeable battery

## Features

### Visual interface
- Cyan digital eyes
- Eye animations and blinking
- Expressions and colours
- Dashboard
- Visual games

### Interaction
- Two touch controls
- Voice input and output
- Experimental Hey KRONA wake-word detection
- Voice-controlled settings

### Artificial intelligence
- Gemini AI
- Cloud communication
- Secure device authentication
- Automatic Wi-Fi reconnection

### Offline features
- Local display
- Eye animations
- Touch interaction
- Local games and settings

## Project files

- `KRONA_BOARD_1.ino` — Display controller
- `KRONA_BOARD_2.ino` — Interaction controller
- `main.py` — Cloud AI server
- `requirements.txt` — Server dependencies
- `render.yaml` — Render deployment
- `FIRMWARE_README.md` — Firmware documentation
- `SERVER_README.md` — Server documentation

## Development status

KRONA V3 is under development.

All hardware interfaces, audio functions, cloud integration and wake-word functionality require integration and validation before the project can be considered complete.

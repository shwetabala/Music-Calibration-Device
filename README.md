# Music Calibration Device: OLED Display

The Music Calibration Device is an embedded system that listens to a piano and turns what it hears into visual feedback. It has two independent parts: an LED visualizer and an OLED sheet music display.

This repository contains the OLED software. It samples audio from a microphone, estimates the frequency of a single note, and draws that note on a treble staff.

## How It Works

1. **Sample:** takes 1,000 readings from the 12-bit ADC at 5 kHz (a 0.2-second window) and converts them to voltages.
2. **High-pass filter:** applies a first-order digital filter to remove the DC offset and low-frequency drift, which centers the wave on zero.
3. **Calculate frequency:** counts upward zero crossings, one per cycle, and multiplies by five to get hertz.
4. **Select the note:** compares the frequency with all 12 notes across several octaves and accepts a match within ±5 Hz.
5. **Draw it:** redraws the staff with the note's letter on its line or space. Sharps are marked `(s)`.

The last note stays on the screen until a new one is recognized.

## Hardware

| Part | Connection |
| --- | --- |
| ESP32 microcontroller | Runs this code |
| Microphone preamplifier | Output to GPIO 34 (analog input) |
| SparkFun Qwiic OLED, 1.3 in, 128 × 64 | I²C (SDA and SCL) through a Qwiic connector |

## Running the Code

1. Install the Arduino IDE with ESP32 board support.
2. In the Library Manager, install **SparkFun Qwiic OLED**.
3. Open `OLED_Display/OLED_Display.ino`, select your ESP32 board and port, and click Upload.
4. Open the Serial Monitor at 115200 baud to see the measured frequency.

## Limitations

- It identifies notes correctly only from a pure sine wave. Harmonics in a real piano note add extra zero crossings, which throw off the frequency estimate.
- It detects one note at a time, with a resolution of 5 Hz.
- At a 5 kHz sample rate, it cannot measure frequencies above 2.5 kHz, so the highest notes in the code are never matched.
- The display shows the note's name but not its octave.

A next step is to add an analog RC low-pass filter to suppress harmonics before sampling.

## About This Project

This was a two-person final project at COSMOS in July 2026. I wrote the OLED software in this repository. My teammate assembled the LED hardware, coded the LED note detection, and worked on the analog filtering.

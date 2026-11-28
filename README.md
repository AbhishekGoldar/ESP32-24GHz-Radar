# ESP32-S3 Human Tracking Radar

A prototype human-tracking radar using an **ESP32-S3 N16R8**, an
**HLK-LD2450 24 GHz mmWave radar module**, and a **0.96-inch SSD1306
128×64 I²C OLED**.

The LD2450 sends target-position data to the ESP32-S3 over UART. The
ESP32-S3 processes the coordinates, calculates distance, and displays
target markers on the OLED.

## Features

-   Radar-style OLED interface.
-   Designed to display up to three targets reported by the LD2450.
-   Target X/Y coordinates and distance calculation.
-   Serial Monitor output for target coordinates, speed, and distance.

> **Prototype note:** Verify the frame parser and readings with your
> hardware before relying on them. This project detects radar targets;
> it does not identify people. Other moving objects and reflections may
> also be detected.

## Hardware

-   ESP32-S3 N16R8 development board
-   HLK-LD2450 mmWave radar module
-   0.96-inch SSD1306 I²C OLED (128×64)
-   Suitable regulated 5 V supply for the LD2450
-   Jumper wires

## Wiring

### OLED → ESP32-S3

  OLED   ESP32-S3
  ------ ----------
  VCC --> 3.3 V
  
  GND --> GND
  
  SDA --> GPIO 8
  
  SCL --> GPIO 9
  

### HLK-LD2450 → ESP32-S3

  LD2450   ESP32-S3
  -------- -------------------
  VCC  -->  5 V supply
  
  GND  --> Common GND
  
  TX   -->  GPIO 17 (UART RX)
  
  RX   -->  GPIO 18 (UART TX)
  

![Components](Components/ESP32S3_LD2450_OLED_Connection_Diagram-1.svg)



**Electrical safety:** ESP32-S3 GPIO uses 3.3 V logic. Never apply 5 V
to an ESP32-S3 GPIO. Check the exact radar breakout-board power
requirements, and connect the radar and ESP32-S3 grounds together.
Confirm that the selected GPIO pins are available on your particular
board.

## Software

-   Arduino IDE with ESP32 board support
-   Adafruit GFX Library
-   Adafruit SSD1306 Library

## Firmware configuration

  Setting            Value
  ------------------ -------------------
  OLED controller --> SSD1306
  
  OLED resolution --> 128×64
  
  OLED I²C address--> `0x3C`
  
  OLED SDA / SCL  --> GPIO 8 / GPIO 9
  
  Radar UART     -->  UART2
  
  Radar baud rate --> 256000
  
  Radar RX / TX  -->  GPIO 17 / GPIO 18
  
  UART format    -->  8N1
  


BOM
---
![Components](Radar_Project_BOM.csv)


If the OLED does not respond at `0x3C`, scan the I²C bus and update the
address in the sketch.

## Setup and upload

1.  Connect the OLED to the ESP32-S3.
2.  Upload the OLED test sketch and confirm that the display works.
3.  Connect the LD2450 using the wiring table.
4.  Confirm that the LD2450 is configured to output its standard
    target-data stream.
5.  Open the integrated radar sketch in Arduino IDE.
6.  Select the correct ESP32-S3 board and serial port.
7.  Install the required libraries and upload the sketch.
8.  Open Serial Monitor at **115200 baud** to view diagnostic output.
9.  Test the radar by moving through its detection area.

The radar UART is configured for **256000 baud, 8 data bits, no parity,
and 1 stop bit (8N1)**.

## How it works

1.  The LD2450 sends target data over UART.
2.  The ESP32-S3 reads and parses radar frames.
3.  The firmware extracts target coordinates and speed.
4.  It calculates distance from the X/Y coordinates.
5.  It maps target coordinates onto the OLED display.

## Troubleshooting

-   **OLED blank:** Check power, GND, SDA/SCL, I²C address, and library
    installation.
-   **No radar targets:** Check shared ground, TX-to-RX wiring, UART
    pins, baud rate, and LD2450 output configuration.
-   **Unexpected coordinates:** Validate the parser and coordinate
    format against the LD2450 protocol documentation.
-   **Markers missing or crowded:** The 128×64 OLED has limited
    resolution and display area.

## Possible improvements

-   Smooth target positions to reduce jitter.
-   Add movement trails and direction indicators.
-   Make radar range and screen scaling configurable.
-   Improve UART frame synchronization and data validation.
-   Upgrade to a colour TFT for a more detailed interface.

<img width="629" height="266" alt="Screenshot 2026-12-16 at 7 15 42 PM" src="https://github.com/user-attachments/assets/65829319-c533-4680-9330-7add18b193f2" />
<img width="676" height="688" alt="Screenshot 2026-12-16 at 7 15 29 PM" src="https://github.com/user-attachments/assets/86a0f208-f052-421b-8424-9e2220ad61ef" />
<img width="572" height="584" alt="Screenshot 2026-12-16 at 7 15 15 PM" src="https://github.com/user-attachments/assets/85ce21c1-bf40-4801-b392-ab25885a68be" />



# Tri-Channel Buck-Boost Converter V2

A four-layer PCB featuring three independently adjustable buck-boost converter channels with a shared DC input and an OLED voltage monitoring system.

## Specifications

- Input voltage: 9–35V DC
- Target output voltage: 2–41V
- Desired output limit: VIN + 6V
- Target output current: 5A per channel
- Controller: LT8390
- PCB dimensions: 157 × 160 mm
- Four-layer PCB

## What's New in V2?

- OLED voltage monitoring
- ATtiny1616 microcontroller
- ADS1115 16-bit ADC
- Integrated 3.3V auxiliary power supply
- UPDI programming header
- Arduino firmware
- Updated PCB layout and silkscreen

## Connector Details

| Connector | Function |
|---|---|
| J1 | Main DC input |
| J2 | Channel 1 output |
| J4 | Channel 2 output |
| J6 | Channel 3 output |
| J3 | UPDI programming |
| J5 | OLED display |

## Programming the Microcontroller

1. Open the firmware from the `Buck_Boost_Display` folder in Arduino IDE.
2. Install the megaTinyCore board package.
3. Install the following libraries:
   - Adafruit ADS1X15
   - Adafruit GFX Library
   - Adafruit SSD1306
4. Select ATtiny1616 with a 10 MHz internal clock.
5. Compile the firmware.
6. On a validated board, connect a compatible UPDI programmer to J3 and upload the firmware.

### J3 Programming Pinout

| Pin | Function |
|---|---|
| 1 | 3.3V |
| 2 | UPDI |
| 3 | GND |

The firmware only needs to be uploaded once. It is stored in the microcontroller's flash memory.

## OLED Display

The firmware is designed for a 128 × 64 SSD1306 I2C OLED with address `0x3C`.

### J5 Display Pinout

| Pin | Function |
|---|---|
| 1 | GND |
| 2 | 3.3V |
| 3 | SCL |
| 4 | SDA |

Verify the OLED module's voltage compatibility and pin arrangement before connecting it.

The display automatically shows the input voltage and all three output voltages.

Example display:

```
     TRI-CHANNEL
    BUCK BOOST V2
---------------------
INPUT         24.00 V
OUT 1         12.00 V
OUT 2          5.00 V
OUT 3         30.00 V
```

## Intended Operation

After the hardware has been independently reviewed, corrected and safely validated:

1. The main DC supply connects to J1.
2. The onboard auxiliary regulator powers the microcontroller, ADC and OLED.
3. RV1, RV2 and RV3 independently adjust the three output voltages.
4. The OLED displays the input and output voltages in real time.
5. Loads connect to their respective output terminals within verified voltage, current and power limits.

The OLED is used for monitoring only. Output voltage adjustment is performed manually using the potentiometers.

## Important Limitations

This is an educational CAD-only project and is not ready for manufacturing or powered operation.

- The shared 5A input fuse is insufficient for the intended full-load operation of all three channels.
- The VIN + 6V limit is not implemented in hardware.
- Component ratings, PCB current capacity and thermal performance require validation.
- Reverse-polarity protection is not implemented.
- Voltage measurements require calibration.
- Firmware has compiled successfully but has not been tested on physical hardware.
- Some component bodies are missing from the 3D model.
- The retained LTspice simulation covers the original power stage only.

ERC and DRC checks do not establish electrical safety or hardware functionality.

## Software Used

- KiCad
- LTspice
- Arduino IDE

## License

CERN Open Hardware Licence – Permissive Version 2.

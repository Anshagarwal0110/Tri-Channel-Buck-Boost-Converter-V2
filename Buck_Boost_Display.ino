
#include <Wire.h>
#include <Adafruit_ADS1X15.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_ADDRESS 0x3C
#define ADC_ADDRESS 0x48

Adafruit_SSD1306 display(
  SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1
);

Adafruit_ADS1115 ads;

// Read voltage in hundredths of a volt
uint16_t readVoltage(uint8_t channel) {
  int32_t total = 0;

  for (uint8_t i = 0; i < 4; i++) {
    total += ads.readADC_SingleEnded(channel);
  }

  if (total < 0) total = 0;

  // 16:1 voltage divider
  // Four-sample averaging
  return (total + 10) / 20;
}

void showVoltage(
  const char* label, uint16_t voltage, uint8_t y
) {
  display.setCursor(0, y);
  display.print(label);

  display.setCursor(75, y);
  display.print(voltage / 100);
  display.print('.');

  if (voltage % 100 < 10) {
    display.print('0');
  }

  display.print(voltage % 100);
  display.print(F(" V"));
}

void setup() {
  Wire.begin();
  Wire.setClock(100000);

  if (!display.begin(
      SSD1306_SWITCHCAPVCC, OLED_ADDRESS)) {
    while (true) {
      delay(100);
    }
  }

  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);

  if (!ads.begin(ADC_ADDRESS)) {
    display.setCursor(0, 15);
    display.println(F("ADC ERROR"));
    display.println(F("Check ADS1115"));
    display.display();

    while (true) {
      delay(100);
    }
  }

  ads.setGain(GAIN_ONE);
}

void loop() {
  uint16_t vin = readVoltage(0);
  uint16_t out1 = readVoltage(1);
  uint16_t out2 = readVoltage(2);
  uint16_t out3 = readVoltage(3);

  display.clearDisplay();

  display.setCursor(31, 0);
  display.print(F("TRI-CHANNEL"));

  display.setCursor(25, 9);
  display.print(F("BUCK BOOST V2"));

  display.drawFastHLine(
    0, 19, 128, SSD1306_WHITE
  );

  showVoltage("INPUT", vin, 24);
  showVoltage("OUT 1", out1, 34);
  showVoltage("OUT 2", out2, 44);
  showVoltage("OUT 3", out3, 54);

  display.display();
  delay(500);
}

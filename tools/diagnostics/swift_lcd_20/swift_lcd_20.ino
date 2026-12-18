#include <Adafruit_ST7789.h>
#include <SPI.h>

namespace {
constexpr int kSclk = 17;
constexpr int kMosi = 16;
constexpr int kDc = 15;
constexpr int kCs = 14;
constexpr uint32_t kSpiHz = 1000000;

class SlowST7789 : public Adafruit_ST7789 {
 public:
  using Adafruit_ST7789::Adafruit_ST7789;

  void begin(uint32_t) override {
    Adafruit_ST7789::begin(kSpiHz);
  }
};

SlowST7789 display(&SPI, kCs, kDc, -1);
}

void setup() {
  Serial.begin(115200);
  SPI.begin(kSclk, -1, kMosi, -1);
  display.init(240, 320);
  display.setRotation(2);
  display.setTextSize(2);
  display.setTextColor(ST77XX_BLACK);
}

void loop() {
  const uint16_t colors[] = {ST77XX_WHITE, ST77XX_RED, ST77XX_GREEN, ST77XX_BLUE};
  const char* names[] = {"white", "red", "green", "blue"};
  for (int i = 0; i < 4; ++i) {
    display.fillScreen(colors[i]);
    if (i == 0) {
      display.setCursor(0, 0);
      display.print("hello world");
    }
    Serial.printf("SWIFT-LCD-20: %s frame sent at 1 MHz\n", names[i]);
    delay(1500);
  }
}

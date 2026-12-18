// Drive one LCD signal at a time slowly enough to read with a multimeter.
constexpr int kPins[] = {14, 15, 16, 17};
constexpr const char* kNames[] = {"CS", "DC", "SDA", "SCL"};
constexpr unsigned long kIntervalMs = 4000;

int active = 3;
bool high = false;
unsigned long lastChange = 0;

void selectPin(int index) {
  for (int i = 0; i < 4; ++i) {
    // Keep the LCD deselected when testing any other line.
    digitalWrite(kPins[i], i == 0 ? HIGH : LOW);
  }
  active = index;
  high = false;
  digitalWrite(kPins[active], LOW);
  lastChange = millis();
  Serial.printf("LCD pin test: %s GPIO %d LOW\n", kNames[active], kPins[active]);
}

void setup() {
  Serial.begin(115200);
  for (int pin : kPins) {
    pinMode(pin, OUTPUT);
  }
  Serial.println("LCD pin test: send 1=CS, 2=DC, 3=SDA, 4=SCL");
  selectPin(3);
}

void loop() {
  if (Serial.available()) {
    int command = Serial.read();
    if (command >= '1' && command <= '4') {
      selectPin(command - '1');
    }
  }

  if (millis() - lastChange >= kIntervalMs) {
    lastChange = millis();
    high = !high;
    digitalWrite(kPins[active], high ? HIGH : LOW);
    Serial.printf("LCD pin test: %s GPIO %d %s\n",
                  kNames[active], kPins[active], high ? "HIGH" : "LOW");
  }
  delay(10);
}

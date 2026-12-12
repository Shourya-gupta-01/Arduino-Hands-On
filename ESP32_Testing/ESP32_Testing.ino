#define ONBOARD_LED 2  // Connected to pin G2 on your 38-pin ESP32

unsigned long count = 0;

void setup() {
  pinMode(ONBOARD_LED, OUTPUT);
  Serial.begin(115200);
  delay(1000);  // Give Serial Monitor time to connect after reset

  Serial.println();
  Serial.println("=== ESP32 Hardware Check ===");
  Serial.print("Chip Model: ");
  Serial.println(ESP.getChipModel());
  Serial.print("CPU Freq (MHz): ");
  Serial.println(ESP.getCpuFreqMHz());
  Serial.print("Free Heap (bytes): ");
  Serial.println(ESP.getFreeHeap());
  Serial.println("Status: WORKING");
}

void loop() {
  count++;
  digitalWrite(ONBOARD_LED, HIGH);
  Serial.print("[");
  Serial.print(count);
  Serial.println("] LED ON - ESP32 alive");
  delay(500);

  digitalWrite(ONBOARD_LED, LOW);
  Serial.print("[");
  Serial.print(count);
  Serial.println("] LED OFF");
  delay(500);
}

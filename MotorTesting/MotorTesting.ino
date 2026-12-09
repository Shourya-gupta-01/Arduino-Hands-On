const int AIN1 = 6;    // PWM pin Motor 1
const int AIN2 = 5;    // PWM pin Motor 1
const int BIN1 = 10;   // PWM pin Motor 2
const int BIN2 = 9;    // PWM pin Motor 2

void setup() {
  pinMode(AIN1, OUTPUT);
  pinMode(AIN2, OUTPUT);
  pinMode(BIN1, OUTPUT);
  pinMode(BIN2, OUTPUT);
  pinMode(LED_BUILTIN, OUTPUT);
}

void loop() {

  // Motor running
  digitalWrite(LED_BUILTIN, HIGH);
  analogWrite(AIN1, 200);
  analogWrite(BIN1, 200);
  digitalWrite(AIN2, LOW);
  digitalWrite(BIN2, LOW);
  delay(2000);

  // Motor stop
  digitalWrite(LED_BUILTIN, LOW);
  digitalWrite(AIN1, LOW);
  digitalWrite(BIN1, LOW);
  digitalWrite(BIN2, LOW);
  digitalWrite(AIN2, LOW);
  delay(2000);
}

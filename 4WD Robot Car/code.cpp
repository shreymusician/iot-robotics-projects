int ENA = 25;
int ENB = 33;

int IN1 = 26;
int IN2 = 27;
int IN3 = 14;
int IN4 = 12;

void setup() {
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  // PWM setup
  ledcSetup(0, 1000, 8);
  ledcAttachPin(ENA, 0);

  ledcSetup(1, 1000, 8);
  ledcAttachPin(ENB, 1);
}

void loop() {

  // FORWARD
  forward(180);
  delay(3000);

  stopCar();
  delay(1000);

  // BACKWARD
  backward(180);
  delay(3000);

  stopCar();
  delay(1000);

  // LEFT
  left(180);
  delay(3000);

  stopCar();
  delay(1000);

  // RIGHT
  right(180);
  delay(3000);

  stopCar();
  delay(2000);
}

// ================= FUNCTIONS =================

void forward(int speed) {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
  ledcWrite(0, speed);
  ledcWrite(1, speed);
}

void backward(int speed) {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
  ledcWrite(0, speed);
  ledcWrite(1, speed);
}

void left(int speed) {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
  ledcWrite(0, speed);
  ledcWrite(1, speed);
}

void right(int speed) {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
  ledcWrite(0, speed);
  ledcWrite(1, speed);
}

void stopCar() {
  ledcWrite(0, 0);
  ledcWrite(1, 0);
}
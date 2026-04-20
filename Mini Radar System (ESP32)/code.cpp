#define TRIG_PIN 5
#define ECHO_PIN 18

long duration;
float distance;

const int buzzerPin = 23;

void setup() {
  Serial.begin(115200);
  ledcSetup(0, 2000, 8);     // PWM channel 0, base freq, resolution
  ledcAttachPin(buzzerPin, 0);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
}

void loop() {
  // Clear trigger
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);

  // Send 10µs pulse
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  // Read echo time
  duration = pulseIn(ECHO_PIN, HIGH);

  // Convert to distance (cm)
  distance = duration * 0.034 / 2;

  Serial.print("Distance: ");
  Serial.print(distance);
  Serial.println(" cm");

  delay(100);
  
  if(distance < 40)
  {
    int del = map(distance, 0, 30, 150, 300);

    ledcWriteTone(0,800);
    delay(del);
    ledcWriteTone(0,0);
    delay(del/2);
  }

  else 
  {
    return;
  }
}
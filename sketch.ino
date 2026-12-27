#define TRIG 9
#define ECHO 10
#define BUZZER 8
#define LED 7

long duration;
int distance;

void setup() {
  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);
  pinMode(BUZZER, OUTPUT);
  pinMode(LED, OUTPUT);

  Serial.begin(9600);
}

void loop() {

  // Send ultrasonic signal
  digitalWrite(TRIG, LOW);
  delayMicroseconds(2);

  digitalWrite(TRIG, HIGH);
  delayMicroseconds(10);

  digitalWrite(TRIG, LOW);

  // Receive reflected signal
  duration = pulseIn(ECHO, HIGH, 30000);

  // Calculate distance
  if (duration == 0) {
    distance = 999;
  } else {
    distance = duration * 0.034 / 2;
  }

  // Display distance
  Serial.print("Distance: ");
  Serial.print(distance);
  Serial.println(" cm");

  // Obstacle detection
  if (distance <= 50) {
    digitalWrite(LED, HIGH);
    tone(BUZZER, 1000);
  }
  else {
    digitalWrite(LED, LOW);
    noTone(BUZZER);
  }

  delay(200);
}



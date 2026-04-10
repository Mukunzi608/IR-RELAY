// -------- PIN SETUP --------
const int pirPin = 13;
const int echoPin = 12;
const int trigPin = 11;

const int mq2Pin = A0;
const int soundPin = 6;

const int ledUltrasonic = 10;
const int ledSound = 7;
const int ledMotion = 9;

const int buzzerPin = 8;

long duration;
int distance;

void setup() {
  pinMode(pirPin, INPUT);
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  pinMode(ledUltrasonic, OUTPUT);
  pinMode(ledSound, OUTPUT);
  pinMode(ledMotion, OUTPUT);
  pinMode(buzzerPin, OUTPUT);

  Serial.begin(9600);

  // PIR warm-up message
  Serial.println("System Starting... Wait for PIR calibration (30 sec)");
  delay(30);  // allow PIR to stabilize
}

void loop() {

  // -------- PIR SENSOR --------
  int motion = digitalRead(pirPin);

  if (motion == HIGH) {
    digitalWrite(ledMotion, HIGH);
  } else {
    digitalWrite(ledMotion, LOW);
  }

  // -------- ULTRASONIC SENSOR --------
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);

  digitalWrite(trigPin, LOW);

  duration = pulseIn(echoPin, HIGH);
  distance = duration * 0.034 / 2;

  if (distance > 0 && distance < 20) {
    digitalWrite(ledUltrasonic, HIGH);
  } else {
    digitalWrite(ledUltrasonic, LOW);
  }

  // -------- MQ-2 GAS SENSOR --------
  int gasValue = analogRead(mq2Pin);

  if (gasValue > 300) {
    digitalWrite(buzzerPin, HIGH);
  } else {
    digitalWrite(buzzerPin, LOW);
  }

  // -------- SOUND SENSOR --------
  int soundValue = digitalRead(soundPin);

  if (soundValue >100) {
    digitalWrite(ledSound, HIGH);
  } else {
    digitalWrite(ledSound, LOW);
  }

  // -------- SERIAL MONITOR --------
  Serial.print("Motion: ");
  Serial.print(motion);

  Serial.print(" | Distance: ");
  Serial.print(distance);
  Serial.print(" cm");

  Serial.print(" | Gas: ");
  Serial.print(gasValue);

  Serial.print(" | Sound: ");
  Serial.println(soundValue);

  delay(200);
}
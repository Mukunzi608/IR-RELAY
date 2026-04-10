#include <ESP8266WiFi.h>
#include <ESP8266HTTPClient.h>

// WiFi credentials
const char* ssid = "Dynasoft AC";
const char* password = "dynasoft...";

// ⚠️ Replace with your PC IP (NOT localhost)
const char* serverName = "http://192.168.1.160/L5NIT/insert.php";

// Pins
#define trigPin D5
#define echoPin D6

#define ledRed D1
#define ledGreen D2
#define ledBlue D3

WiFiClient client;

long duration;
int distance;

void setup() {
  Serial.begin(115200);

  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  pinMode(ledRed, OUTPUT);
  pinMode(ledGreen, OUTPUT);
  pinMode(ledBlue, OUTPUT);

  // Connect WiFi
  WiFi.begin(ssid, password);
  Serial.print("Connecting");

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nConnected to WiFi");
}

// Send data to PHP
void sendData(int distance) {
  if (WiFi.status() == WL_CONNECTED) {
    HTTPClient http;

    String url = String(serverName) + "?distance=" + distance;

    http.begin(client, url);
    int httpResponseCode = http.GET();

    if (httpResponseCode > 0) {
      Serial.print("Data sent: ");
      Serial.println(distance);
    } else {
      Serial.print("Error: ");
      Serial.println(httpResponseCode);
    }

    http.end();
  }
}

void loop() {
  // Trigger ultrasonic
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);

  digitalWrite(trigPin, LOW);

  duration = pulseIn(echoPin, HIGH);
  distance = duration * 0.034 / 2;

  Serial.print("Distance: ");
  Serial.println(distance);

  // Turn OFF all LEDs
  digitalWrite(ledRed, LOW);
  digitalWrite(ledGreen, LOW);
  digitalWrite(ledBlue, LOW);

  if (distance <= 10) {
    digitalWrite(ledRed, HIGH);
    sendData(distance);
  } 
  else if (distance <= 15) {
    digitalWrite(ledGreen, HIGH);
    sendData(distance);
  } 
  else if (distance <= 20) {
    digitalWrite(ledBlue, HIGH);
    sendData(distance);
  }

  delay(1000);
}
#include <WiFi.h>             
#include <HardwareSerial.h>

const char* ssid = "YOUR_WIFI_NAME";
const char* password = "YOUR_WIFI_PASSWORD";

#define TRIG_PIN 25
#define ECHO_PIN 26
#define LED_PIN 2
#define CAM_TRIGGER 27

HardwareSerial gsm(1);
String phoneNumber = "+2507XXXXXXX";

void setup() {
  Serial.begin(115200);

  WiFi.begin(ssid, password);
  Serial.print("Connecting to WiFi");

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nWiFi connected!");
  Serial.print("IP Address: ");
  Serial.println(WiFi.localIP());

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(LED_PIN, OUTPUT);
  pinMode(CAM_TRIGGER, OUTPUT);

  gsm.begin(9600, SERIAL_8N1, 16, 17);

  delay(2000);
}

float readDistance() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);

  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  long duration = pulseIn(ECHO_PIN, HIGH);
  float distance = duration * 0.034 / 2;

  return distance;
}

void sendSMS(String msg) {
  gsm.println("AT+CMGF=1");
  delay(1000);
  gsm.println("AT+CMGS=\"" + phoneNumber + "\"");
  delay(1000);
  gsm.println(msg);
  delay(1000);
  gsm.write(26);
  delay(3000);
}


void loop() {
  float distance = readDistance();

  Serial.print("Distance: ");
  Serial.println(distance);

  if (distance > 0 && distance < 20) {

    digitalWrite(LED_PIN, HIGH);

    digitalWrite(CAM_TRIGGER, HIGH);
    delay(1000);
    digitalWrite(CAM_TRIGGER, LOW);

    sendSMS("ALERT! Obstacle detected. Camera activated.");

    delay(5000); 
  }
  else {
    digitalWrite(LED_PIN, LOW);
  }

  delay(500);
}
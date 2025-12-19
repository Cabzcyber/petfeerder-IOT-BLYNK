#define BLYNK_PRINT Serial

#define BLYNK_TEMPLATE_ID   "TMPL6jkNbXhGa"
#define BLYNK_TEMPLATE_NAME "ESP8266 Servo"
#define BLYNK_AUTH_TOKEN    "4YseN3Ky8ToAX86j7MmzQ2Ibq2CULoEm"
#include <ESP8266WiFi.h>
#include <BlynkSimpleEsp8266.h>
#include <Servo.h>
char ssid[] = "GFiber_2f958";
char pass[] = "bj4kCRGW";

Servo myServo;
int currentAngle = 90;
void moveServo(int targetAngle) {
  targetAngle = constrain(targetAngle, 0, 180);
  int step = (targetAngle > currentAngle) ? 1 : -1;

  while (currentAngle != targetAngle) {
    currentAngle += step;
    myServo.write(currentAngle);
    delay(10);
  }
}
BLYNK_WRITE(V1) { if (param.asInt()) moveServo(0); }
BLYNK_WRITE(V2) { if (param.asInt()) moveServo(90); }
BLYNK_WRITE(V3) { if (param.asInt()) moveServo(180); }

BLYNK_WRITE(V4) {
  int angle = param.asInt();
  moveServo(angle);
}
void setup() {
  Serial.begin(115200);
  myServo.attach(D4);
  myServo.write(currentAngle);
  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);
}
void loop() {
  Blynk.run();
}

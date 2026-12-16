#include <HX711.h>
#include <Servo.h>
#include <ESP8266WiFi.h>
#include <BlynkSimpleEsp8266.h>

#define DOUT D1
#define SCK D2
#define SERVO_PIN D5
#define RED_LED D6
#define GREEN_LED D7
#define BUZZER D3

float targetWeight = 60.0;
float gramsPerMs = 0.05;
float calibration_factor = 454;

HX711 scale;
Servo hopperServo;

int hopperOpenTime = 2000;

void setup() {
  Serial.begin(115200);

  Blynk.begin(auth, ssid, pass);

  scale.begin(DOUT, SCK);
  scale.set_scale(calibration_factor);
  scale.tare();

  hopperServo.attach(SERVO_PIN);
  hopperServo.write(0);

  pinMode(RED_LED, OUTPUT);
  pinMode(GREEN_LED, OUTPUT);
  pinMode(BUZZER, OUTPUT);

  Serial.println("Smart Weighing System with Blynk Ready...");
}

void loop() {
  Blynk.run();

  hopperServo.write(90);
  delay(hopperOpenTime);
  hopperServo.write(0);

  delay(2000);

  float weight = scale.get_units(5);
  float error = targetWeight - weight;
  int correction = error / gramsPerMs;

  Serial.print("Measured: ");
  Serial.print(weight, 2);
  Serial.print(" g | HopperTime: ");
  Serial.println(hopperOpenTime);

  digitalWrite(RED_LED, LOW);
  digitalWrite(GREEN_LED, LOW);
  digitalWrite(BUZZER, LOW);

  if (abs(error) <= 2.0) {
    Serial.println("Correct Weight");
    digitalWrite(GREEN_LED, HIGH);

  } else if (error > 0) {
    Serial.print("Underweight by ");
    Serial.print(error, 2);
    Serial.println(" g");

    hopperOpenTime += correction;
    digitalWrite(RED_LED, HIGH);
    digitalWrite(BUZZER, HIGH);

  } else {
    Serial.print("Overweight by ");
    Serial.print(-error, 2);
    Serial.println(" g");

    hopperOpenTime += correction;

    if (hopperOpenTime < 500) {
      hopperOpenTime = 500;
    }

    digitalWrite(RED_LED, HIGH);
    digitalWrite(BUZZER, HIGH);
  }

  Blynk.virtualWrite(V1, weight);
  Blynk.virtualWrite(V2, error);
  Blynk.virtualWrite(V3, hopperOpenTime);

  delay(3000);
}

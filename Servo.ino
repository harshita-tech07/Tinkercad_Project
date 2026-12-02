
#include <Servo.h>

Servo gate;

int trig = 2;
int echo = 3;

int redLED = 4;
int greenLED = 5;

int duration;
int distance;

void setup() {

  gate.attach(9);

  pinMode(trig, OUTPUT);
  pinMode(echo, INPUT);

  pinMode(redLED, OUTPUT);
  pinMode(greenLED, OUTPUT);

  gate.write(90);

  digitalWrite(greenLED, HIGH);
}

void loop() {

  digitalWrite(trig, LOW);
  delayMicroseconds(2);

  digitalWrite(trig, HIGH);
  delayMicroseconds(10);
  digitalWrite(trig, LOW);

  duration = pulseIn(echo, HIGH, 30000);

  distance = duration * 0.034 / 2;

  if (duration > 0 && distance < 10) {

    gate.write(0);

    digitalWrite(redLED, HIGH);
    digitalWrite(greenLED, LOW);

  }

  else {

    gate.write(90);

    digitalWrite(redLED, LOW);
    digitalWrite(greenLED, HIGH);

  }

  delay(200);
}

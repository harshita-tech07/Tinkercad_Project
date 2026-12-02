
#include <Wire.h>
#include <Adafruit_LiquidCrystal.h>
#include <Servo.h>

// LCD and Servo
Adafruit_LiquidCrystal lcd(0);
Servo door;

// Sensor pins
int pir = 2;
int trig = 3;
int echo = 4;

// Output pins
int buzzer = 6;
int redLED = 7;
int greenLED = 8;
int button = 9;

// Analog pins
int gasSensor = A0;
int tempSensor = A1;

// Variables
int systemOn = false;
int buttonState;
int lastButtonState = HIGH;

int gasValue;
int motion;

long duration;
int distance;

float temperature;

void setup()
{
  pinMode(pir, INPUT);
  pinMode(trig, OUTPUT);
  pinMode(echo, INPUT);

  pinMode(buzzer, OUTPUT);
  pinMode(redLED, OUTPUT);
  pinMode(greenLED, OUTPUT);

  pinMode(button, INPUT_PULLUP);

  door.attach(5);

  // Start LCD
  lcd.begin(16, 2);
  lcd.setBacklight(1);

  door.write(90);

  lcd.setCursor(0, 0);
  lcd.print("HOME SECURITY SYSTEM");

  lcd.setCursor(0, 1);
  lcd.print("System Ready");

  delay(2000);
  lcd.clear();
}

void loop()
{
  // Button control
  buttonState = digitalRead(button);

  if (buttonState == LOW && lastButtonState == HIGH)
  {
    systemOn = !systemOn;
    delay(250);
  }

  lastButtonState = buttonState;

  // Read gas sensor
  gasValue = analogRead(gasSensor);

  // Read temperature sensor (TMP36)
  int reading = analogRead(tempSensor);

  float voltage = reading * (5.0 / 1023.0);

  temperature = (voltage - 0.5) * 100;

  // Read PIR sensor
  motion = digitalRead(pir);

  // Ultrasonic sensor
  digitalWrite(trig, LOW);
  delayMicroseconds(2);

  digitalWrite(trig, HIGH);
  delayMicroseconds(10);

  digitalWrite(trig, LOW);

  duration = pulseIn(echo, HIGH, 30000);

  distance = duration * 0.034 / 2;

  // Security OFF
  if (systemOn == false)
  {
    door.write(90);

    digitalWrite(buzzer, LOW);
    digitalWrite(redLED, LOW);
    digitalWrite(greenLED, LOW);

    lcd.setCursor(0, 0);
    lcd.print("SYSTEM: OFF     ");

    lcd.setCursor(0, 1);
    lcd.print("Door Unlocked   ");
  }

  // Security ON
  else
  {
    door.write(0);

    // Gas or fire alert
    if (gasValue > 400 || temperature > 50)
    {
      digitalWrite(redLED, HIGH);
      digitalWrite(greenLED, LOW);
      digitalWrite(buzzer, HIGH);

      lcd.setCursor(0, 0);
      lcd.print("DANGER ALERT!!   ");

      lcd.setCursor(0, 1);
      lcd.print("Gas/Fire Detected!");
    }

    // Intruder alert
    else if (motion == HIGH || (distance > 0 && distance < 20))
    {
      digitalWrite(redLED, HIGH);
      digitalWrite(greenLED, LOW);
      digitalWrite(buzzer, HIGH);

      lcd.setCursor(0, 0);
      lcd.print("INTRUDER ALERT  ");

      lcd.setCursor(0, 1);
      lcd.print("Someone Inside  ");
    }

    // Normal condition
    else
    {
      digitalWrite(redLED, LOW);
      digitalWrite(greenLED, HIGH);
      digitalWrite(buzzer, LOW);

      lcd.setCursor(0, 0);
      lcd.print("SYSTEM: ARMED   ");

      lcd.setCursor(0, 1);
      lcd.print("HOME IS SAFE     ");
    }
  }

  delay(200);
}

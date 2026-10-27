#include <Arduino.h>
#include <Wire.h>
#include <SSD1306AsciiWire.h>
#include <SSD1306Ascii.h>
#include <Button.h>
#include "Motor.h"
#include "Auxiliary.cpp"


#define MOTOR_PWM 11 // Pins for motor control
#define MOTOR_IN1 13
#define MOTOR_IN2 12
#define MOTOR_STBY 10

#define BTN1_PIN 2 // Pins for buttons and pots
#define BTN2_PIN 4
#define POT_PIN A0

//#define DISTANCE_MODULE HC_SR04
#define D_TRIG 5 // Pins for HC-SR04 sonic distance sensor
#define D_ECHO 6

#define DISPLAY_SCL A5
#define DISPLAY_SDA A4

int state_case1 = 0;
int state_case2 = 0;

Button btn1(BTN1_PIN, 200); // Buttons from button library by Michael D K Adams.
Button btn2(BTN2_PIN, 200);
Motor motor(MOTOR_PWM, MOTOR_IN1, MOTOR_IN2, MOTOR_STBY);
SSD1306AsciiWire display;

FastIntegerEMA distanceFilter; // Exponential moving average object. Used for RAM efficiency.
FastIntegerEMA tempFilter;

void SensorA();
void SensorB();
void MotorCase();
float SensorARead();

void setup() {
  motor.begin();
  btn1.begin();
  btn2.begin();
  Wire.begin();
  display.begin(&Adafruit128x64, 0x3c);
  pinMode(D_TRIG, OUTPUT);
  pinMode(D_ECHO, INPUT);
}

void loop() {

  if (btn1.released())
  {
    state_case1 = !state_case1;

  }

  switch (state_case2)
  {
    case 0:
      SensorA();
      break;
    case 1:
      SensorB();
      break;
    case 2:
      MotorCase();
      break;
  }
}

void SensorA() // HC-SR04 distance sensor
{
  if (btn2.released())
  {
    state_case2 = 1;
  }

  switch (state_case1)
  {
    case 0:
      Serial.println("Distance: " + String(SensorARead()));
      break;
    case 1:
      int raw = SensorARead();
      Serial.print(distanceFilter.next(raw));
      break;
  }

}

void SensorB() // Temp sensor
{
  if (btn2.released())
  {
    state_case2 = 2;
  }
 

  switch (state_case1)
  {
    case 0:
      break;
    case 1:
      break;
  }
  
}

void MotorCase()
{
  if (btn2.released())
  {
    motor.write(0);
    state_case2 = 0;
  }

  int motor_speed = analogRead(POT_PIN)/4;
  motor.write(motor_speed);

  switch (state_case1)
  {
    case 0:
      motor.forward();
      break;
    case 1:
      motor.backward();
      break;
  }
}

float SensorARead() // Reads the connected HC-SR04 module, and calculates distance
{
  float distance, duration;

  digitalWrite(D_TRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(D_TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(D_TRIG, LOW);

  duration = pulseIn(D_ECHO, HIGH);
  distance = (duration*0.0343)/2;

  return distance;
}
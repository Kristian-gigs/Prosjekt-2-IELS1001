#include <Arduino.h>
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



FastIntegerEMA distanceFilter; // Exponential moving average object. Used for RAM efficiency.
FastIntegerEMA tempFilter;

void SensorA();
void SensorB();
void MotorCase();
float SensorARead();

void setup() {
  
}

void loop() {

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
 

}

void SensorB() // Temp sensor
{
  
}

void MotorCase()
{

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
#include <Arduino.h>
#include <Zumo32U4.h>
#include "Motor.h"
#include "Sensors.h"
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
      drive();
      break;
    case 1:
      stop();
      break;
    case 2:
      charge();
      break;
    case 3:
      calibrateLineSensor();
      break;
  }
}

void drive() // HC-SR04 distance sensor
{
 

}

void stop() // Temp sensor
{
  
}

void charge()
{

}

void calibrateLineSensor()
{

}

#include <Arduino.h>
#include "Motor.h"

// Motor functions ////////////////////////////////////////////////////////////////////////////////
Motor::Motor(int pwmPin, int in1, int in2, int standbyPin)
    : 
    _pwm_pin(pwmPin), _in_1(in1), _in_2(in2), _standby_pin(standbyPin), forward_direction(true)
{
}

void Motor::begin()
{
  pinMode(_pwm_pin, OUTPUT);
  pinMode(_in_1, OUTPUT);
  pinMode(_in_2, OUTPUT);
  pinMode(_standby_pin, OUTPUT);

  digitalWrite(_standby_pin, HIGH);
  digitalWrite(_in_1, HIGH);
  digitalWrite(_in_2, LOW);
  analogWrite(_pwm_pin, 0);
}

void Motor::write(int pwmValue)
{
  pwmValue = constrain(pwmValue, 0, 255);
  analogWrite(_pwm_pin, pwmValue);
}

void Motor::switchDirection()
{
  forward_direction = !forward_direction;
  digitalWrite(_in_1, forward_direction ? HIGH : LOW);
  digitalWrite(_in_2, forward_direction ? LOW : HIGH);
}

void Motor::forward()
{
    forward_direction = true;
    digitalWrite(_in_1, forward_direction);
    digitalWrite(_in_2, !forward_direction);
}

void Motor::backward()
{
    forward_direction = false;
    digitalWrite(_in_1, forward_direction);
    digitalWrite(_in_2, !forward_direction);
}
////////////////////////////////////////////////////////////////////////////////////////////////


// Belt drive functions ////////////////////////////////////////////////////////////////////////

BeltDrive::BeltDrive(int ApwmPin, int Ain1, int Ain2, int BpwmPin, int Bin1, int Bin2, int CpwmPin, int Cin1, int Cin2, int DpwmPin, int Din1, int Din2, int standbyPin)
: 
  _l_motor1(ApwmPin, Ain1,  Ain2, standbyPin), 
  _l_motor2( BpwmPin,  Bin1,  Bin2, standbyPin), 
  _r_motor1( CpwmPin,  Cin1,  Cin2, standbyPin), 
  _r_motor2( DpwmPin,  Din1,  Din2, standbyPin)
{
}

void BeltDrive::begin()
{
}

void BeltDrive::drive()
{
}

void BeltDrive::stop()
{
}

void BeltDrive::turn()
{
}

void BeltDrive::speed()
{
}
///////////////////////////////////////////////////////////////////////////////////////////////////
#pragma once

class Motor
{
  private:
    int _pwm_pin;
    int _in_1;
    int _in_2;
    int _standby_pin;
    bool forward_direction;

  public:
    Motor(int pwmPin, int in1, int in2, int standbyPin);
    void begin();
    void write(int pwmValue);
    void switchDirection();
    void forward();
    void backward();
};

class BeltDrive
{
  private:
    Motor _l_motor1;
    Motor _l_motor2;
    Motor _r_motor1;
    Motor _r_motor2;
  
  public:
    BeltDrive(int ApwmPin, int Ain1, int Ain2, int BpwmPin, int Bin1, int Bin2, int CpwmPin, int Cin1, int Cin2, int DpwmPin, int Din1, int Din2, int standbyPin);
    void begin();
    void drive();
    void stop();
    void turn();
    void speed();


};
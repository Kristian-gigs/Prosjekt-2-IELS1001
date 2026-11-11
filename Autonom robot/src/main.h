#pragma once
#include <Arduino.h>
#include <Zumo32U4.h>
#include <PololuOLED.h>
#include "Sensors.h"
#include "Auxiliary.cpp"

enum class runningState { DRIVING, STOPPED, CHARGING};

FastIntegerEMA distanceFilter; // Exponential moving average object. Used for RAM efficiency.
Zumo32U4ButtonA btnA;
Sensors sensors;
Zumo32U4Motors motors;
int max_speed = 400;
int global_speed = 0;
PololuSH1106 display(1, 30, 0, 17, 13);

void drive();
void setSpeed();
void stop();
void charge();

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
PololuSH1106 display;

void drive();
void stop();
void charge();

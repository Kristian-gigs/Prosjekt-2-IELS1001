#pragma once
#include <Arduino.h>
#include <Zumo32U4.h>
#include "Motor.h"
#include "Sensors.h"
#include "Auxiliary.cpp"

enum class runningState { DRIVING, STOPPED, CHARGING, CALIBRATING };

FastIntegerEMA distanceFilter; // Exponential moving average object. Used for RAM efficiency.
Zumo32U4ButtonA btnA;
Sensors sensors;
Zumo32U4Motors motors;

void drive();
void stop();
void charge();
void calibrateLineSensor();

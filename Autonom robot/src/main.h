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
short max_speed = 400;
short global_speed = 0;
PololuSH1106 display(1, 30, 0, 17, 13);

short lineError;
short lastLineError;
uint32_t lastBatteryCheck;
uint32_t lastBatteryChargeTime;
uint32_t lastLineErrorMillis = 0;
uint32_t lastStopIterationMillis;
int32_t accumLineError = 0;
short accumLineErrorCount = 0;

bool manualStop = false;
uint32_t stopStartTime = 0;

void drive();
void setSpeed();
void stop();
void charge();

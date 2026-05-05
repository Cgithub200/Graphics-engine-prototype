#pragma once
#include <windows.h>
#include <iostream>
#include <algorithm>
#include <cmath>
#include <vector>


RECT GetWindowdata(HWND hwnd);

void DebugOutput(const char* format, ...);

float myMax(float a, float b);

float myMin(float a, float b);

float distanceToWholeNumber(float value);

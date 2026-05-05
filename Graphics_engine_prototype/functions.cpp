#include <windows.h>
#include <iostream>
#include <algorithm>
#include <cmath>
#include <vector>
#include <stack>
#include "functions.h"

RECT GetWindowdata(HWND hwnd) {
	RECT rect;  // This structure contains window info
	if (GetWindowRect(hwnd, &rect)) {
		return rect;
	}
	else {
		std::cerr << "failed to get window info" << std::endl;
		return { -1,-1,-1,-1 }; //error
	}

}
void DebugOutput(const char* format, ...) {
	char buffer[1000];
	va_list args;
	va_start(args, format);
	vsprintf_s(buffer, format, args);
	va_end(args);
	OutputDebugStringA(buffer); // Use OutputDebugStringA for narrow strings
}
float myMax(float a, float b) { // Used to resolve conflict with windows api and std
	return (a > b) ? a : b;
}

float myMin(float a, float b) { // Used to resolve conflict with windows api and std
	return (a > b) ? b : a;
}


float distanceToWholeNumber(float value) {
	// Calculate how far 'value' is from the nearest whole number
	return fabs(value - round(value));
}




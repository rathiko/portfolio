#pragma once
#include <algorithm>
#include <cmath>

// o“T:Tanner Helland ‚É‚æ‚é•‘Ì•úËF‚Ì‹ß—®

inline void blackbodycolor(double T, double& red, double& green, double& blue){
	double tmpCalc;
	T = std::clamp(T, 1000.0, 40000.0);
	double tmp_kelvin = T / 100.0;

	// red
	if (tmp_kelvin <= 66) {
		red = 255;
	}
	else {
		tmpCalc = tmp_kelvin - 60;
		tmpCalc = 329.698727446 * std::pow(tmpCalc, -0.1332047592);
		red = tmpCalc;
		if (red < 0) red = 0;
		if (red > 255) red = 255;
	}

	// green
	if (tmp_kelvin <= 66) {
		tmpCalc = tmp_kelvin;
		tmpCalc = 99.4708025861 * std::log(tmpCalc) - 161.1195681661;
		green = tmpCalc;
		if (green < 0) green = 0;
		if (green > 255) green = 255;
	}
	else {
		tmpCalc = tmp_kelvin - 60;
		tmpCalc = 288.1221695283 * std::pow(tmpCalc, -0.0755148492);
		green = tmpCalc;
		if (green < 0) green = 0;
		if (green > 255) green = 255;
	}

	// blue
	if (tmp_kelvin >= 66) {
		blue = 255;
	}
	else if (tmp_kelvin <= 19) {
		blue = 0;
	}
	else {
		tmpCalc = tmp_kelvin - 10;
		tmpCalc = 138.5177312231 * std::log(tmpCalc) - 305.0447927307;

		blue = tmpCalc;
		if (blue < 0) blue = 0;
		if (blue > 255) blue = 255;
	}
	red /= 255;
	green /= 255;
	blue /= 255;
}

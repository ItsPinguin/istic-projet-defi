#include "EasingFunctions.h"

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <raymath.h>

#define PI 3.14159265358979323846


// ----------------
// EASING FUNCTIONS
// 
// Math from https://easings.net/
// ----------------



float easeOutElastic(float x) {
	const c4 = (2.0 * PI) / 3.0;

	return (x == 0.0)
		? 0.0
		: ((x == 1.0)
			? 1.0
			: pow(2.0, -10.0 * x) * sinf((x * 10.0 - 0.75) * c4) + 1);
}

float easeInCubic(float x) {
	return x * x * x;
}
#include "blink.h"

/*
 * Pure logic, no hardware. Splitting this out means the blink timing can
 * be reasoned about (and one day unit-tested) without a board, and it
 * gives cppcheck/clang-tidy some real code to analyze.
 */
int blink_interval_ms(int speed)
{
	const int base = 1000;

	if (speed <= 0) {
		return base; /* guard against divide-by-zero / nonsense input */
	}

	return base / speed;
}

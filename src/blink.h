#ifndef BLINK_H
#define BLINK_H

/**
 * @brief Compute the blink interval in milliseconds for a given speed.
 *
 * @param speed Higher = faster blink. Values <= 0 fall back to 1 Hz.
 * @return Interval in milliseconds.
 */
int blink_interval_ms(int speed);

#endif /* BLINK_H */

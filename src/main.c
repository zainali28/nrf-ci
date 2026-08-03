/*
 * Generic nRF Connect SDK application for CI learning.
 * It blinks an LED - the "hello world" of firmware - but is structured
 * like a real app so the CI stages (lint, static analysis, build) all
 * have something meaningful to work on.
 */

#include <zephyr/drivers/gpio.h>
#include <zephyr/kernel.h>
#include <zephyr/logging/log.h>

#include "blink.h"

LOG_MODULE_REGISTER(main, LOG_LEVEL_INF);

/* The devicetree node identifier for the "led0" alias. */
#define LED0_NODE DT_ALIAS(led0)
static const struct gpio_dt_spec led = GPIO_DT_SPEC_GET(LED0_NODE, gpios);

int main(void)
{
	int ret;

	if (!gpio_is_ready_dt(&led)) {
		LOG_ERR("LED device not ready");
		return -1;
	}

	ret = gpio_pin_configure_dt(&led, GPIO_OUTPUT_ACTIVE);
	if (ret < 0) {
		LOG_ERR("Failed to configure LED (%d)", ret);
		return ret;
	}

	LOG_INF("Blinky started, interval = %d ms", blink_interval_ms(2));

	while (1) {
		ret = gpio_pin_toggle_dt(&led);
		if (ret < 0) {
			LOG_ERR("Failed to toggle LED (%d)", ret);
			return ret;
		}
		k_msleep(blink_interval_ms(2));
	}

	return 0;
}

#include <stdio.h>
#include "pico/stdlib.h"

const uint PIN_SER = 2;
const uint PIN_SRCLK = 3;
const uint PIN_RCLK = 4;

void shiftOut(uint dataPin, uint clockPin, uint8_t val) {
	for (int i = 7; i >= 0; i--) {
		gpio_put(dataPin, !!(val & (1 << i)));
		sleep_us(10);
		gpio_put(clockPin, 1);
		sleep_us(10);
		gpio_put(clockPin, 0);
	}
}

int main() {
	stdio_init_all();

	uint pins[] = {PIN_SER, PIN_SRCLK, PIN_RCLK};
	for(int i = 0; i < 3; i++) {
		gpio_init(pins[i]);
		gpio_set_dir(pins[i], GPIO_OUT);
		gpio_put(pins[i], 0); 
	}

	sleep_ms(1000);

	gpio_put(PIN_RCLK, 0);

	shiftOut(PIN_SER, PIN_SRCLK, 0xFF);
	shiftOut(PIN_SER, PIN_SRCLK, 0xFF);

	gpio_put(PIN_RCLK, 1);

	while (true) {
		sleep_ms(1000);
	}

	return 0;
}

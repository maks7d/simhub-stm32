#ifndef __SHFASTIO_H__
#define __SHFASTIO_H__
#include <Arduino.h>

class FastDigitalPin {
private:
#if defined(ARDUINO_ARCH_AVR)
	uint8_t bit = 0;
	uint8_t port = 0;
#endif
	int _pin = 0;
	bool pinIsValid = false;
public:

	bool isValid() {
		return pinIsValid;
	}
	void begin(int pin) {
		if (pin < 0) {
			pinIsValid = false;
		}
		else {
			pinIsValid = true;
			_pin = pin;
#if defined(ARDUINO_ARCH_AVR)
			bit = digitalPinToBitMask(pin);
			port = digitalPinToPort(pin);
#endif
		}
	}

	int digitalRead()
	{
#if defined(ARDUINO_ARCH_AVR)
		if (*portInputRegister(port) & bit) return HIGH;
		return LOW;
#else
		return ::digitalRead(_pin);
#endif
	}
};

#endif
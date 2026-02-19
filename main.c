#include <avr/io.h>
#include <avr/interrupt.h>
#include "millis.h"

#define BIT_SET(a, b) (a |= (1U << b))
#define BIT_CLEAR(a, b) (a &= ~(1U << b))
#define BIT_FLIP(a, b) (a ^= (1U << b))
#define BIT_CHECK(a, b) (a & (1U << b))


// B (digital pin 8 to 13)
// C (analog input pins)
// D (digital pins 0 to 7)
#define LED_PIN 4

int main(void) {
    BIT_SET(DDRB, LED_PIN);

    millis_init();
    sei();
    
    millis_t millis_since_last_change = 0;
    millis_t current_millis = 0;

    BIT_CLEAR(PORTB, LED_PIN);

    while (1) {
        current_millis = millis_get();

        if (current_millis - millis_since_last_change >= 1000) {
            BIT_FLIP(PORTB, LED_PIN);

            millis_since_last_change = current_millis;
        }
    }
	return 0;
}
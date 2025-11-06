#define F_CPU 16000000UL
#include <avr/io.h>
#include <util/delay.h>

#define ENB PB2       // OC1B (PWM pin - Pin 10 on ATmega328P)
#define IN3 PB0       // Pin 8
#define IN4 PB1       // Pin 9

#define LEFT_BTN PD2  // Left button
#define RIGHT_BTN PD3 // Right button
#define STOP_BTN PD4  // Stop button

void PWM_Init(void) {
    DDRB |= (1 << ENB); // PWM output
    // Fast PWM 8-bit, non-inverting on OC1B
    TCCR1A = (1 << COM1B1) | (1 << WGM10);
    TCCR1B = (1 << WGM12) | (1 << CS11); // Prescaler 8
}

void ADC_Init(void) {
    ADMUX = (1 << REFS0); // AVcc reference, ADC0
    ADCSRA = (1 << ADEN) | (1 << ADPS2) | (1 << ADPS1); // Enable ADC, prescaler 64
}

uint16_t ADC_Read(void) {
    ADMUX = (ADMUX & 0xF0); // Select ADC0
    ADCSRA |= (1 << ADSC);
    while (ADCSRA & (1 << ADSC));
    return ADC;
}

void rotateLeft(uint8_t speed) {
    PORTB |= (1 << IN3);
    PORTB &= ~(1 << IN4);
    OCR1B = speed;
}

void rotateRight(uint8_t speed) {
    PORTB &= ~(1 << IN3);
    PORTB |= (1 << IN4);
    OCR1B = speed;
}

void stopMotor(void) {
    PORTB &= ~((1 << IN3) | (1 << IN4));
    OCR1B = 0;
}

int main(void) {
    DDRB |= (1 << IN3) | (1 << IN4); // Motor direction pins output
    DDRD &= ~((1 << LEFT_BTN) | (1 << RIGHT_BTN) | (1 << STOP_BTN)); // Buttons input
    PORTD |= (1 << LEFT_BTN) | (1 << RIGHT_BTN) | (1 << STOP_BTN);   // Enable pull-ups

    PWM_Init();
    ADC_Init();

    while (1) {
        uint16_t potValue = ADC_Read();
        uint8_t speed = (potValue * 255UL) / 1023; // Map 0–1023 → 0–255

        // Check button states
        if (!(PIND & (1 << LEFT_BTN))) {
            rotateLeft(speed);
        }
        else if (!(PIND & (1 << RIGHT_BTN))) {
            rotateRight(speed);
        }
        else if (!(PIND & (1 << STOP_BTN))) {
            stopMotor();
        }
        _delay_ms(50);
    }
}

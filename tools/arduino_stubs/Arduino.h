#ifndef ARDUINO_STUB_ARDUINO_H
#define ARDUINO_STUB_ARDUINO_H

#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <stdio.h>

typedef uint8_t byte;
typedef bool boolean;

/* Minimal Arduino core stubs for editor diagnostics */
void delay(unsigned long ms);
unsigned long millis();

#define HIGH 0x1
#define LOW  0x0
#define INPUT 0x0
#define OUTPUT 0x1

void pinMode(int pin, int mode);
void digitalWrite(int pin, int value);

void tone(int pin, unsigned int frequency, unsigned long duration);

/* Minimal Serial stub */
struct HardwareSerial {
    void begin(unsigned long) {}
    void print(const char*) {}
    void print(char) {}
    void print(int) {}
    void print(unsigned int) {}
    void print(long) {}
    void print(unsigned long) {}
    void println() {}
    void println(const char*) {}
    void println(char) {}
    void println(int) {}
    void println(unsigned int) {}
    void println(long) {}
    void println(unsigned long) {}
    void println(bool) {}
};

extern HardwareSerial Serial;

#endif /* ARDUINO_STUB_ARDUINO_H */

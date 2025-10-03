/*
    attach(pin )  - Attaches a servo motor to an I/O pin.

    write()     - Sets the servo angle in degrees.  (invalid angle that is valid as pulse in microseconds is treated as microseconds)
    writeMicroseconds() - Sets the servo pulse width in microseconds 
    read()      - Gets the last written servo pulse width as an angle between 0 and 180. 
    readMicroseconds()   - Gets the last written servo pulse width in microseconds. (was read_us() in first release)
    attached()  - Returns true if there is a servo attached. 
    detach()    - Stops an attached servos from pulsing its I/O pin. 
 */

#ifndef SERVO_H
#define SERVO_H

#include <inttypes.h>
#include <stdbool.h>



#include "ServoTimers.h"

#define Servo_VERSION           2     // software version of this library

#define MIN_PULSE_WIDTH       544     // the shortest pulse sent to a servo  
#define MAX_PULSE_WIDTH      2400     // the longest pulse sent to a servo 
#define DEFAULT_PULSE_WIDTH  1500     // default pulse width when servo is attached
#define REFRESH_INTERVAL    19920     // minimum time to refresh servos in microseconds 

#define SERVOS_PER_TIMER       12     // the maximum number of servos controlled by one timer 
#define MAX_SERVOS   (_Nbr_16timers  * SERVOS_PER_TIMER)

#define INVALID_SERVO         255     // flag indicating an invalid servo index

typedef struct {
    uint8_t nbr        : 6;            // a pin number from 0 to 63
    uint8_t isActive   : 1;            // true if this channel is enabled, pin not pulsed if false 
} ServoPin_t;

typedef unsigned char boolean;

typedef struct {
    ServoPin_t Pin;
    volatile unsigned int ticks;
} servo_t;

typedef struct {
    servo_t servos[MAX_SERVOS];  // Array of servos
    uint8_t servoIndex;           // Index into the channel data for this servo
    int8_t min;                   // Minimum pulse width offset
    int8_t max;                   // Maximum pulse width offset
} Servo;

// Function prototypes
void Servo_init(Servo *servo);
uint8_t Servo_attach(Servo *servo, int pin); // Attach the given pin to the next free channel
uint8_t Servo_attach_with_limits(Servo *servo, int pin, int min, int max); // Attach with min and max values
void Servo_detach(Servo *servo); // Detach the servo
void Servo_write(Servo *servo, int value); // Write angle or pulse width
void Servo_writeMicroseconds(Servo *servo, int value); // Write pulse width in microseconds 
int Servo_read(Servo *servo); // Read current pulse width as an angle
int Servo_readMicroseconds(Servo *servo); // Read current pulse width in microseconds
bool Servo_attached(Servo *servo); // Check if the servo is attached

#endif // SERVO_H


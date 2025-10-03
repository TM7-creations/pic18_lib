#include "Servo.h"
#include<xc.h>
#include <stdio.h>
#define usToTicks(_us)    ((long)2 * (_us))    // converts microseconds to tick (assumes prescale of 8)  // 12 Aug 2009
#define ticksToUs(_ticks) ( (unsigned)_ticks/ 2 ) // converts from ticks back to microseconds


#define TRIM_DURATION       2                            // compensation ticks to trim adjust for digitalWrite delays // 12 August 2009


static servo_t servos[MAX_SERVOS];                          // static array of servo structures
static volatile int8_t Channel[_Nbr_16timers ];             // counter for the servo being pulsed for each timer (or -1 if refresh interval)

uint8_t ServoCount = 0;                                     // the total number of attached servos


// convenience macros
#define SERVO_INDEX_TO_TIMER(_servo_nbr) ((timer16_Sequence_t)(_servo_nbr / SERVOS_PER_TIMER)) // returns the timer controlling this servo
#define SERVO_INDEX_TO_CHANNEL(_servo_nbr) (_servo_nbr % SERVOS_PER_TIMER)       // returns the index of the servo on this timer
#define SERVO_INDEX(_timer,_channel)  ((_timer*SERVOS_PER_TIMER) + _channel)     // macro to access servo index by timer and channel
#define SERVO(_timer,_channel)  (servos[SERVO_INDEX(_timer,_channel)])            // macro to access servo class by timer and channel

#define SERVO_MIN(servo) (MIN_PULSE_WIDTH - (servo)->min * 4)  // minimum value in us for this servo
#define SERVO_MAX(servo) (MAX_PULSE_WIDTH - (servo)->max * 4)  // maximum value in us for this servo



static inline void set_high()
{
    if( SERVO_INDEX(_timer1,Channel[_timer1]) < ServoCount && Channel[_timer1] < SERVOS_PER_TIMER) {
    if(SERVO(_timer1,Channel[_timer1]).Pin.isActive == true)     // check if activated
      LATA |= (1 << SERVO(_timer1,Channel[_timer1]).Pin.nbr); // its an active channel so pulse it high
  }
}

static inline void set_low()
{
    if( SERVO_INDEX(_timer1,Channel[_timer1]) < ServoCount && SERVO(_timer1,Channel[_timer1]).Pin.isActive == true )
      LATA &= ~(1 << SERVO(_timer1,Channel[_timer1]).Pin.nbr);
}

static inline void timer1_reload()
{
    TMR1H = 0b01100011;
    TMR1L = 0b11000000;
}

static inline void ccp1_reload()
{
    CCPR1 = 25536 + SERVO(_timer1,Channel[_timer1]).ticks;
}
         

void __interrupt() Timer_ISR() {
    // Check if the Timer2 interrupt flag is set
    if (PIR4bits.TMR1IF) {
        PIR4bits.TMR1IF = 0; 
        timer1_reload();
        ccp1_reload();
        set_high();
    }
    if (PIR6bits.CCP1IF) {
        PIR6bits.CCP1IF = 0; 
        set_low();
    }
}


void initISR(void) {
    // Configure Timer1
    TRISCbits.TRISC2 = 0;
    
    //Timer1 configuration
    T1CONbits.CKPS = 3;         //select prescaler 1:8
    T1CONbits.RD16 = 1;         //16bits Read/write enable
    T1CONbits.ON = 1;           //Start timer1
    TMR1CLK = 1;                //select FOSC/4
    PIE4bits.TMR1IE = 1;        //overflow interrupt enable
    //CCP configuration
    CCP1CONbits.EN = 1;         //CCP1 enable
    CCP1CONbits.MODE = 0b1010;  //Compare mode (pulse on output when interrupt)
    PIE6bits.CCP1IE = 1;        //CCP1 interrupt enable
    //Interrupt configuration
    INTCONbits.GIE = 1;         //general interrupt enable
    INTCONbits.PEIE = 1;        //peripherals interrupt enable
    
    //initializations TMR1 = 25536 = (2^16 - 20*2000)
    TMR1H = 0b01100011;
    TMR1L = 0b11000000;
            
}
static void finISR(timer16_Sequence_t timer)
{
    //disable use of the given timer
#if defined WIRING   // Wiring
  if(timer == _timer1) {
    TIMSK &=  ~_BV(OCIE1A) ; 
    timerDetach(TIMER1OUTCOMPAREA_INT);
  }
  else if(timer == _timer3) {
    ETIMSK &= ~_BV(OCIE3A);    
    timerDetach(TIMER3OUTCOMPAREA_INT);
  }
#else
  (void) timer;  
#endif
}

static boolean isTimerActive(timer16_Sequence_t timer)
{
  // returns true if any servo is active on this timer
  for(uint8_t channel=0; channel < SERVOS_PER_TIMER; channel++) {
    if(SERVO(timer,channel).Pin.isActive == true)
      return true;
  }
  return false;
}


/****************** end of static functions ******************************/
long map(long x, long in_min, long in_max, long out_min, long out_max) {
    return (x - in_min) * (out_max - out_min) / (in_max - in_min) + out_min;
}

void Servo_init(Servo *servo) {
    if (ServoCount < MAX_SERVOS) {
        servo->servoIndex = ServoCount++; // Assign a servo index to this instance
        servos[servo->servoIndex].ticks = usToTicks(DEFAULT_PULSE_WIDTH); // Store default values
    } else {
        servo->servoIndex = INVALID_SERVO; // Too many servos
    }
}

uint8_t Servo_attach(Servo *servo, int pin) {
    return Servo_attach_with_limits(servo, pin, MIN_PULSE_WIDTH, MAX_PULSE_WIDTH);
}

uint8_t Servo_attach_with_limits(Servo *servo, int pin, int min, int max) {
    if (servo->servoIndex < MAX_SERVOS) {
        TRISA &= ~(1 << pin); // Set servo pin to output
        servos[servo->servoIndex].Pin.nbr = pin;
        // Min/max check can be added here
        servo->min = (MIN_PULSE_WIDTH - min) / 4; // Resolution of min/max is 4 us
        servo->max = (MAX_PULSE_WIDTH - max) / 4;

        // Initialize the timer if it has not already been initialized
        timer16_Sequence_t timer = SERVO_INDEX_TO_TIMER(servo->servoIndex);
        if (!isTimerActive(timer))
            initISR();
        servos[servo->servoIndex].Pin.isActive = true; // Set active after timer check
    }
    return servo->servoIndex;
}

void Servo_detach(Servo *servo) {
    servos[servo->servoIndex].Pin.isActive = false;
    timer16_Sequence_t timer = SERVO_INDEX_TO_TIMER(servo->servoIndex);
    if (!isTimerActive(timer)) {
        finISR(timer);
    }
}

void Servo_write(Servo *servo, int value) {
    if (value < MIN_PULSE_WIDTH) { // Treat values less than 544 as angles in degrees
        if (value < 0) value = 0;
        if (value > 180) value = 180;
        value = map(value, 0, 180, SERVO_MIN(servo), SERVO_MAX(servo));
    }
    Servo_writeMicroseconds(servo, value);
}

void Servo_writeMicroseconds(Servo *servo, int value) {
    // Calculate and store the values for the given channel
    uint8_t channel = servo->servoIndex;
    if (channel < MAX_SERVOS) { // Ensure channel is valid
        if (value < SERVO_MIN(servo)) // Ensure pulse width is valid
            value = SERVO_MIN(servo);
        else if (value > SERVO_MAX(servo))
            value = SERVO_MAX(servo);
        //printf("value = %d\n", value);
        value = value - TRIM_DURATION;
        value = usToTicks(value); // Convert to ticks after compensating for interrupt overhead


        servos[channel].ticks = value;
    }
}

int Servo_read(Servo *servo) { // Return the value as degrees
    return map(Servo_readMicroseconds(servo) + 1, SERVO_MIN(servo), SERVO_MAX(servo), 0, 180);
}

int Servo_readMicroseconds(Servo *servo) {
    unsigned int pulsewidth;
    if (servo->servoIndex != INVALID_SERVO)
        pulsewidth = ticksToUs(servos[servo->servoIndex].ticks) + TRIM_DURATION; // 12 Aug 2009
    else
        pulsewidth = 0;

    return pulsewidth;
}

bool Servo_attached(Servo *servo) {
    return servos[servo->servoIndex].Pin.isActive;
}
#include <avr/io.h>
#include <stdlib.h>
#include <avr/interrupt.h>
#include <util/delay.h>
#include <stdio.h>
#include <button.h>
#include <usart.h>
#include <led.h>
#include <display.h>
#include <potentio.h>
#include <ir.h>
#include <buzzer.h>

#define debounceDelay 1000
int MAX = 0;
int teller = 0;
int start = 0;
int counter = 0;
volatile uint8_t sensor1 = 0;
volatile uint8_t sensor2 = 0;
int seconden = 0;
int change = 0;

typedef struct {
  int max;
  int teller;
  int sec;
} TOESTAND;


void startTimer() {
  TCCR2B |= _BV(CS22) | _BV(CS21);
}

void stopTimer() {
  TCCR2B = 0;
}

void updateToestand(TOESTAND* toestand) {
  toestand -> max = MAX;
  toestand -> teller = teller;
  toestand -> sec = seconden;
}

void updateLeds(int ledsUpdated){
  if ((float)teller / MAX <= 0.25)
  {
    lightUpLeds(0b00001000);
    lightDownLeds(0b00000111);
  }else if ((float)teller / MAX <= 0.50)
  {
    lightUpLeds(0b00001100);
    lightDownLeds(0b00000011);
  }else if ((float)teller / MAX <= 0.75)
  {
    lightUpLeds(0b00001110);
    lightDownLeds(0b00000001);
  }else{
    lightUpLeds(0b00001111);
    lightDownLeds(0b00000000);
  }
  ledsUpdated = 1;
}

TOESTAND* huidigeToestanden;

ISR(TIMER2_COMPA_vect) {
  if (change == 1)
  {
    
    huidigeToestanden = calloc(3, sizeof(huidigeToestanden));
    updateToestand(huidigeToestanden);
    change = 0;
  }
  counter++;

  if (counter == 250) {
    seconden++;
    counter = 0;
  }
}

ISR(TIMER0_OVF_vect) {
  if (start == 0)
  {
    writeNumber(MAX);
  }else{
    if (teller >= MAX)
    {
      teller = MAX;
      writeString("FULL");
    }else{
      writeNumber(teller);
    }
    
  }
  
}

ISR(PCINT1_vect) {
  if (buttonPushed(0) && start == 0) {
   _delay_us(debounceDelay);
    if (buttonPushed(0)) {
      MAX++;
      printf("Max: %d\n", MAX);
    }
  }
  if (buttonPushed(1) && start == 0) {
   _delay_us(debounceDelay);
    if (buttonPushed(1)) {
      start = 1;
      startTimer();
      printf("Started with max: %d\n", MAX);
    }
  }
}


ISR(PCINT2_vect) {
  if (!(PIND & (1 << PD5)) && start == 1) {
    teller++;
    change = 1;
  }
  if (!(PIND & (1 << PD6)) && teller > 0) {
    teller--;
    change = 1;
  }
}

void initTimer() {
  TCCR2A |= _BV(WGM21);
  TIMSK2 |= _BV(OCIE2A);
  OCR2A = 249;
  sei();
}

void initTimer0() {
  TCCR0A |= _BV(WGM00) | _BV(WGM01);
  TCCR0B |= _BV(CS01);
  TIMSK0 |= _BV(TOIE0);
  sei();
}

int main() {
  initUSART();
  initDisplay();
  enableAllButtons();
  enableAllButtonToInterrupt();
  enableSensor();
  enableSensorInterrupts();
  initTimer0();
  enableAllLeds();
  lightDownAllLeds();
  enablePotentio();
  enableBuzzer();
  initTimer();

  while (start == 0)
  {
    _delay_us(100);
  }
  
  change = 1;

  while (1) {
    printf("\nMax: %d\n", huidigeToestanden->max);
    printf("Teller: %d\n", huidigeToestanden->teller);
    printf("Seconden: %d\n", huidigeToestanden->sec);
    printf("Potentio: %d\n", readPotentio());
    updateLeds(1);
    if (teller >= MAX)
    {
      printf("De teller heeft de maximale capaciteit bereikt!");
      playTone(readPotentio(), 200);
    }

  }
  free(huidigeToestanden);
  return 0;
}
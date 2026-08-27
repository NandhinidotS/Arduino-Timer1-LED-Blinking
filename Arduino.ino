int ledPin = 8;

void setup()
{
  pinMode(ledPin, OUTPUT);

  // Stop Timer1
  TCCR1A = 0;
  TCCR1B = 0;

  // Reset Timer1 counter
  TCNT1 = 0;

  // Compare value for 1 second
  OCR1A = 15624;

  // CTC Mode
  TCCR1B |= (1 << WGM12);

  // Prescaler = 1024
  TCCR1B |= (1 << CS12) | (1 << CS10);

  // Enable Timer1 Compare Match A interrupt
  TIMSK1 |= (1 << OCIE1A);

  // Enable global interrupts
  sei();
}

void loop()
{
}

ISR(TIMER1_COMPA_vect)
{
  digitalWrite(ledPin, !digitalRead(ledPin));
}

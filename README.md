\# Winkelbeveiliging (Ingangsteller) met Arduino



Dit Arduino-project telt het aantal personen dat een ruimte binnenkomt en verlaat, en geeft visuele en hoorbare feedback wanneer de maximale capaciteit wordt bereikt.



\## Functies



\- \*\*Maximale capaciteit instellen\*\*: Druk op `button\_0` om de waarde te verhogen en `button\_1` om te bevestigen en de teller te starten.

\- \*\*In- en uitgang tellen\*\*: Eén sensor verhoogt de teller (ingang), de andere verlaagt deze (uitgang).

\- \*\*Display\*\*: 4-cijferige 7-segment display toont de huidige teller of “OVERFLOW” als de capaciteit bereikt is.

\- \*\*LED-indicatie\*\*:

&nbsp; - 1–25% → LED1 aan

&nbsp; - 26–50% → LED1+2

&nbsp; - 51–75% → LED1+2+3

&nbsp; - 76–100% → LED1+2+3+4

\- \*\*Buzzer\*\*: Zoemt wanneer de maximale capaciteit is bereikt; toonhoogte instelbaar met potentiometer.

\- \*\*Struct `TOESTAND`\*\*: Houdt `max`, `teller` en `seconden` bij.

\- \*\*Dynamische array\*\*: Slaat elke verandering van de teller op voor logging.

\- \*\*Seriële monitor\*\*: Toont continu de actuele situatie van teller, max en tijd.



\## Hardware



\- Arduino (bijv. Uno)

\- Multifunction shield met:

&nbsp; - 4-cijferige 7-segment display

&nbsp; - 4 LEDs

&nbsp; - 3 knoppen

&nbsp; - Potentiometer

&nbsp; - Buzzer

\- Twee digitale sensors of HC-SR04 ultrasonic sensoren



\## Software overzicht



\- Interrupts voor knoppen en sensoren

\- Timers voor seconden en automatische reset

\- Gebruik van pointers en functies met pass-by-value en pass-by-reference

\- Dynamische geheugenallocatie (`malloc`/`calloc`/`free`)

\- Arrays voor bv. buzzerfrequenties

\- Eigen libraries voor shield functionaliteiten




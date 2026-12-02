// Le code minimal

#include <Arduino.h>
#include <Bounce2.h>
#include <MicroOscSlip.h>
#include <M5_Encoder.h>
M5_Encoder monEncodeur;
#include <Wire.h>

MicroOscSlip<128> monOsc(&Serial);
Bounce2::Button bouton;
Bounce2::Button bouton2;
Bounce2::Button bouton3;
Bounce2::Button bouton4;

#define BROCHE_DEL 3
#define BROCHE_DEL2 5
#define BROCHE_DEL3 7
#define BROCHE_DEL4 9

void setup()
{
    Serial.begin(115200);
    Wire.begin();
    monEncodeur.begin();

    // BOUTON  PIN2 DEL PIN3
    bouton.attach(2, INPUT_PULLUP);
    bouton.setPressedState(LOW);
    pinMode(BROCHE_DEL, OUTPUT);

    // BOUTON2 PIN4 DEL PIN5
    bouton2.attach(4, INPUT_PULLUP);
    bouton2.setPressedState(LOW);
    pinMode(BROCHE_DEL2, OUTPUT);

    // BOUTON3 PIN6 DEL PIN7
    bouton3.attach(6, INPUT_PULLUP);
    bouton3.setPressedState(LOW);
    pinMode(BROCHE_DEL3, OUTPUT);

    // BOUTON4 PIN8 DEL PIN9
    bouton4.attach(8, INPUT_PULLUP);
    bouton4.setPressedState(LOW);
    pinMode(BROCHE_DEL4, OUTPUT);
}

void loop()
{
    bouton.update();

    if (bouton.pressed())
    {
        digitalWrite(BROCHE_DEL, HIGH);

        if (digitalRead(BROCHE_DEL2) == HIGH && digitalRead(BROCHE_DEL4) == HIGH)
        {
            digitalWrite(BROCHE_DEL2, LOW);
            digitalWrite(BROCHE_DEL4, LOW);
        }
    }

    bouton2.update();
    bouton3.update();
    bouton4.update();

    monEncodeur.update();

    int changementEncodeur = monEncodeur.getEncoderChange();
    if (changementEncodeur != 0) // l’encodeur a été tourné
    {
        monOsc.sendInt("/enc/rot", changementEncodeur);
    }

    if (monEncodeur.wasPressed())
    {
        monOsc.sendInt("/enc/but", 1);
    }
    if (monEncodeur.wasReleased())
    {
        monOsc.sendInt("/enc/but", 0);
    }
}

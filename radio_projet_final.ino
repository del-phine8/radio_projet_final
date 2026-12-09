// Le code minimal

#include <Arduino.h>
#include <Bounce2.h>
#include <MicroOscSlip.h>
// #include <M5_Encoder.h>
// M5_Encoder monEncodeur;
// #include <Wire.h>
#include <FastLED.h>
#include <Chrono.h>

Chrono monChronoBoutons;
MicroOscSlip<128> monOsc(&Serial);

Bounce2::Button bouton;
Bounce2::Button bouton2;
Bounce2::Button bouton3;
Bounce2::Button bouton4;

#define BROCHE_DEL 3
#define BROCHE_DEL2 5
#define BROCHE_DEL3 7
#define BROCHE_DEL4 9

#define BROCHE_PUZZLE1 A3
#define BROCHE_DEL_RADIO A0
#define BROCHE_DEL_FADER A2

#define FADER_BROCHE_ANALOG A5
#define FADER_BROCHE_PIXELS A4
#define FADER_COMPTE_PIXELS 14
CRGB faderTableauPixels[FADER_COMPTE_PIXELS];

DEFINE_GRADIENT_PALETTE(gradient){
    0, 255, 0, 0,
    255, 255, 255, 0};
CRGBPalette16 palette = gradient;

void traiterMessageOsc(MicroOscMessage &message)
{
    if (message.checkOscAddressAndTypeTags("/radio/reussi", "i"))
    {
        int valeur = message.nextAsInt();
        digitalWrite(BROCHE_DEL_RADIO, valeur);
    }

    if (message.checkOscAddressAndTypeTags("/fader/reussi", "i"))
    {
        int valeur = message.nextAsInt();
        digitalWrite(BROCHE_DEL_FADER, valeur);
    }
}

unsigned long dernierEnvoiBoutons = 0;

void setup()
{
    Serial.begin(115200);
    // Wire.begin();
    //  monEncodeur.begin();
    FastLED.addLeds<WS2812, FADER_BROCHE_PIXELS, GRB>(faderTableauPixels, FADER_COMPTE_PIXELS);
    pinMode(FADER_BROCHE_ANALOG, INPUT);
    pinMode(A1, INPUT);
    digitalWrite(A1, LOW);

    // BOUTON  PIN2 DEL PIN3
    bouton.attach(2, INPUT_PULLUP);
    bouton.setPressedState(LOW);
    pinMode(BROCHE_DEL, OUTPUT);
    digitalWrite(BROCHE_DEL, LOW);

    // BOUTON2 PIN4 DEL PIN5
    bouton2.attach(4, INPUT_PULLUP);
    bouton2.setPressedState(LOW);
    pinMode(BROCHE_DEL2, OUTPUT);
    digitalWrite(BROCHE_DEL2, LOW);

    // BOUTON3 PIN6 DEL PIN7
    bouton3.attach(6, INPUT_PULLUP);
    bouton3.setPressedState(LOW);
    pinMode(BROCHE_DEL3, OUTPUT);
    digitalWrite(BROCHE_DEL3, LOW);

    // BOUTON4 PIN8 DEL PIN9
    bouton4.attach(8, INPUT_PULLUP);
    bouton4.setPressedState(LOW);
    pinMode(BROCHE_DEL4, OUTPUT);
    digitalWrite(BROCHE_DEL4, LOW);

    pinMode(BROCHE_PUZZLE1, OUTPUT);
    digitalWrite(BROCHE_PUZZLE1, LOW);

    pinMode(BROCHE_DEL_RADIO, OUTPUT);
    digitalWrite(BROCHE_DEL_RADIO, LOW);

    pinMode(BROCHE_DEL_FADER, OUTPUT);
    digitalWrite(BROCHE_DEL_FADER, LOW);
}

void applyPalette(CRGB *pixels, const CRGBPalette16 &palette,
                  int segmentPixelStart, int segmentPixelCount,
                  int start, int count,
                  uint8_t offset = 0, bool invert = false)
{
    if (count < 1)
        return;
    if (segmentPixelCount < 1)
        return;
    if (start < 0)
        start = 0;
    if (start + count > segmentPixelCount)
        count = segmentPixelCount - start;
    if (count < 1)
        return;

    for (int i = 0; i < count; i++)
    {
        int segPos = start + i;

        int writePos = invert ? segmentPixelCount - 1 - segPos : segPos;

        int indexPalette = (segPos * 256) / (segmentPixelCount) + offset;
        uint8_t indexPalette8 = indexPalette % 256;
        pixels[segmentPixelStart + writePos] =
            ColorFromPalette(palette, indexPalette8, 255, LINEARBLEND);
    }
}

void loop()
{
    monOsc.onOscMessageReceived(traiterMessageOsc);

    // APPUYER SUR BOUTON 1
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

    // APPUYER SUR BOUTON 2
    bouton2.update();

    if (bouton2.pressed())
    {
        digitalWrite(BROCHE_DEL2, HIGH);

        if (digitalRead(BROCHE_DEL) == HIGH)
        {
            digitalWrite(BROCHE_DEL, LOW);
        }
        if (digitalRead(BROCHE_DEL4) == LOW)
        {
            digitalWrite(BROCHE_DEL4, HIGH);
        }
    }

    // APPUYER SUR BOUTON 3
    bouton3.update();

    if (bouton3.pressed())
    {
        digitalWrite(BROCHE_DEL3, HIGH);

        if (digitalRead(BROCHE_DEL) == LOW)
        {
            digitalWrite(BROCHE_DEL, HIGH);
        }
    }

    // APPUYER SUR BOUTON 4
    bouton4.update();

    if (bouton4.pressed())
    {
        digitalWrite(BROCHE_DEL4, HIGH);

        if (digitalRead(BROCHE_DEL2) == HIGH)
        {
            digitalWrite(BROCHE_DEL2, LOW);
        }
        if (digitalRead(BROCHE_DEL3) == LOW)
        {
            digitalWrite(BROCHE_DEL3, HIGH);
        }
    }

    // LA VICTOIRE ?
    if (digitalRead(BROCHE_DEL) == HIGH &&
        digitalRead(BROCHE_DEL2) == HIGH &&
        digitalRead(BROCHE_DEL3) == HIGH &&
        digitalRead(BROCHE_DEL4) == HIGH)
    {
        digitalWrite(BROCHE_PUZZLE1, HIGH);

        if (monChronoBoutons.hasPassed(100))
        {
            monChronoBoutons.restart();
            monOsc.sendInt("/boutons/reussi", 1);
        }
    }
    else
    {
        digitalWrite(BROCHE_PUZZLE1, LOW);

        if (monChronoBoutons.hasPassed(100))
        {
            monChronoBoutons.restart();
            monOsc.sendInt("/boutons/reussi", 0);
        }
    }
    /*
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
    */
    int positionDuFader = analogRead(FADER_BROCHE_ANALOG);
    monOsc.sendInt("/fader", positionDuFader);
    // Calculer le décalage de la palette selon la position de la glissière
    int lightUpCount = map(positionDuFader, 0, 640, 7, 0);
    lightUpCount = constrain(lightUpCount, 0, 7);
    const int start = 0;
    const int offset = 0;
    FastLED.clear();
    applyPalette(faderTableauPixels, palette, 0, 7, start, lightUpCount, offset, false); // pixels 0 à 6
    applyPalette(faderTableauPixels, palette, 7, 7, start, lightUpCount, offset, true);  // pixels 7 à 13 (inversés)
    // ...
    FastLED.show();
    // ...
    delay(20);
}

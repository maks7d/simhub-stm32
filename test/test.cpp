#include <Arduino.h>
#include <Adafruit_NeoPixel.h>

#define LED_PIN PA0
#define NUM_LEDS 8

Adafruit_NeoPixel leds(NUM_LEDS, LED_PIN, NEO_GRB + NEO_KHZ800);

String line;

int rpm = 0;

// ajuste selon voiture (SimHub typique)a
int RPM_MAX = 7000;

void setup() {
    Serial.begin(115200);
    while(!Serial);

    leds.begin();
    leds.clear();
    leds.show();

    Serial.println("STM32 WS2812 READY");
}

void setBarFromRPM(int rpmValue) {

    int level = map(rpmValue, 0, RPM_MAX, 0, NUM_LEDS);

    if (level > NUM_LEDS) level = NUM_LEDS;
    if (level < 0) level = 0;

    for (int i = 0; i < NUM_LEDS; i++) {

        if (i < level) {

            // couleur progressive (vert → rouge)
            if (i < 3) leds.setPixelColor(i, leds.Color(0, 255, 0));        // 3 LEDs vertes (0, 1, 2)
            else if (i < 6) leds.setPixelColor(i, leds.Color(255, 165, 0)); // 3 LEDs oranges (3, 4, 5)
            else leds.setPixelColor(i, leds.Color(255, 0, 0));              // 2 LEDs rouges (6, 7)

        } else {
            leds.setPixelColor(i, leds.Color(0, 0, 0));
        }
    }

    leds.show();
}

void loop() {

    while (Serial.available()) {

        char c = Serial.read();

        if (c == '\n') {

            if (line.startsWith("RPM:")) {

                rpm = line.substring(4).toInt();

                Serial.print("RPM=");
                Serial.println(rpm);

                setBarFromRPM(rpm);
            }

            line = "";
        }
        else {
            line += c;
        }
    }
}
// Beispiel um das Bluetooth Modul zu konfigurieren.
// für eine Anleitung schaue in die readme.md Datei.

#include <SoftwareSerial.h>

// auf diesem Pin empfängt der Arduino Daten vom Bluetooth-Modul (R = receive)
const int rxPin = 6;
// auf diesem Pin sendet der Arduino Daten an das Bluetooth-Modul (T = transmit)
const int txPin = 7;

// Bluetooth Modul an D6 auf dem Grove Shield anschließen
SoftwareSerial bluetooth(rxPin, txPin);

void setup() {
    delay(500);
    Serial.begin(115200);
    unsigned long startZeit = millis();
    while ((!Serial) && ((millis() - startZeit) < 6000)) {
        // warte bis der computer sich mit dem Arduino Seriell verbunden hat.
        // oder mache nach über 6s warten ohne Verbindung weiter.
        1;
    }
    delay(500);
    Serial.println("Grove_Serial_Bluetooth_v3.0_config.ino");

    pinMode(rxPin, INPUT);
    pinMode(txPin, OUTPUT);
    // die Geschwindigkeit des Bluetooth-Moduls
    bluetooth.begin(9600);
    Serial.println("Los geht's: sende AT Befehle an das Modul");
}

void loop() {
    // Daten vom Bluetooth-Modul an den Computer weiterleiten
    if (bluetooth.available()) {
        Serial.write(bluetooth.read());
    }

    // Daten vom Computer (Seriellen Monitor) an das Bluetooth-Modul weiterleiten
    if (Serial.available()) {
        bluetooth.write(Serial.read());
    }
}

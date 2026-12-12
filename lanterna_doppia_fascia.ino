/*
 * Progetto: Controllo luci lanterna con Arduino e RTC DS3231
 * Autore: Corrado Campobasso
 * Fasce orarie di accensione:
 *   1) 06:00 - 08:00
 *   2) 16:30 - 23:30
 */

#include <Wire.h>
#include <RTClib.h>

// Inizializza l'oggetto RTC (DS3231)
RTC_DS3231 rtc;

// Pin del modulo relè e dei due gruppi di LED
const int pinRele = 2;
const int pinLED1 = 8;
const int pinLED2 = 9;

void setup() {
  Serial.begin(9600);

  // Imposta tutti i pin come OUTPUT
  pinMode(pinRele, OUTPUT);
  pinMode(pinLED1, OUTPUT);
  pinMode(pinLED2, OUTPUT);

  // Stato iniziale tutto spento
  digitalWrite(pinRele, LOW);
  digitalWrite(pinLED1, LOW);
  digitalWrite(pinLED2, LOW);

  // Avvia la comunicazione I2C per l'RTC
  if (!rtc.begin()) {
    Serial.println("Modulo RTC non trovato! Controlla i collegamenti.");
    while (1);
  }

  // ATTENZIONE: Decommenta la riga qui sotto SOLO AL PRIMO CARICAMENTO
  // per impostare l'orario dal PC. Poi rimetti "//" e ricarica lo sketch!
  // rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));
}

void loop() {
  // Legge l'orario attuale dal modulo RTC
  DateTime now = rtc.now();

  // Calcola i minuti trascorsi dalla mezzanotte
  int minutiCorrenti = (now.hour() * 60) + now.minute();

  // Prima fascia oraria: 06:00 - 08:00
  int accensione1 = (6 * 60) + 0;    // 06:00 (360 minuti)
  int spegnimento1 = (8 * 60) + 0;   // 08:00 (480 minuti)

  // Seconda fascia oraria: 16:30 - 23:30
  int accensione2 = (16 * 60) + 30;  // 16:30 (990 minuti)
  int spegnimento2 = (23 * 60) + 30; // 23:30 (1410 minuti)

  bool fascia1Attiva = (minutiCorrenti >= accensione1 && minutiCorrenti < spegnimento1);
  bool fascia2Attiva = (minutiCorrenti >= accensione2 && minutiCorrenti < spegnimento2);

  // Controlla se siamo in una delle due fasce orarie stabilite
  if (fascia1Attiva || fascia2Attiva) {
    // Attiva il relè
    digitalWrite(pinRele, HIGH);

    // Esegue la stessa alternanza lenta da 6 secondi
    digitalWrite(pinLED1, HIGH);
    digitalWrite(pinLED2, LOW);
    delay(6000);

    digitalWrite(pinLED1, LOW);
    digitalWrite(pinLED2, HIGH);
    delay(6000);

    // Stampa l'orario e lo stato attivo sul Monitor Seriale
    Serial.print("Luci ACCESE - Orario attuale: ");
    Serial.print(now.hour());
    Serial.print(':');
    if (now.minute() < 10) Serial.print('0');
    Serial.print(now.minute());
    Serial.print(':');
    if (now.second() < 10) Serial.print('0');
    Serial.println(now.second());
  } else {
    // Fuori orario: spegne il relè e i pin dei LED
    digitalWrite(pinRele, LOW);
    digitalWrite(pinLED1, LOW);
    digitalWrite(pinLED2, LOW);

    // Stampa l'orario sul Monitor Seriale per controllo e aspetta 1 minuto
    Serial.print("Luci spente - Orario attuale: ");
    Serial.print(now.hour());
    Serial.print(':');
    if (now.minute() < 10) Serial.print('0');
    Serial.println(now.minute());

    delay(60000);
  }
}

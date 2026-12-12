# automazione-lanterna-natalizia-arduino-rtc
Automazione oraria (06:00-08:00 e 16:30-23:30) per lanterna natalizia con Arduino Uno, RTC DS3231, relè e LED.
# 🎄 Automazione Lanterna Natalizia con Arduino Uno e RTC DS3231

Sistema di automazione oraria racchiuso in cassetta di derivazione per gestire le luci di una lanterna natalizia in salone, mantenendo l'orario preciso anche in assenza di rete elettrica.

## ⚙️ Funzionamento
Il sistema legge l'ora reale dal modulo **RTC DS3231** e attiva automaticamente la lanterna in due fasce orarie giornaliere:
* **Mattina:** `06:00 – 08:00`
* **Sera:** `16:30 – 23:30`

Durante le fasce attive, Arduino eccita il modulo relè principale e alterna i due gruppi di microLED con un ciclo lento di **6 secondi**. Fuori fascia oraria tutto rimane spento e lo stato viene monitorato via Seriale ogni minuto.

## 🔧 Componenti utilizzati
* **Microcontrollore:** Arduino Uno
* **Orologio in tempo reale:** Modulo RTC DS3231 con batteria tampone CR2032
* **Attuazione:** Modulo relè per il carico principale
* **Illuminazione:** Due gruppi di microLED pilotati in alternanza
* **Alloggiamento:** Cassetta di derivazione per cablaggio protetto e ordinato

## 🔌 Schema dei collegamenti
| Componente | Pin Modulo | Pin Arduino Uno | Note |
| :--- | :--- | :--- | :--- |
| **RTC DS3231** | VCC | `3.3V` | Spostato su 3,3V dopo un imprevisto su un pin 5V |
| **RTC DS3231** | GND | `GND` | Massa comune |
| **RTC DS3231** | SDA | `A4` | Bus I2C dati |
| **RTC DS3231** | SCL | `A5` | Bus I2C clock |
| **Modulo Relè** | IN | `D2` | Gestione accensione principale |
| **MicroLED 1** | + (con resistenza) | `D8` | Ciclo alternato (6 s) |
| **MicroLED 2** | + (con resistenza) | `D9` | Ciclo alternato (6 s) |

## 💻 Librerie richieste
* `Wire.h` (integrata nell'IDE Arduino)
* `RTClib.h` di Adafruit (installabile dal Gestore Librerie)

## 💡 Note di realizzazione e Troubleshooting
Durante l'assemblaggio e il collaudo sul campo sono emersi due dettagli utili per chi volesse replicare il progetto:
1. **Ripristino alimentazione RTC:** Un frammento di jumper si è spezzato all'interno di un pin di alimentazione; il problema è stato risolto spostando l'alimentazione del modulo DS3231 sul pin **3,3V** dell'Arduino Uno.
2. **Batteria tampone CR2032:** La batteria fornita con il modulo RTC risultava scarica al primo test, causando la perdita dell'orario allo spegnimento. Sostituendola con una CR2032 nuova e verificando l'avanzamento minuto per minuto tramite **Monitor Seriale**, il sistema è risultato stabile.

## 🚀 Prossimi sviluppi in cantiere
* Termostato ambientale con display I2C, sensore di temperatura/umidità DHT11 e modulo relè.

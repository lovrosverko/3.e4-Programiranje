/* =====================================================================
   PROJEKT: Semafor s telemetrijom na Serial Monitoru
   PREDMET: Programiranje | RAZRED: 3.e4 | BLOK-SAT: 15-16
   OPIS:    Prijelaz na fizicki Arduino Uno R3 u okruzenju Arduino IDE
            i pracenje stanja sustava te broja ciklusa putem
            serijske komunikacije (9600 bauda).
   ===================================================================== */

/* =====================================================================
   BLOK 1: PRETPROCESORSKE DIREKTIVE
   Definiranje fizickih prikljucaka mikroupravljaca (ne zauzima SRAM).
   ===================================================================== */
#define PIN_ZELENA 10
#define PIN_ZUTA   11
#define PIN_CRVENA 12

/* =====================================================================
   BLOK 2: DEKLARACIJA GLOBALNIH VARIJABLI
   Odabir i opis memorijskih varijabli u radnoj memoriji (SRAM).
   ===================================================================== */
unsigned int  trajanjeFaze = 2000; // Trajanje glavnih faza [ms] (2 B)
unsigned int  trajanjeZuto = 1000; // Trajanje prijelaza [ms] (2 B)
unsigned long brojCiklusa  = 0;    // Brojac izvrsenih ciklusa (4 B)

/* =====================================================================
   BLOK 3: POSTAVLJANJE SUSTAVA (SETUP)
   Izvodi se tocno jednom pri ukljucenju napajanja.
   ===================================================================== */
void setup() {
  // Pokretanje serijske komunikacije brzinom 9600 bauda
  Serial.begin(9600);

  // Konfiguracija digitalnih izlaza za LED diode
  pinMode(PIN_ZELENA, OUTPUT);
  pinMode(PIN_ZUTA, OUTPUT);
  pinMode(PIN_CRVENA, OUTPUT);

  // Pocetno sigurno stanje sustava
  digitalWrite(PIN_ZELENA, LOW);
  digitalWrite(PIN_ZUTA, LOW);
  digitalWrite(PIN_CRVENA, LOW);

  Serial.println("=== SUSTAV SEMAFORA POKRENUT ===");
}

/* =====================================================================
   BLOK 4: GLAVNA PROGRAMSKA PETLJA (LOOP)
   Izvrsavanje ciklusa semafora uz ispis statusa na Serial Monitor.
   ===================================================================== */
void loop() {
  brojCiklusa++;

  Serial.print("Ciklus #");
  Serial.println(brojCiklusa);

  // Faza 1: Crveno
  digitalWrite(PIN_CRVENA, HIGH);
  digitalWrite(PIN_ZUTA, LOW);
  digitalWrite(PIN_ZELENA, LOW);
  Serial.println("  STATUS: CRVENO (Zaustavi)");
  delay(trajanjeFaze);

  // Faza 2: Crveno + Zuto
  digitalWrite(PIN_ZUTA, HIGH);
  Serial.println("  STATUS: CRVENO + ZUTO (Priprema)");
  delay(trajanjeZuto);

  // Faza 3: Zeleno
  digitalWrite(PIN_CRVENA, LOW);
  digitalWrite(PIN_ZUTA, LOW);
  digitalWrite(PIN_ZELENA, HIGH);
  Serial.println("  STATUS: ZELENO (Kreni)");
  delay(trajanjeFaze);

  // Faza 4: Zuto
  digitalWrite(PIN_ZELENA, LOW);
  digitalWrite(PIN_ZUTA, HIGH);
  Serial.println("  STATUS: ZUTO (Oprez)");
  delay(trajanjeZuto);
}

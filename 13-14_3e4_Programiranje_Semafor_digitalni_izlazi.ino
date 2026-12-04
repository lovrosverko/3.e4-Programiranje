/* =====================================================================
   PROJEKT: Upravljanje semaforom (digitalni izlazi i sekvence)
   PREDMET: Programiranje | RAZRED: 3.e4 | BLOK-SAT: 13-14
   OPIS:    Upoznavanje sa strukturom C++ programa u 4 standardna
            bloka i upravljanje vremenom ukljucivanja LED dioda.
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
unsigned int trajanjeCrveno = 3000; // Trajanje crvenog svjetla [ms] (2 B)
unsigned int trajanjeZeleno = 3000; // Trajanje zelenog svjetla [ms] (2 B)
unsigned int trajanjeZuto   = 1000; // Trajanje zutog svjetla [ms] (2 B)

/* =====================================================================
   BLOK 3: POSTAVLJANJE SUSTAVA (SETUP)
   Izvodi se tocno jednom pri ukljucenju napajanja.
   ===================================================================== */
void setup() {
  // Konfiguracija pinova LED dioda kao digitalnih izlaza
  pinMode(PIN_ZELENA, OUTPUT);
  pinMode(PIN_ZUTA, OUTPUT);
  pinMode(PIN_CRVENA, OUTPUT);

  // Postavljanje pocetnog sigurnog stanja (sve diode iskljucene)
  digitalWrite(PIN_ZELENA, LOW);
  digitalWrite(PIN_ZUTA, LOW);
  digitalWrite(PIN_CRVENA, LOW);
}

/* =====================================================================
   BLOK 4: GLAVNA PROGRAMSKA PETLJA (LOOP)
   Izvodi se neprekidno u beskonacnoj petlji (ciklus semafora).
   ===================================================================== */
void loop() {
  // Korak 1: Crveno svjetlo (zabrana prolaza)
  digitalWrite(PIN_CRVENA, HIGH);
  digitalWrite(PIN_ZUTA, LOW);
  digitalWrite(PIN_ZELENA, LOW);
  delay(trajanjeCrveno);

  // Korak 2: Crveno i zuto svjetlo (priprema za polazak)
  digitalWrite(PIN_CRVENA, HIGH);
  digitalWrite(PIN_ZUTA, HIGH);
  digitalWrite(PIN_ZELENA, LOW);
  delay(trajanjeZuto);

  // Korak 3: Zeleno svjetlo (slobodan prolaz)
  digitalWrite(PIN_CRVENA, LOW);
  digitalWrite(PIN_ZUTA, LOW);
  digitalWrite(PIN_ZELENA, HIGH);
  delay(trajanjeZeleno);

  // Korak 4: Zuto svjetlo (priprema za zaustavljanje)
  digitalWrite(PIN_CRVENA, LOW);
  digitalWrite(PIN_ZUTA, HIGH);
  digitalWrite(PIN_ZELENA, LOW);
  delay(trajanjeZuto);
}

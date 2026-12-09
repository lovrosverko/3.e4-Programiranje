/* =====================================================================
   PROJEKT: Svjetlosni trkac i signalizacija alarma (for petlja)
   PREDMET: Programiranje | RAZRED: 3.e4 | BLOK-SAT: 25-26
   OPIS:    Vodena vjezba 2. Primjena brojacke petlje for za
            adresiranje digitalnih izlaza (pinovi 10-12) i
            generiranje tocnog broja impulsa alarma bez PWM-a.
   ===================================================================== */

/* =====================================================================
   BLOK 1: PRETPROCESORSKE DIREKTIVE
   Definiranje fizickih prikljucaka mikroupravljaca (ne zauzima SRAM).
   ===================================================================== */
#define PIN_ZELENA      10
#define PIN_ZUTA        11
#define PIN_CRVENA      12
#define PIN_TIPKA_VAL   2
#define PIN_TIPKA_ALARM 3

/* =====================================================================
   BLOK 2: DEKLARACIJA GLOBALNIH VARIJABLI
   Odabir i opis memorijskih varijabli u radnoj memoriji (SRAM).
   ===================================================================== */
byte         stanjeTipkeVal;          // Ocitanje tipke svjetlosni val (1 B)
byte         stanjeTipkeAlarm;        // Ocitanje tipke za alarm (1 B)
unsigned int trajanjeKoraka   = 200;  // Vrijeme jednog koraka [ms] (2 B)
unsigned int trajanjeImpulsa  = 150;  // Poluperioda alarma [ms] (2 B)

/* =====================================================================
   BLOK 3: POSTAVLJANJE SUSTAVA (SETUP)
   Izvodi se tocno jednom pri ukljucenju napajanja.
   ===================================================================== */
void setup() {
  // Pokretanje serijske komunikacije brzinom 9600 bauda
  Serial.begin(9600);

  // Konfiguracija pinova LED dioda kao digitalnih izlaza
  pinMode(PIN_ZELENA, OUTPUT);
  pinMode(PIN_ZUTA, OUTPUT);
  pinMode(PIN_CRVENA, OUTPUT);

  // Konfiguracija tipkala uz interni pull-up otpornik
  pinMode(PIN_TIPKA_VAL, INPUT_PULLUP);
  pinMode(PIN_TIPKA_ALARM, INPUT_PULLUP);

  // Postavljanje pocetnog sigurnog stanja (svi izlazi iskljuceni)
  digitalWrite(PIN_ZELENA, LOW);
  digitalWrite(PIN_ZUTA, LOW);
  digitalWrite(PIN_CRVENA, LOW);

  Serial.println("Sustav spreman. Pritisnite Tipkalo 1 ili 2.");
}

/* =====================================================================
   BLOK 4: GLAVNA PROGRAMSKA PETLJA (LOOP)
   Provjera tipkala i pokretanje odgovarajucih for petlji.
   ===================================================================== */
void loop() {
  // Ocitanje trenutnih stanja oba tipkala
  stanjeTipkeVal   = digitalRead(PIN_TIPKA_VAL);
  stanjeTipkeAlarm = digitalRead(PIN_TIPKA_ALARM);

  // 1. Tipkalo 1: Svjetlosni val naprijed (10->12) i natrag (12->10)
  if (stanjeTipkeVal == LOW) {
    Serial.println("--- POKRETANJE SVJETLOSNOG VALA ---");

    // Uzlazna for petlja (od pina 10 do pina 12)
    for (byte pin = 10; pin <= 12; pin++) {
      Serial.print("Smjer naprijed | Aktivni pin: ");
      Serial.println(pin);

      digitalWrite(pin, HIGH);
      delay(trajanjeKoraka);
      digitalWrite(pin, LOW);
    }

    // Silazna for petlja (od pina 12 natrag do pina 10)
    for (byte pin = 12; pin >= 10; pin--) {
      Serial.print("Smjer natrag   | Aktivni pin: ");
      Serial.println(pin);

      digitalWrite(pin, HIGH);
      delay(trajanjeKoraka);
      digitalWrite(pin, LOW);
    }

    Serial.println("--- SVJETLOSNI VAL ZAVRSEN ---");
  }

  // 2. Tipkalo 2: Brojac od tocno 5 svjetlosnih impulsa alarma
  if (stanjeTipkeAlarm == LOW) {
    Serial.println("!!! UPOZORENJE: ALARM AKTIVIRAN !!!");

    // Brojacka for petlja s fiksnih 5 ponavljanja (1 do 5)
    for (byte i = 1; i <= 5; i++) {
      Serial.print("Alarm impuls: ");
      Serial.print(i);
      Serial.println(" / 5");

      // Ukljucivanje crvene i zute LED diode istovremeno
      digitalWrite(PIN_CRVENA, HIGH);
      digitalWrite(PIN_ZUTA, HIGH);
      delay(trajanjeImpulsa);

      // Iskljucivanje obje LED diode
      digitalWrite(PIN_CRVENA, LOW);
      digitalWrite(PIN_ZUTA, LOW);
      delay(trajanjeImpulsa);
    }

    Serial.println("!!! ALARM ZAVRSEN !!!");
  }
}

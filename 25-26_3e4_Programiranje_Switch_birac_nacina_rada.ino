/* =====================================================================
   PROJEKT: Birac nacina rada uredaja (switch - case i modulo %)
   PREDMET: Programiranje | RAZRED: 3.e4 | BLOK-SAT: 25-26
   OPIS:    Vodena vjezba 1. Tipkalo 1 ciklicki mijenja rezim rada
            (0-3) pomocu operatora %, a Tipkalo 2 resetira sustav.
            Struktura switch-case upravlja izlaznim LED diodama.
   ===================================================================== */

/* =====================================================================
   BLOK 1: PRETPROCESORSKE DIREKTIVE
   Definiranje fizickih prikljucaka mikroupravljaca (ne zauzima SRAM).
   ===================================================================== */
#define PIN_ZELENA      10
#define PIN_ZUTA        11
#define PIN_CRVENA      12
#define PIN_TIPKA_IZBOR 2
#define PIN_TIPKA_RESET 3

/* =====================================================================
   BLOK 2: DEKLARACIJA GLOBALNIH VARIJABLI
   Odabir i opis memorijskih varijabli u radnoj memoriji (SRAM).
   ===================================================================== */
byte stanjeTipkeIzbor;          // Trenutno ocitanje tipke izbor (1 B)
byte stanjeTipkeReset;          // Trenutno ocitanje tipke reset (1 B)
byte zadnjeStanjeIzbor = HIGH;  // Prethodno stanje tipke izbor (1 B)
byte rezimRada         = 0;     // Trenutni rezim rada 0 do 3 (1 B)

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
  pinMode(PIN_TIPKA_IZBOR, INPUT_PULLUP);
  pinMode(PIN_TIPKA_RESET, INPUT_PULLUP);

  // Postavljanje pocetnog sigurnog stanja (svi izlazi iskljuceni)
  digitalWrite(PIN_ZELENA, LOW);
  digitalWrite(PIN_ZUTA, LOW);
  digitalWrite(PIN_CRVENA, LOW);
}

/* =====================================================================
   BLOK 4: GLAVNA PROGRAMSKA PETLJA (LOOP)
   Obrada tipkala i skretnica switch-case za odabir rezima rada.
   ===================================================================== */
void loop() {
  // Ocitanje trenutnih stanja oba tipkala
  stanjeTipkeIzbor = digitalRead(PIN_TIPKA_IZBOR);
  stanjeTipkeReset = digitalRead(PIN_TIPKA_RESET);

  // 1. Provjera tipke za hitni reset (pin 3)
  if (stanjeTipkeReset == LOW) {
    rezimRada = 0;
  }

  // 2. Detekcija silaznog brida na tipki za izbor (pin 2)
  if (stanjeTipkeIzbor == LOW && zadnjeStanjeIzbor == HIGH) {
    // Ciklicki brojac 0-3 pomocu operatora modulo (%)
    rezimRada = (rezimRada + 1) % 4;
    // Zadrska za uklanjanje titranja mehanickog kontakta
    delay(50);
  }
  // Spremanje trenutnog stanja za sljedeci prolaz petlje
  zadnjeStanjeIzbor = stanjeTipkeIzbor;

  // 3. Visestruki odabir stanja pomocu switch-case
  switch (rezimRada) {
    case 0:
      // Sustav iskljucen: sve LED diode iskljucene
      digitalWrite(PIN_ZELENA, LOW);
      digitalWrite(PIN_ZUTA, LOW);
      digitalWrite(PIN_CRVENA, LOW);
      Serial.println("Rezim 0: ISKLJUCENO");
      break;

    case 1:
      // Eko nacin rada: ukljucena samo zelena LED dioda
      digitalWrite(PIN_ZELENA, HIGH);
      digitalWrite(PIN_ZUTA, LOW);
      digitalWrite(PIN_CRVENA, LOW);
      Serial.println("Rezim 1: EKO RAD");
      break;

    case 2:
      // Pojacani rad: ukljucena samo zuta LED dioda
      digitalWrite(PIN_ZELENA, LOW);
      digitalWrite(PIN_ZUTA, HIGH);
      digitalWrite(PIN_CRVENA, LOW);
      Serial.println("Rezim 2: POJACANI RAD");
      break;

    case 3:
      // Maksimalno opterecenje: ukljucena samo crvena LED dioda
      digitalWrite(PIN_ZELENA, LOW);
      digitalWrite(PIN_ZUTA, LOW);
      digitalWrite(PIN_CRVENA, HIGH);
      Serial.println("Rezim 3: MAKSIMALNO OPTERECENJE");
      break;

    default:
      // Sigurnosna grana u slucaju nepoznate vrijednosti
      digitalWrite(PIN_ZELENA, LOW);
      digitalWrite(PIN_ZUTA, LOW);
      digitalWrite(PIN_CRVENA, LOW);
      Serial.println("Greska: Nepoznat rezim!");
      break;
  }

  // Kratka pauza za preglednost serijskog ispisa
  delay(100);
}

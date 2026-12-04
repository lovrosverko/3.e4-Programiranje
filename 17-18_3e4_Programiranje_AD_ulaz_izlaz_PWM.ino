/* =====================================================================
   PROJEKT: PWM regulacija snage trosila s tipkalom i potenciometrom
   PREDMET: Programiranje | RAZRED: 3.e4 | BLOK-SAT: 17-18
   OPIS:    Upravljanje svjetlinom LED diode (PWM) pomocu potenciometra
            uz ukljucivanje i iskljucivanje sustava tipkalom
            (detekcija silaznog brida) te telemetrijski ispis.
   ===================================================================== */

/* =====================================================================
   BLOK 1: PRETPROCESORSKE DIREKTIVE
   Definiranje fizickih prikljucaka mikroupravljaca (ne zauzima SRAM).
   ===================================================================== */
#define PIN_TIPKALO 2
#define PIN_POT     A0
#define PIN_LED_PWM 9
#define PIN_LED_IND 8

/* =====================================================================
   BLOK 2: DEKLARACIJA GLOBALNIH VARIJABLI
   Odabir i opis memorijskih varijabli u radnoj memoriji (SRAM).
   ===================================================================== */
int  stanjeTipkala;              // Trenutno ocitanje pina tipkala (2 B)
int  zadnjeStanjeTipkala = 1;    // Prethodno stanje tipkala (2 B)
int  vrijednostPot;              // 10-bitni ADC rezultat 0-1023 (2 B)
int  pwmIzlaz;                   // 8-bitni PWM izlaz 0-255 (2 B)
bool sustavUkljucen      = false;// Logicko stanje sustava (1 B)

/* =====================================================================
   BLOK 3: POSTAVLJANJE SUSTAVA (SETUP)
   Izvodi se tocno jednom pri ukljucenju napajanja.
   ===================================================================== */
void setup() {
  // Pokretanje serijske komunikacije brzinom 9600 bauda
  Serial.begin(9600);

  // Konfiguracija ulaza uz interni pull-up otpornik
  pinMode(PIN_TIPKALO, INPUT_PULLUP);
  pinMode(PIN_POT, INPUT);

  // Konfiguracija digitalnih izlaza
  pinMode(PIN_LED_PWM, OUTPUT);
  pinMode(PIN_LED_IND, OUTPUT);

  // Postavljanje pocetnog sigurnosnog nultog stanja
  analogWrite(PIN_LED_PWM, 0);
  digitalWrite(PIN_LED_IND, LOW);

  Serial.println("Sustav regulacije spreman.");
}

/* =====================================================================
   BLOK 4: GLAVNA PROGRAMSKA PETLJA (LOOP)
   Izvodi se neprekidno u beskonacnoj petlji.
   ===================================================================== */
void loop() {
  // Ocitanje trenutnih stanja senzora i tipkala
  stanjeTipkala = digitalRead(PIN_TIPKALO);
  vrijednostPot = analogRead(PIN_POT);

  // Detekcija silaznog brida (prijelaz s HIGH na LOW)
  if (stanjeTipkala == LOW && zadnjeStanjeTipkala == HIGH) {
    // Promjena stanja sustava (ukljuceno <-> iskljuceno)
    sustavUkljucen = !sustavUkljucen;
    // Zadrska za uklanjanje titranja mehanickog kontakta
    delay(50);
  }
  zadnjeStanjeTipkala = stanjeTipkala;

  // Upravljanje izlazima ovisno o stanju sustava
  if (sustavUkljucen) {
    // Ukljucivanje indikatorske LED diode
    digitalWrite(PIN_LED_IND, HIGH);

    // Pretvorba 10-bitnog ocitanja (0-1023) u 8-bitni PWM (0-255)
    pwmIzlaz = vrijednostPot / 4;
    // Ogranicavanje vrijednosti na siguran raspon 0 do 255
    pwmIzlaz = constrain(pwmIzlaz, 0, 255);

    analogWrite(PIN_LED_PWM, pwmIzlaz);

    // Telemetrijski ispis aktivnog rada na Serial Monitor
    Serial.print("STATUS: UKLJUCEN | Pot: ");
    Serial.print(vrijednostPot);
    Serial.print(" | PWM (pin 9): ");
    Serial.println(pwmIzlaz);
  } 
  else {
    // Sigurnosno stanje kada je sustav iskljucen
    digitalWrite(PIN_LED_IND, LOW);
    // Eksplicitno iskljucivanje PWM izlaza
    analogWrite(PIN_LED_PWM, 0);

    // Telemetrijski ispis stanja mirovanja na Serial Monitor
    Serial.print("STATUS: ISKLJUCEN | Pot: ");
    Serial.print(vrijednostPot);
    Serial.println(" | PWM (pin 9): 0 (iskljuceno)");
  }

  // Kratka zadrska za stabilnost serijskog ispisa
  delay(50);
}

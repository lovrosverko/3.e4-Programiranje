/* =====================================================================
   PROJEKT: Stupnjevita PWM regulacija snage tipkalom
   PREDMET: Programiranje | RAZRED: 3.e4 | BLOK-SAT: 17-18
   OPIS:    Koristenje internog pull-up otpornika (INPUT_PULLUP),
            detekcija silaznog brida uz uklanjanje titranja kontakta
            i upravljanje svjetlinom LED diode pomocu PWM signala.
   ===================================================================== */

/* =====================================================================
   BLOK 1: PRETPROCESORSKE DIREKTIVE
   Definiranje fizickih prikljucaka mikroupravljaca (ne zauzima SRAM).
   ===================================================================== */
#define PIN_TIPKALO 2
#define PIN_LED_PWM 9

/* =====================================================================
   BLOK 2: DEKLARACIJA GLOBALNIH VARIJABLI
   Odabir i opis memorijskih varijabli u radnoj memoriji (SRAM).
   ===================================================================== */
byte stanjeTipkala;            // Trenutno ocitanje pina tipkala (1 B)
byte zadnjeStanjeTipkala = 1;  // Prethodno stanje tipkala (1 B)
byte pwmIzlaz            = 0;  // 8-bitna PWM vrijednost 0-255 (1 B)

/* =====================================================================
   BLOK 3: POSTAVLJANJE SUSTAVA (SETUP)
   Izvodi se tocno jednom pri ukljucenju napajanja.
   ===================================================================== */
void setup() {
  // Pokretanje serijske komunikacije brzinom 9600 bauda
  Serial.begin(9600);

  // Konfiguracija ulaza s internim pull-up otpornikom (LOW = pritisnuto)
  pinMode(PIN_TIPKALO, INPUT_PULLUP);

  // Konfiguracija PWM izlaza (pin 9 podrzava analogWrite)
  pinMode(PIN_LED_PWM, OUTPUT);

  // Pocetno nulto stanje izlaza (LED iskljucena)
  analogWrite(PIN_LED_PWM, 0);

  Serial.println("PWM regulator spreman. Pritisnite tipkalo.");
}

/* =====================================================================
   BLOK 4: GLAVNA PROGRAMSKA PETLJA (LOOP)
   Detekcija silaznog brida i stupnjevito povecanje PWM ispune.
   ===================================================================== */
void loop() {
  // Ocitanje trenutnog stanja tipkala
  stanjeTipkala = digitalRead(PIN_TIPKALO);

  // Detekcija silaznog brida (prijelaz s HIGH na LOW)
  if (stanjeTipkala == LOW && zadnjeStanjeTipkala == HIGH) {
    // Povecanje PWM vrijednosti u koracima po 51 (0, 51, 102, 153, 204, 255)
    if (pwmIzlaz <= 204) {
      pwmIzlaz = pwmIzlaz + 51;
    }
    else {
      // Povratak na nulu nakon maksimalne svjetline (255)
      pwmIzlaz = 0;
    }

    // Slanje PWM signala na izlazni pin
    analogWrite(PIN_LED_PWM, pwmIzlaz);

    // Ispis trenutne PWM vrijednosti i postotka snage
    Serial.print("PWM vrijednost (0-255): ");
    Serial.print(pwmIzlaz);
    Serial.print(" | Faktor ispune: ");
    Serial.print((pwmIzlaz * 100) / 255);
    Serial.println(" %");

    // Zadrska za uklanjanje titranja mehanickog kontakta
    delay(50);
  }

  // Spremanje trenutnog stanja za sljedeci prolaz petlje
  zadnjeStanjeTipkala = stanjeTipkala;
}

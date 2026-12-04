/* =====================================================================
   PROJEKT: Digitalni kalkulator i dijagnostika napajanja (sizeof)
   PREDMET: Programiranje | RAZRED: 3.e4 | BLOK-SAT: 19-20
   OPIS:    Odabir najmanjeg sigurnog tipa podatka za elektricne
            velicine, izracun napona, struje i snage trosila te
            provjera ukupnog zauzeca SRAM memorije pomocu sizeof().
   ===================================================================== */

/* =====================================================================
   BLOK 1: PRETPROCESORSKE DIREKTIVE
   U ovom zadatku ne koristimo vanjske hardverske pinove.
   ===================================================================== */

/* =====================================================================
   BLOK 2: DEKLARACIJA GLOBALNIH VARIJABLI
   Odabir najmanjeg sigurnog tipa podatka za pojedinu velicinu.
   ===================================================================== */
char          oznakaKanala = 'A';     // Znakovni podatak (1 B)
bool          kratkiSpoj   = false;   // Logicko stanje kvara (1 B)
byte          pwmIspuna    = 180;     // PWM vrijednost 0-255 (1 B)
unsigned int  adcOcitano   = 850;     // Raspon 0-1023 ne stane u byte (2 B)
unsigned int  otporTrosila = 47000;   // 47 kOhm prelazi int max 32767 (2 B)
float         naponV       = 0.0;     // Realni broj s decimalama (4 B)
float         struja_mA    = 0.0;     // Struja u miliamperima (4 B)
unsigned long vrijeme_ms   = 3600000; // 1 sat u ms prelazi 65535 (4 B)

/* =====================================================================
   BLOK 3: POSTAVLJANJE SUSTAVA (SETUP)
   Izracun elektricnih velicina i ispis zauzeca SRAM memorije.
   ===================================================================== */
void setup() {
  Serial.begin(9600);

  // Realno dijeljenje (.0 sprjecava gubitak decimalnog dijela)
  naponV    = (adcOcitano * 5.0) / 1023.0;
  struja_mA = (naponV / otporTrosila) * 1000.0;

  // Zbroj zauzete radne memorije (SRAM) svih varijabli
  byte ukupnoBajtova = sizeof(oznakaKanala) +
                       sizeof(kratkiSpoj) +
                       sizeof(pwmIspuna) +
                       sizeof(adcOcitano) +
                       sizeof(otporTrosila) +
                       sizeof(naponV) +
                       sizeof(struja_mA) +
                       sizeof(vrijeme_ms);

  Serial.println("=== DIJAGNOSTIKA LABORATORIJSKOG ISPRAVLJACA ===");
  Serial.print("Kanal: ");
  Serial.println(oznakaKanala);

  Serial.print("PWM regulacija (0-255): ");
  Serial.println(pwmIspuna);

  Serial.print("Napon na trosilu [V]: ");
  Serial.println(naponV, 2);

  Serial.print("Struja trosila [mA]: ");
  Serial.println(struja_mA, 3);

  Serial.println("\n--- ZAUZECE SRAM MEMORIJE PO TIPU ---");

  // Tip: char | Svrha: jedan ASCII znak
  // Raspon: -128 do 127 | Memorija: 1 bajt
  Serial.print("char (oznakaKanala):          ");
  Serial.print(sizeof(oznakaKanala));
  Serial.println(" B");

  // Tip: bool | Svrha: logicko stanje (true/false)
  // Raspon: 0 (false) ili 1 (true) | Memorija: 1 bajt
  Serial.print("bool (kratkiSpoj):            ");
  Serial.print(sizeof(kratkiSpoj));
  Serial.println(" B");

  // Tip: byte | Svrha: mali prirodni brojevi (npr. PWM, pinovi)
  // Raspon: 0 do 255 | Memorija: 1 bajt
  Serial.print("byte (pwmIspuna):             ");
  Serial.print(sizeof(pwmIspuna));
  Serial.println(" B");

  // Tip: unsigned int | Svrha: prirodni brojevi (ADC 0-1023)
  // Raspon: 0 do 65535 | Memorija: 2 bajta
  Serial.print("unsigned int (adcOcitano):    ");
  Serial.print(sizeof(adcOcitano));
  Serial.println(" B");

  // Tip: unsigned int | Svrha: prirodni brojevi (otpor > 32767)
  // Raspon: 0 do 65535 | Memorija: 2 bajta
  Serial.print("unsigned int (otporTrosila):  ");
  Serial.print(sizeof(otporTrosila));
  Serial.println(" B");

  // Tip: float | Svrha: realni brojevi s decimalnim zarezom
  // Raspon: -3.4028235E+38 do 3.4028235E+38 | Memorija: 4 bajta
  Serial.print("float (naponV):               ");
  Serial.print(sizeof(naponV));
  Serial.println(" B");

  // Tip: float | Svrha: realni brojevi (6-7 znacajnih znamenki)
  // Raspon: -3.4028235E+38 do 3.4028235E+38 | Memorija: 4 bajta
  Serial.print("float (struja_mA):            ");
  Serial.print(sizeof(struja_mA));
  Serial.println(" B");

  // Tip: unsigned long | Svrha: veliki prirodni brojevi i vrijeme
  // Raspon: 0 do 4294967295 | Memorija: 4 bajta
  Serial.print("unsigned long (vrijeme_ms):   ");
  Serial.print(sizeof(vrijeme_ms));
  Serial.println(" B");

  Serial.print("UKUPNO ZAUZECE SRAM-a:        ");
  Serial.print(ukupnoBajtova);
  Serial.println(" B (od 2048 B)");
}

/* =====================================================================
   BLOK 4: GLAVNA PROGRAMSKA PETLJA (LOOP)
   Jednokratni ispis je obavljen u setup(), petlja ostaje prazna.
   ===================================================================== */
void loop() {
}

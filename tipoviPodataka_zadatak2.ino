/* =====================================================================
   PROJEKT: Analiza RC vremenske konstante (tau = R * C)
   PREDMET: Programiranje | RAZRED: 3.e4 | BLOK-SAT: 21-22
   OPIS:    Izracun vremenske konstante RC clana i ukupnog vremena
            potpunog punjenja kondenzatora (5 * tau) pomocu znanstvenog
            zapisa brojeva u C++ jeziku.
   ===================================================================== */

/* =====================================================================
   BLOK 1: PRETPROCESORSKE DIREKTIVE
   U ovom zadatku ne koristimo vanjske hardverske pinove.
   ===================================================================== */

/* =====================================================================
   BLOK 2: DEKLARACIJA GLOBALNIH VARIJABLI
   Odabir sigurnih tipova podataka za otpor, kapacitet i vrijeme.
   ===================================================================== */
unsigned long otpornik        = 100000; // Otpornik R = 100 kOhm [Ohm]
float         kapacitet       = 47e-6;  // Kondenzator C = 47 uF [F]
float         tau             = 0.0;    // Vremenska konstanta [s]
float         vrijemePunjenja = 0.0;    // Vrijeme punjenja 5*tau [s]

/* =====================================================================
   BLOK 3: POSTAVLJANJE SUSTAVA (SETUP)
   Inicijalizacija serijske komunikacije, izracun i ispis rezultata.
   ===================================================================== */
void setup() {
  Serial.begin(9600);

  // Umnozak unsigned long i float automatski daje float rezultat
  tau = otpornik * kapacitet;
  vrijemePunjenja = 5.0 * tau;

  Serial.print("Vremenska konstanta tau [s]: ");
  Serial.println(tau, 3);

  Serial.print("Vrijeme punjenja 5*tau [s]: ");
  Serial.println(vrijemePunjenja, 2);
}

/* =====================================================================
   BLOK 4: GLAVNA PROGRAMSKA PETLJA (LOOP)
   Jednokratni ispis je obavljen u setup(), petlja ostaje prazna.
   ===================================================================== */
void loop() {
}

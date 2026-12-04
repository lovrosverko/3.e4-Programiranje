/* =====================================================================
   PROJEKT: Pretvarac mjernih jedinica i kapaciteta baterije
   PREDMET: Programiranje | RAZRED: 3.e4 | BLOK-SAT: 21-22
   OPIS:    Pretvorba napona (mV -> V) i kapaciteta (mAh -> Ah) te
            izracun ukupne energije baterije u mWh (izbjegavanje
            preljeva 16-bitnog tipa unsigned int).
   ===================================================================== */

/* =====================================================================
   BLOK 1: PRETPROCESORSKE DIREKTIVE
   U ovom zadatku ne koristimo vanjske hardverske pinove.
   ===================================================================== */

/* =====================================================================
   BLOK 2: DEKLARACIJA GLOBALNIH VARIJABLI
   Odabir sigurnih tipova podataka za ulazne i izracunate velicine.
   ===================================================================== */
unsigned int  napon_mV        = 3750; // Nazivni napon celije [mV]
unsigned int  kapacitet_mAh   = 2600; // Nazivni kapacitet celije [mAh]
float         naponV          = 0.0;  // Preracunati napon [V]
float         kapacitet_Ah    = 0.0;  // Preracunati kapacitet [Ah]
unsigned long ukupna_energija = 0;    // Ukupna energija [mWh]

/* =====================================================================
   BLOK 3: POSTAVLJANJE SUSTAVA (SETUP)
   Inicijalizacija serijske komunikacije, izracun i ispis rezultata.
   ===================================================================== */
void setup() {
  Serial.begin(9600);

  // Pretvorba u unsigned long sprjecava preljev preko 65535
  ukupna_energija = (unsigned long)napon_mV * kapacitet_mAh;

  // Pretvorba u float osigurava realno dijeljenje s decimalama
  naponV       = (float)napon_mV / 1000.0;
  kapacitet_Ah = (float)kapacitet_mAh / 1000.0;

  Serial.print("Ukupna energija [mWh]: ");
  Serial.println(ukupna_energija);

  Serial.print("Napon [V]: ");
  Serial.println(naponV);

  Serial.print("Kapacitet [Ah]: ");
  Serial.println(kapacitet_Ah);
}

/* =====================================================================
   BLOK 4: GLAVNA PROGRAMSKA PETLJA (LOOP)
   Jednokratni ispis je obavljen u setup(), petlja ostaje prazna.
   ===================================================================== */
void loop() {
}

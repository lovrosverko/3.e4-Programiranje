# Programiranje – 3.e4 (Tehničar za elektroniku)

Službeni repozitorij izvornih C++ kodova, laboratorijskih vježbi i nastavnih materijala iz predmeta **Programiranje** za 3. razred smjera **Tehničar za elektroniku**.

* **Razred:** 3.e4
* **Fond sati:** 70 sati godišnje (35 dvosatnih laboratorijskih blokova)
* **Nastavnik:** Lovro Šverko, prof. savjetnik
* **Razvojno okruženje:** Arduino IDE
* **Ciljna sklopovska platforma:** Arduino Uno R3 (ATmega328P)

---

## Godišnji izvedbeni kurikulum (GIK) – Plan rada po blok-satima

### Nastavna cjelina I: Analogni temelji i dekonstrukcija algoritama (12 sati)
* **01 – 02:** Uvod u predmet, sigurnosni protokol u praktikumu, pojam algoritma i tablice ulazno-izlaznih signala.
* **03 – 04:** Standardni ANSI dijagrami toka – linijska i razgranata struktura odlučivanja (DA/NE grane).
* **05 – 06:** Cikličke strukture (petlje) u dijagramima toka i upravljanje vremenskim slijedom procesa.
* **07 – 08:** Dekompozicija složenijih tehničkih sustava na elementarne korake i pisanje strukturiranog pseudokoda.
* **09 – 10:** Upravljanje s histerezom, zaštitni uvjeti i pravila analognog otklanjanja pogrešaka bez prikrivanja.
* **11 – 12:** Sinteza analogne faze rada: pregled laboratorijskih bilježnica, dijagrama toka i pseudokoda (vrednovanje).

### Nastavna cjelina II: Sintaksa C++ jezika i kontrola toka u Arduino IDE okruženju (30 sati)
* **13 – 14:** Prijelaz na računalo: struktura C++ programa u 4 standardna bloka (`#define`, varijable, `setup()`, `loop()`), digitalni izlazi i vremenske sekvence (Blink i semafor).
* **15 – 16:** Prijelaz na fizički hardver (Arduino Uno R3 i Arduino IDE), serijska komunikacija (`Serial.begin`, `Serial.print`) i praćenje stanja sustava na Serial Monitoru.
* **17 – 18:** Digitalni ulazi s internim priteznim otpornikom (`INPUT_PULLUP`), detekcija promjene stanja (silazni brid), uklanjanje titranja kontakta i analogna izlazna regulacija pomoću PWM signala (`analogWrite`).
* **19 – 20:** Statički tipovi podataka (`char`, `bool`, `byte`, `int`, `unsigned int`, `long`, `unsigned long`, `float`), sprječavanje preljeva (*overflow*), izbjegavanje dinamičke alokacije (`String`) i mjerenje zauzeća SRAM memorije operatorom `sizeof()`.
* **21 – 22:** Ponavljanje tipova podataka i aritmetički operatori kroz elektrotehničke proračune (pretvorba mjernih jedinica, znanstveni zapis `47e-6`, sprječavanje međupreljeva sufiksom `UL`, RC vremenska konstanta, 10-bitni ADC, regulator napona 7805).
* **23 – 24:** Kontrola toka: višestruko uvjetno grananje `if - else if - else` i logički operatori `&&` i `||` (dvoručna sigurnosna kontrola stroja s dva tipkala i signalnim LED diodama).
* **25 – 26:** Kontrola toka i brojačke petlje: ciklički brojači pomoću operatora ostatka pri dijeljenju (`%`), višestruki odabir `switch - case` (`break` i `default`) te brojačka `for` petlja (uzlazna i silazna petlja – birač načina rada uređaja, svjetlosni trkač i signalizacija alarma).
* **27 – 28:** Programske petlje s uvjetom (`while` i `do-while`) – čekanje na vanjski događaj, zaštitni uvjeti i sprječavanje beskonačnih blokada programa.
* **29 – 30:** Neblokirajuće vremensko upravljanje pomoću funkcije `millis()` – istovremeno izvođenje više neovisnih procesa bez upotrebe funkcije `delay()`.
* **31 – 32:** Vlastite korisničke funkcije (`void` funkcije i funkcije s povratnom vrijednošću i parametrima) – modularno oblikovanje i preglednost koda.
* **33 – 34:** Jednodimenzionalna polja (*arrays*) – pohrana niza mjerenja, indeksiranje elemenata i obrada podataka u petlji.
* **35 – 36:** Provjera usvojenosti gradiva: praktični zadatak kontrole toka, petlji i upravljanja memorijom.

### Nastavna cjelina III: Obrada analognih signala, senzori i serijski protokoli (16 sati)
* **37 – 38:** Analogni ulazi i A/D pretvorba (`analogRead`), rad s potenciometrom i skaliranje očitanih vrijednosti pomoću funkcije `map()`.
* **39 – 40:** Mjerenje fizikalnih veličina pomoću analognih senzora (NTC termistor / LM35 osjetnik temperature, fotootpornik LDR) i kalibracija mjernog lanca.
* **41 – 42:** Filtriranje šuma mjernog signala – izračun aritmetičke sredine i pomičnog prosjeka niza uzoraka.
* **43 – 44:** Dvosmjerna serijska komunikacija (UART) – slanje naredbi s računala u mikrokontroler (`Serial.available`, `Serial.read`) i daljinsko upravljanje sklopovima.
* **45 – 46:** Generiranje zvučnih signala i frekvencijska modulacija (`tone`, `noTone`) – zvučna signalizacija alarma i upozorenja.
* **47 – 48:** Upravljanje izvršnim elementima (aktuatorima) – tranzistorski sklopovi za upravljanje relejima i istosmjernim motorima te upravljanje servomotorima (PWM).
* **49 – 50:** Prikaz podataka na alfanumeričkom LCD zaslonu (I2C komunikacijska sabirnica) i izrada korisničkog sučelja.
* **51 – 52:** Praktikum: integracija senzora, obrade signala i lokalnog prikaza podataka na zaslonu.

### Nastavna cjelina IV: Projektiranje i izrada cjelovitog upravljačkog sustava (18 sati)
* **53 – 54:** Povezivanje znanja: konačni automati stanja (*State Machine*) – oblikovanje složenih upravljačkih sustava pomoću strukture `switch - case` i funkcije `millis()`.
* **55 – 56:** Trajna pohrana postavki u neizbrisivu memoriju mikrokontrolera (EEPROM) – čitanje i zapisivanje kalibracijskih parametara.
* **57 – 58:** Vanjski prekidi (*External Interrupts*, `attachInterrupt`) – trenutni odziv sustava na hitne događaje i brojanje impulsa.
* **59 – 60:** Definiranje projektnog zadatka iz područja elektronike – analiza zahtjeva, odabir komponenata i izrada blok-sheme sustava.
* **61 – 62:** Ožičenje sklopovskog dijela projekta na eksperimentalnoj pločici i pojedinačno ispitivanje ulaznih i izlaznih sklopova.
* **63 – 64:** Programiranje upravljačke logike završnog projekta uz primjenu svih standarda pisanja koda.
* **65 – 66:** Ispitivanje rubnih uvjeta, otklanjanje pogrešaka i optimizacija zauzeća radne memorije.
* **67 – 68:** Izrada tehničke dokumentacije projekta (shema spajanja, opis rada i komentirani izvorni kôd).
* **69 – 70:** Javna prezentacija i obrana učeničkih projekata te zaključna evaluacija rada.

---

## Standardi pisanja koda u ovom repozitoriju

Svi izvorni kodovi (`.ino`) napisani su prema jedinstvenim tehničkim i pedagoškim pravilima:

* **Četiri obvezna bloka koda:**
  1. `BLOK 1: PRETPROCESORSKE DIREKTIVE` (`#define` definicije priključaka i konstanti)
  2. `BLOK 2: DEKLARACIJA GLOBALNIH VARIJABLI` (statički tipovi podataka s opisom namjene)
  3. `BLOK 3: POSTAVLJANJE SUSTAVA (setup)` (inicijalizacija serijske komunikacije, smjerova pinova i nultog sigurnog stanja gdje su svi izlazi isključeni)
  4. `BLOK 4: GLAVNA PROGRAMSKA PETLJA (loop)` (ciklički radni proces)
* **Čitljivost i prijenosivost:** Širina redaka i komentara prilagođena je prikazu bez vodoravnog pomicanja u Arduino IDE okruženju i na GitHubu, uz upotrebu čistih ASCII znakova u komentarima radi sprječavanja pogrešaka kod različitih kodnih stranica.
* **Terminologija:** Za opis radnih stanja dosljedno se koriste izrazi **uključeno** i **isključeno**.

---

## Sigurnosni protokol u praktikumu

Prilikom izvođenja praktičnih laboratorijskih vježbi na eksperimentalnoj pločici (*breadboard*) vrijedi pravilo **beznaponskog ožičenja**:
1. Sve komponente (LED diode, otpornici od 220 oma, tipkala, potenciometri, senzori) spajaju se isključivo dok je **USB kabel odspojen** iz računala i razvojne pločice.
2. Prije spajanja napajanja provjerava se polaritet poluvodičkih elemenata i spojevi prema zajedničkoj masi (`GND`).

---

## Licenca i namjena

Materijali su izrađeni za potrebe redovne nastave i laboratorijskih vježbi iz predmeta **Programiranje** u razredu **3.e4**. Slobodni su za pregledavanje, preuzimanje i korištenje u obrazovne svrhe.

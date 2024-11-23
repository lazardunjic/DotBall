# Specifikacija - DotBall


**Kratak opis igre:**  
<div style="text-align: justify;">
Igra "DotBall" je multiplayer igrica koju mogu da igraju 2 ili 4 igrača. Svaki igrač na tabli (terenu)
predstavljen je krugom, igrači su podeljeni u timove, manji krug predstavlja loptu i cilj igre je
dati što više golova protivniku i pobediti ga. Igrači se kreću po terenu i imaju mogućnost
šutiranja lopte ako je ona dovoljno blizu. Postoje dva moda za igru, jedan je na vreme dok je
drugi na broj postignutih golova. Jedan igrač je vlasnik igre(host) i on pri pokretanju nove igre
bira ukupan broj igrača, mod igre i na kraju generiše kod za igru koji prosleđuje ostalim
igračima. Ostali igrači se povezuju u igru koristeći dobijeni kod i igra može da počne. Takođe,
po svakoj završenoj partiji automatski se čuva učinak igrača i svaki korisnik ima mogućnost da
vidi 10 najboljih igrača klikom na opciju "Best players" u glavnom meniju. U glavnom meniju
takođe postoji opcija "Help", koja se odnosi na pravila igre i "Game settings", koja omogućava
podešavanje same aplikacije.
</div>
<br>

## Slučajevi upotrebe:
1. Igranje partije
2. Podešavanje partije
3. Pristup partiji
4. Podešavanje igre
5. Najbolji igrači
6. Pomoć

## Dijagram lučajeva upotrebe:

<img src="dijagram_slucajeva_upotrebe.png">
<br>

## Opis slučajeva upotrebe:

<div style="text-align: center; font-weight: bold;">Igranje partije </div>
<br>

**Kratak opis:** Igrač započinje jednu partiju igre odabirom odgovarajuće opcija iz glavnog menija aplikacije. Aplikacija učitava podešavanja partije i generiše kod za pristup drugih igrača. Ostali igrači pristupaju partiji uz pomoć koda i partija počinje. Nakon odigrane partije, aplikacija skladišti informacije o odigranoj partiji.

**Akteri:** 
- Host – startuje partiju i igra
- Igrači – pridružuju se partiji i igraju

**Preduslovi:** Aplikacija je pokrenuta i prikazuje glavni meni. Host je kreirao i podesio partiju,
zatim je kod za pristup podeljen ostalim igračima.

**Postuslovi:** Informacije o rezultatu partije su trajno sačuvane.

**Osnovni tok:**
1. Host bira dugme “Create room” iz glavnog menija.
2. Aplikacija prikazuje prozor za podešavanje partije. <br>
2.1. Prelazi se na slučaj upotrebe podešavanje partije, po završetku prelazi se na korak 3.
3. Aplikacija dohvata informacije o podešavanjima partije.
4. Aplikacija generiše kod za pristup igri.
5. Drugi igrači se pridružuju partiji koristeći kod.
6. Igrači biraju timove.
7. Host pokreće igru.
8. Aplikacija konstruiše uslov završetka partije u zavisnosti od izabranog moda igre. <br>
8.1. Ako je izabran mod na vreme potrebno je konstuisati tajmer. <br>
8.1.1. Aplikacija konstruiše tajmer i započinje odbrojavanje. <br>
8.1.2. Prelazi se na korak 9. <br>
8.2. Ako je izabran mod na golove potrebno je konstruisati uslov zaustavljanja za golove.<br>
8.2.1. Aplikacija postavlja maksimalni broj golova jednog tima na odabranu vrednost.<br>
8.2.2. Prelazi se na korak 9.
9. Aplikacija bira tim koji će da izvede loptu.
10. Sve dok nije ispunjen uslov zaustavljanja, ponavljaju se naredni koraci. <br>
10.1. Tim izabran za izvođenje lopte, izvodi loptu. <br>
10.2. Aplikacija proverava da li je postignut gol. <br> 
10.2.1. Ako je postignut gol, potrebno je promeniti rezultat i postaviti tim za izvođenje. <br>
10.2.1.1. Aplikacija povećava broj golova ekipi koja je postigla gol. <br>
10.2.1.2. Ako je ispunjen uslov zaustavljanja prelazi se na korak 11.<br>
10.2.1.3. Aplikacija postavlja tim koji je primio gol za tim koji izvodi loptu.<br>
10.2.1.4. Prelazi se na korak 10.1.<br>
10.3. Igrač pritiska dugme za promenu stanja igre.<br>
10.4. Aplikacija proverava dugme koje je igrač pritisnuo.<br>
10.4.1. Ako je pritisnuto dugme za šut, potrebno je proveriti da li je lopta u radijusu za šutiranje lopte. <br>
10.4.1.1. Aplikacija proverava da li je lopta u radijusu za šutiranje lopte igrača koji je pritisnuo dugme za šutiranje. <br>
10.4.1.1.1. Ako je lopta u radijusu za šutiranje lopte, potrebno je poslati loptu u smeru šuta. <br>
10.4.1.1.1.1. Aplikacija pomera loptu u smeru šuta. <br>
10.4.2. Ako je pritisnuto dugme za pomeranje igrača, igrač se pomera u
odgovarajućem smeru. <br>
10.4.2.1. Aplikacija pomera igrača u odgovarajućem smeru.
11. Po ispunjenju uslova zaustavljanja, potrebno je prikazati konačan rezultat.
11.1. Aplikacija prikazuje konačan rezultat.
12. Aplikacija ažurira rang listu.
13. Aplikacija prikazuje glavni meni. <br>

**Alternativni tokovi:** 
- A1: Neočekivani izlaz: Ako igrač isključi aplikaciju, sve eventualno zapamćene informaije o trenutnoj partiji se poništavaju i aplikacija završava rad.

**Podtokovi:** /

**Specijalni zahtevi:** 
- Aplikacija je povezana na internet radi komunikacije sa drugim igračima.

**Dodatne informacije:** /

<img src="dijagram_sekvenci_igranje_igre.png">
<br><br>


<div style="text-align: center; font-weight: bold;">Podešavanje partije </div> <br>

**Kratak opis:** 
Korisnik podešava opcije za novu partiju, uključujući broj igrača, mod igre, boju timova i korisničko ime i generiše kod za pristup ostalim igračima.

**Akter:** Host

**Preduslov:** Host je vlasnik igre i nalazi se u glavnom meniju i odabrao je opciju "Create
Room".

**Postuslov:** Parametri partije su podešeni prema izboru korisnika.

**Osnovni tok:**
1. Host se nalazi u glavnom meniju.
2. Host bira opciju "Create Room".
3. Host unosi korisničko ime.
4. Host bira broj igrača (1v1 ili 2v2).
5. Host bira mod igre (na vreme ili na određen broj golova).
6. Host podešava boje timova.
7. Aplikacja generiše kod koji se prosleđuje ostalim igračima.
8. Aplikacija primenjuje odabrana podešavanja i kreira parametre nove partije.

**Alternativni tokovi:**
- A1: Ako korisnik ne izvrši promene, ostaju podrazumevana podešavanja.

**Specijalni zahtevi:** 
- Aplikacija mora da bude povezana na internet.

**Dodatne informacije:**
- Na početku je sve podešeno na podrazumevane vrednosti.
- Vreme i broj golova pripadaju određenom opsegu.
- Sistem treba da prikazuje vizuelne indikatore trenutnih podešavanja.

<img src="dijagram_sekvenci_podesavanje_partije.png">
<br><br>

<div style="text-align: center; font-weight: bold;">Pristup partiji</div><br>

**Kratak opis:** Igrač se povezuje na postojeću partiju pomoću dobijenog koda i unosi korisničko ime.

**Akter:** Igrači

**Preduslov:** Partija je kreirana, a host je podelio kod za pristup partiji.

**Postuslov:** Igrač je uspešno povezan na partiju sa izabranim korisničkim imenom.

**Osnovni tok:**
1. Igrač se nalazi u glavnom meniju i bira opciju „Join Room“.
2. Igrač unosi kod za pristup partiji.
3. Igrač unosi korisničko ime.
4. Igrač stiska dugme „Join“ i pridružuje se partiji.
5. Aplikacija validira kod i povezuje gosta sa odgovarajućom partijom.
6. Aplikacija prihvata unos i prikazuje potvrdu o uspešnom povezivanju.

**Alternativni tokovi:**

- A1: Ako kod za igru nije validan, sistem prikazuje grešku i traži ponovni unos koda.
- A2: Ako igrač unese već postojeće korisničko ime, sistem zahteva novi unos.

**Specijalni zahtevi:**
- Aplikacija mora da bude povezana na internet.
- Povezivanje na partiju mora biti omogućeno bez zastoja ili kašnjenja.

**Dodatne informacije:**

- Nakon povezivanja, igrač nema pravo da menja postavke partije.
- Ako igrač izađe iz partije pre početka igre, mesto postaje slobodno i može ga zauzeti drugi igrač.

<img src="dijagram_sekvenci_pristup_partiji.png">
<br><br>

<div style="text-align: center; font-weight: bold;">Podešavanje igre</div><br>

**Kratak opis:**  Igrač podešava igru, odnosno jačinu zvuka i uključivanje/isključivanje muzike.

**Akter:** Igrač

**Preduslov:** Aplikacija je pokrenuta i prikazuje glavni meni.

**Postuslov:** Podešavanja su podešena prema izboru igrača.

**Osnovni tok:**
1. Igrač se nalazi u glavnom meniju i odabrao je opciju "Settings".
2. Igrač prilagođava jačinu zvuka koristeći klizač.
3. Igrač uključuje ili isključuje muziku koristeći dugme za prebacivanje (toggle).
4. Aplikacija primenjuje podešavanja u realnom vremenu.

**Alternativni tokovi:**
- A1: Ako korisnik ne izvrši nikakvu promenu, zvuk i muzika ostaju na prethodno podešenom nivou.

**Specijalni zahtevi:**
Promena nivoa zvuka i statusa muzike mora biti trenutna bez ometanja igre.

**Dodatne informacije:**
- Podržani opseg zvuka: Klizač za jačinu zvuka treba da podržava opseg od 0% (mute) do 100% (maksimalna jačina).
- Podrazumevana podešavanja: Ako korisnik prvi put pokreće igru ili nije prethodno menjao podešavanja, jačina zvuka je podešena na podrazumevano(neka vrednost), a muzika je uključena.

<img src="dijagram_sekvenci_game_settings.png">
<br><br>

<div style="text-align: center; font-weight: bold;">Prikaz najboljih rezultata</div><br>

**Kratak opis:** Igrač pristupa opciji za pregled najboljih rezultata u glavnom meniju aplikacije. Aplikacija prikazuje rang listu sa najboljim rezultatima igrača koji su postignuti tokom odigranih partija.

**Akteri:** Igrač

**Preduslovi:** Aplikacija je pokrenuta i prikazuje glavni meni

**Postuslovi:** Igrač je pregledao rang listu sa najboljim rezultatima.

**Osnovni tok:**
1. Igrač bira dugme „Best players” u glavnom meniju.
2. Aplikacija proverava da li je dostupna internet konekcija za učitavanje najnovijih rezultata (ako su rezultati globalni ili se povezuju sa serverom).
3. Aplikacija dohvata i sortira rezultate na osnovu najboljih skorova.
4. Aplikacija prikazuje rang listu sa najboljim rezultatima, uključujući ime igrača i njihov skor.
5. Igrač može da se vrati u glavni meni klikom na dugme za nazad.

**Alternativni tokovi:**
- A1: Nema internet konekcije: Ako aplikacija ne može da se poveže na internet, prikazuje poruku sa obaveštenjem da rezultati trenutno nisu dostupni i vraća igrača u glavni meni.

**Specijalni zahtevi:** Ako su rezultati globalni, aplikacija zahteva internet vezu za preuzimanje
najnovijih podataka o rezultatima.

<img src="dijagram_sekvenci_bestplayers.png">
<br><br>

<div style="text-align: center; font-weight: bold;">Pomoć</div><br>

**Kratak opis:** Igrač iz glavnog menija bira opciju „Help“. Otvara se prozor sa intrukcijama za igranje igre. Nakon što pročita potrebne informacije igrač može da zatvori prozor i vraća se na glavni meni.

**Akter:** Igrač

**Preduslov:** Aplikacija je pokrenuta i prikazuje glavni meni.

**Postuslov:** Prikazuje se glavni meni.

**Osnovni tok:**
1. Igrač bira dugme "Help" iz glavnog menija.
2. Aplikacija otvara prozor sa instrukcijama za igranje igre.
3. Igrač zatvara prozor.
4. Aplikacija prikazuje glavni meni.

**Alternativni tokovi:** /

**Podtokovi:** /

**Specijalni zahtevi:** /

**Dodatne informacije:** /

<img src="dijagram_sekvenci_help.png">

## Dijagram klasa
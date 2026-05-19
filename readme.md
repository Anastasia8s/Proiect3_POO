# Auto-Review: Sistem Bancar - Gestiune Generica si Design Patterns (Proiect 3)

## 1. Introducere si Descrierea Temei

Acest auto-review descrie ultima varianta a proiectului meu de la POO, in care am dezvoltat o aplicatie pentru un sistem de gestiune bancara. Daca in primele doua etape m-am concentrat mai mult pe functionalitatea de baza si pe invatarea modului in care functioneaza mostenirile si exceptiile, in acest ultim proiect obiectivul a fost sa fac logica mult mai flexibila. Scopul a fost sa respect cerintele temei 3, adica sa aplic principii SOLID, sabloane de proiectare (design patterns) si programare generica (template-uri), pentru a obtine un cod mai curat si mai usor de extins pe viitor.

Tema proiectului meu a ramas aceeasi: aplicatia gestioneaza o banca, o lista de clienti si trei tipuri de conturi principale (Cont Curent, Cont de Economii si Cont de Credit). Fiecare tip de cont are reguli stricte. De exemplu, din contul curent nu poti scoate mai multi bani decat ai, in timp ce contul de credit iti permite sa intri pe minus pana la o anumita limita. Tot acest sistem trebuie sa comunice corect, sa nu aiba erori de memorie (memory leaks) si sa reziste la date introduse gresit de catre utilizator.

## 2. Evolutia aplicatiei: De la Proiectul 2 la Proiectul 3

Ca sa aiba sens modificarile pe care le-am facut acum, mi se pare important sa descriu putin care erau lipsurile proiectului in faza a doua. Proiectul 2 functiona foarte bine, logica de retragere si depunere era corecta, foloseam pointeri inteligenti (`std::shared_ptr`) si idiomul copy-and-swap pentru a ma asigura ca memoria este gestionata corect la copierea bancilor. 

Cu toate acestea, arhitectura era destul de rigida. De exemplu, modul in care cream conturile era destul de "mecanic", apeland constructorii direct in `main`. Daca as fi vrut sa adaug o regula noua la crearea unui cont de credit, ar fi trebuit sa modific codul direct in programul principal. O alta problema era logica pentru dobanzi din clasa `ContEconomii`. Calculul era fixat direct intr-o functie din clasa. Daca banca ar fi vrut sa schimbe strategia de dobanda (sa zicem, sa treaca de la dobanda simpla la una progresiva), as fi fost nevoita sa sterg codul vechi si sa scriu altul, modificand clasa in sine. Acest lucru incalca o regula de baza din programare care spune ca ar trebui sa putem adauga functionalitati noi fara sa "stricam" codul care deja functioneaza. 

In proiectul 3 am rezolvat aceste probleme tehnice. Am modificat codul astfel incat sa centralizez crearea conturilor, sa scot logica matematica a dobanzii in afara clasei si sa folosesc functii template pentru o gestionare mai generala a exceptiilor.

## 3. Implementarea Programarii Generice (Templates)

O cerinta importanta a temei 3 a fost sa transform o clasa care era ceva mai izolata de restul proiectului intr-o clasa sablon (template). M-am gandit destul de mult ce s-ar potrivi natural aici, iar cel mai bun loc mi s-a parut ierarhia de exceptii custom pe care o aveam deja implementata. 

Am luat clasa de exceptie `SumaInvalida`, care inainte era doar o clasa simpla derivata din `ExceptieBancara` ce arunca un mesaj text cand cineva incerca sa depuna sau sa retraga o suma negativa, si am transformat-o in clasa template `SumaInvalida<T>`. Astfel, am adaugat un atribut privat de tip `T` in interiorul ei, care sa memoreze exact valoarea respinsa de catre sistem. Am facut asta pentru ca o suma financiara poate sa apara in program fie ca un numar intreg (`int`), fie ca un numar cu zecimale (`double` sau `float`). Folosind template-uri, pot sa arunc aceeasi exceptie pentru orice tip de date, fara sa fiu nevoita sa scriu cod duplicat pentru fiecare varianta in parte.

Tot in interiorul acestei clase am adaugat o functie membra `getSuma()`, care depinde de tipul `T` si returneaza valoarea stocata. Insa partea de care sunt cea mai multumita este implementarea cerintei cu functia libera template. Am ales sa supraincarc operatorul de afisare `<<` sub forma unei functii libere template declarata `friend` in clasa. In loc sa dea doar un mesaj sec de tipul "suma invalida", acest operator acceseaza atributul de tip `T` din exceptie si formateaza pe ecran exact problema (ex: "[valoare respinsa: -50]"). Mi s-a parut o abordare foarte practica pentru a demonstra intelegerea conceptelor de programare generica aplicata in lumea reala.

## 4. Integrarea Sabloanelor de Proiectare (Design Patterns)

Pentru a organiza codul mult mai bine si pentru a indeplini cerinta cu sabloanele de proiectare, am ales sa folosesc doua pattern-uri clasice care se potriveau perfect cu ceea ce aveam de rezolvat: Factory Method (un pattern creational) si Strategy (un pattern comportamental). Avand in vedere complexitatea acestora, nu a fost nevoie sa folosesc un al treilea pattern mai simplu precum Singleton.

### 4.1. Factory Method
Pana la aceasta etapa a proiectului, cand voiam sa instantiez un cont nou in `main`, foloseam direct comanda de tipul `auto cont1 = std::make_shared<ContCurent>(...)`. Daca logica de initializare ar fi devenit mai complexa pe parcurs (de exemplu, o verificare suplimentara a documentelor inainte de deschiderea contului), as fi aglomerat functia principala inutil. 

Pentru a preveni acest lucru, am implementat sablonul Factory Method, creand clasa `FabricaConturi`. Aceasta clasa contine metode statice (`creeazaContCurent`, `creeazaContEconomii`, etc.) a caror singura treaba este sa instantieze obiectele si sa le returneze ca pointeri inteligenti catre clasa de baza (`shared_ptr<ContBancar>`). Datorita acestei fabrici, codul din `main` a devenit mult mai curat si organizat. Functia principala doar solicita deschiderea unui cont, lasand detaliile tehnice ale asamblarii acelui obiect strict in sarcina fabricii.

### 4.2. Strategy
Al doilea pattern folosit, Strategy, l-am aplicat pe clasa `ContEconomii` pentru a rezolva problema calculului dobanzii de care mentionam in introducere. In loc ca logica matematica a dobanzii sa fie "blocata" in clasa, am extras-o complet.

Am construit o interfata `StrategieDobanda` care are o singura functie pur virtuala numita `calculeazaDobanda()`. Din ea am derivat implementarea concreta `DobandaFixa`. Diferenta acum este ca `ContEconomii` nu mai stie absolut nimic despre procentaje sau formule matematice. El primeste doar un pointer catre aceasta strategie in momentul in care este construit. Cand trebuie sa isi adauge dobanda, contul face un singur lucru: apeleaza strategia primita si asteapta rezultatul. Daca maine as vrea sa adaug un nou tip de dobanda in program, as face pur si simplu o alta derivata din `StrategieDobanda`, fara sa ating nici macar un caracter din codul clasei `ContEconomii`. Este un exemplu perfect de logica decuplata.

## 5. Legatura cu Principiile SOLID

Cand am inceput refactorizarea pentru acest proiect, am incercat sa tin cont de cele cinci principii SOLID prezentate la curs, iar design pattern-urile alese m-au ajutat enorm in acest sens:

- **S (Single Responsibility Principle):** Cred ca acest principiu este respectat cel mai vizibil. Fiecare clasa din proiectul meu are un singur motiv sa fie modificata. Clasa `Banca` doar tine lista de conturi, `FabricaConturi` are responsabilitatea exclusiva de a le crea, iar exceptiile se ocupa doar de erori. Nu am nicio clasa "gigant" care sa faca prea multe lucruri deodata.
- **O (Open-Closed Principle):** Prin utilizarea pattern-ului Strategy, codul meu este clar "deschis pentru extindere si inchis pentru modificare". Asa cum am explicat mai sus, pot adauga cate tipuri noi de dobanda doresc, fara sa fie nevoie sa modific sau sa compilez din nou clasa `ContEconomii`.
- **L (Liskov Substitution Principle):** Faptul ca am pastrat vectorul de `shared_ptr<ContBancar>` in clasa Banca demonstreaza ca orice derivata (Curent, Credit, Economii) poate inlocui complet clasa de baza fara ca logica programului sa crape. Polimorfismul functioneaza corect pentru toate conturile.
- **I (Interface Segregation Principle):** M-am asigurat ca interfetele mele sunt mici si la obiect. Interfata `StrategieDobanda` pe care am creat-o are o singura actiune pertinenta, nu am fortat-o sa faca mai multe lucruri inutile.
- **D (Dependency Inversion Principle):** Clasa `ContEconomii` (modul de nivel inalt) nu mai depinde de detalii de implementare matematice (module de nivel inferior), ci depinde strict de o abstractie: interfata virtuala a strategiei. 

## 6. Concluzii si Incheiere

Incheierea acestui ultim proiect a fost o oportunitate foarte buna de a vedea cum se aseaza piesele de puzzle pe care le-am invatat semestrul acesta. Daca la un ochi neavizat programul pare ca face acelasi lucru ca la proiectul trecut (pentru ca output-ul tranzactiilor din terminal arata similar), sub capota codul este mult mai structurat. 

Personal, cred ca utilitatea acestor reguli (design patterns, SOLID, templates) se vede cu adevarat abia in momentul in care incerci sa schimbi ceva la codul tau. Am inteles ca programarea orientata pe obiecte nu inseamna neaparat sa stii sa scrii clase, ci sa stii sa faci acele clase sa comunice intre ele in asa fel incat sa iti fie usor sa repari un bug in viitor. Consider ca abordarea folosita a raspuns tuturor cerintelor proiectului 3 intr-un mod natural, practic si eficient.

## 7. Bibliografie

1. Erich Gamma, Richard Helm, Ralph Johnson, John Vlissides - *Design Patterns: Elements of Reusable Object-Oriented Software*.
2. Robert C. Martin - *Clean Architecture: A Craftsman's Guide to Software Structure and Design*.
3. Bjarne Stroustrup - *The C++ Programming Language* (pentru partea de Templates si functii libere friend).
4. Materialele, suportul de curs si laboratoarele materiei Programare Orientata pe Obiecte (in special cele pentru Principiile SOLID si tratarea erorilor).
5. Documentatia C++ Reference: https://en.cppreference.com/ (folosita frecvent pentru sintaxa corecta si intelegerea pointerilor inteligenti).
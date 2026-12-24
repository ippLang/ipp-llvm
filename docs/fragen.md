# Fragen-Dokument – LLVM-Compiler für i++

> **Art dieses Dokuments:** Arbeitsdokument im Sinn von Entwurf 3.2 (`docs/entwurf.md`). Es legt **kein
> Sprachverhalten** fest. Es sammelt Fragen an den Besitzer nach Entwurf 4 und seine Antworten.
>
> **Aufbau:**
> - *Beantwortete Grundsatzfragen* `B1` bis `B5` (24.12.2026) und die Quelle `Q1` der Clean-Code-Regeln.
> - *LLVM-spezifische Fragen* haben die Nummern `L1`, `L2` usw.
> - *Sprachfragen für die gemeinsame Spec* stehen hier nur, bis sie nach Entwurf 4 ins Fragen-Dokument der
>   Java-Version übertragen sind; dann steht bei ihnen die dortige Nummer.
>
> Jede offene Frage hat neutrale Optionen, eine Empfehlung und bis zur Entscheidung **keine Antwort**. Eine Antwort
> steht unter ihrer Frage mit Datum und im Wortlaut des Besitzers. Was der Bauende daraus folgert, steht im Entwurf
> und ist dort als Folgerung oder Festlegung des Bauenden gekennzeichnet.

---

## Beantwortete Grundsatzfragen (24.12.2026)

Der Besitzer hat diese fünf Fragen am 24.12.2026 in einem Auswahldialog beantwortet. Die Optionen stehen hier im
Wortlaut des Dialogs; geschrieben hat sie der Bauende. Vorher hatte der Bauende sie im Chat erklärt. Ausführlich
stand dort: zu 1 A, dass Linux-Programme direkt und Windows-Programme über Wine laufen; zu 2 A, dass die
Import-Bibliothek für `kernel32.dll` mit `llvm-dlltool` entsteht und kein Windows-SDK nötig ist; zu 3 A, dass eine
neue Spec-Version bewusst übernommen wird; zu 4 A, dass am Ende jeder Etappe mindestens zwei unabhängige Prüfer
prüfen.

### B1 – Zielplattform des LLVM-Compilers

- A: Windows x86-64 und Linux x86-64 (Windows-Tests über Wine)
- B: nur Windows x86-64 wie Java
- C: zuerst nur Linux x86-64

**Antwort (24.12.2026):** "A: Windows x86-64 und Linux x86-64 (Windows-Tests über Wine)"

### B2 – Laufzeit und Linker

- A: lld; Laufzeit nur über kernel32.dll (Windows) bzw. libc (Linux)
- B: C-Laufzeit auf beiden (mingw64-gcc per sudo dnf)
- C: keine C-Laufzeit, Linux über direkte Systemaufrufe

**Antwort (24.12.2026):** "A: lld; Laufzeit nur über kernel32.dll (Windows) bzw. libc (Linux)"

### B3 – Woher kommen Spec und `.ipp`-Tests?

- A: Git-Submodul CompilerInfrastructure, festgelegter Commit von ipp-reference
- B: Pfad zum lokalen Checkout
- C: Kopie der Tests in ipp-llvm

**Antwort (24.12.2026):** "A: Git-Submodul CompilerInfrastructure, festgelegter Commit von ipp-reference"

### B4 – Wie streng ist der Ablauf?

- A: wie Java (Implementer + frische Prüfer je Aufgabe, PR nach ipp-reference, Merge durch dich)
- B: leichter (Prüfer nur am Etappenende, direkter Push nach ipp-reference)

**Antwort (24.12.2026):** "A: wie Java (Implementer + frische Prüfer je Aufgabe, PR nach ipp-reference, Merge durch
dich)"

**Klarstellung:** Die Antwort sagt nicht, ob ein Pull Request je Aufgabe oder je Etappe gestellt wird; das ist L3.

### B5 – Wohin kommen Spec-Lücken, die beim Bauen auffallen?

Gezeigt war zuerst:
- A: eigenes Fragen-Dokument in ipp-llvm
- B: Fragen-Dokument der Java-Version (eigener Nummernbereich, PR dort)

Der Besitzer fragte: "was genau ist mit eigener nummernbereich gemeint?" Nach der Erklärung war gezeigt:
- A: eigenes Fragen-Dokument in ipp-llvm (eigene Nummern F1 …, Java-Repo bleibt unberührt)
- B: Fragen-Dokument der Java-Version, Block F400–F499, mit not-fixed-yet-Satz in der Spec per PR dort

**Antwort (24.12.2026):** "Es kommt doch auf die Frage an, welchen Teil der Spec. Es gibt Java Spezifische Teile und
llvm Spezifische. Java und llvm spezifisches ist ja eine frage wie man die Spec der Sprache umsetzt. llvm
Spezifisches in llvm Repo Java Spezifisches in Java Version. Ansonsten Teilen die sich die Spec."

---

## Quelle der Clean-Code-Regeln

### Q1 – Auswahl des Besitzers vom 16.12.2026 (für die Java-Version)

In einer Sitzung zur Java-Version hat der Bauende am 16.12.2026 elf Regeln für "Clean Code" vorgeschlagen. Der Text
ist dort nicht committet worden; er steht nur im Verlauf jener Sitzung. Die Antwort des Besitzers lautete wörtlich:

> Frage 1:
> Namen Sprechend
>
> Kurze Methoden: höchstens 45 Zeilen Rumpf. Ausnahme: ein switch, dessen Fälle je nur eine Zeile haben (Verteiler,
> etwa je IR-Befehl eine Methode) oder mit absprache des Besitzers, wenn es sinvol erscheint länger.
>
> Verschachtelung: höchstens 3 Ebenen (if/for/while/switch ineinander), sonst eine Hilfsmethode.
>
> Parameter: höchstens 4, sonst ein Record. Keine boolean-Parameter, die das Verhalten umschalten; stattdessen zwei
> Methoden oder ein Enum.
>
> Eine Aufgabe je Klasse: Eine Klasse hat genau einen Zweck, den ihr Javadoc in einem Satz nennt. Höchstens 500
> Zeilen, sonst aufteilen. Wie aufgeteilt wird, bleibt frei (Entwurf 8, Punkt 1).
>
> Keine Wiederholungen: Gleicher Code ab 5 Zeilen an zwei Stellen wird zusammengeführt. Gleich gebaute Gruppen laufen
> weiter über .gen-Dateien (CLAUDE.md 2.3).
>
> Keine magischen Zahlen: benannte Konstanten, außer 0, 1 und -1. Beispiel: Ein x86-Opcode wird OPCODE_MOV_R64_IMM,
> nicht 0xB8.
>
> Kommentare: Sie erklären das Warum, nicht das Was. Kein auskommentierter Code. Ein TODO nur mit Verweis auf eine
> Frage oder Aufgabe (F225, M4).
>
> Unveränderliche Daten: Felder final, wo möglich. Daten als Records, passend zu Entwurf 9.
>
> Tests: Ein Test prüft genau ein Verhalten, und sein Name sagt welches (unknownDirectiveIsLexerError).
>
> Für Methoden SRP (Single Responsebility Prinzip)
>
> Open Closed Prinzip (OCP)

Auf die Nachfragen zu OCP und zur automatischen Prüfung antwortete er am selben Tag: "Frage 5 A (sinvoll nutzen,
nicht stur)" und "Frage 6 B". Gezeigt war für 5 A: OCP für neue Bausteine derselben Art hinter einer vorhandenen
Schnittstelle, mit vollständigem `switch` über versiegelte Typen als Ausnahme und ohne Besucher-Klassen nur um des
Prinzips willen. Gezeigt war für 6 B: eine eigene automatische Prüfung im Projekt statt Checkstyle.

Am 24.12.2026 schrieb der Besitzer für dieses Repository wörtlich: "Setzte die Sprache um. Nutze Clean code regeln
nach sinnvollem ermessen. Mache es für die llvm variante wie bei der Java version auf einem Referenz branch." Die
Übertragung auf C++ in Entwurf 9.1 und der Name `ipp-reference` des Referenz-Branches sind Festlegungen des
Bauenden.

---

## Antworten vom 24.12.2026, zweite Runde

Vorgelegt im Chat nach der dritten Textprüfung, jeweils mit Optionen und Empfehlung (die Empfehlung ist immer A):
1. Freigabe des Entwurfs. A: freigegeben.
2. Prüfung der Clean-Code-Regeln. A: `clang-tidy` aus CLion mit einem Skript für die übrigen Punkte; B: eine eigene
   Prüfung wie in der Java-Version.
3. Pushen auf den eigenen Arbeitsbranch. A: jederzeit, nie mit `--force`, wie in der Java-Version; B: nur nach
   Zustimmung im Einzelfall.
4. L1 (Teil 1 und Teil 2), 5. L2, 6. L3 – siehe unten.

**Antwort (24.12.2026):** "Mach einfach wie empfphlen. Die Hauptsache ist nur, dass das llvm und Java im workflow
sich nicht stören, wenn etwas sich ändert oder entschieden wird."

Damit gilt bei allen sechs Fragen Option A.

---

## LLVM-spezifische Fragen

### L1 – Einteilung der Fragen und Ablauf bei einer Sprachfrage

**Anlass:** Entwurf 4 und die Antwort zu B5 (oben, wörtlich zitiert).

**Teil 1 – Einteilung.** Der Bauende hat die Antwort so gelesen (Folgerung des Bauenden):
- Eine **Sprachfrage** ist eine Lücke oder ein Widerspruch in der Spec, also im Verhalten von i++-Programmen. Sie
  gilt für beide Compiler und gehört zur gemeinsamen Spec.
- Eine **LLVM-spezifische Frage** betrifft nur, wie der LLVM-Compiler etwas umsetzt, ohne dass sich das Verhalten
  eines i++-Programms ändert (Entwurf, Abläufe, Abhängigkeiten, Optionen von `ippc`, Testgerüst). Sie kommt in
  dieses Dokument.

**Beispiel:** "Darf der Lexer bei `0x` ohne Ziffer einen Fehler melden?" ist eine Sprachfrage. "Läuft der Test unter
Wine mit einem Start-Programm?" ist LLVM-spezifisch.

**Optionen zu Teil 1:**
- **A:** Die Einteilung stimmt so.
- **B:** Die Spec soll selbst Teile haben, die nur für einen der beiden Compiler gelten (z.B. Linux-spezifische
  Regeln nur für den LLVM-Compiler); solche Fragen kommen in dieses Dokument.

**Empfehlung:** A. Beide Compiler übersetzen dieselbe Sprache, und die Spec regelt schon heute Windows und Linux
gemeinsam (z.B. Spec 5.3 für den Exit-Code).

**Teil 2 – Weg einer Sprachfrage.** Beispiel: Beim Bau des Lexers in M1 fällt auf, dass die Spec für einen Fall
nicht sagt, ob er ein Fehler ist.

**Optionen zu Teil 2:**
- **A:** Der Bauende schreibt die Frage in dieses Dokument (Abschnitt *Sprachfragen für die gemeinsame Spec*) und
  legt sie dir vor. Ins Fragen-Dokument der Java-Version überträgst du sie oder eine Sitzung der Java-Version, nach
  deren Regeln. Das LLVM-Repository ändert nichts im Repository der Java-Version.
- **B:** Der Bauende öffnet selbst einen Pull Request im Repository der Java-Version: neue Frage mit einer Nummer aus
  einem eigenen Bereich (z.B. F400 bis F499), Zeile in deren Arbeitsplan Teil 2.1, Satz *is not fixed yet* in der
  Spec. Er folgt dabei deren Regeldatei; betrifft die Frage einen Spec-Abschnitt, der dort nach `CLAUDE.md` 3,
  *Abhängigkeiten*, für einen Strang gesperrt ist, fragt er dich vorher.

**Empfehlung:** A. Die Stränge der Java-Version und ihre Sperren bleiben unberührt, und du entscheidest bei jeder
Frage, wann sie dort hineinkommt.

**Antwort (24.12.2026):** "Mach einfach wie empfphlen. Die Hauptsache ist nur, dass das llvm und Java im workflow
sich nicht stören, wenn etwas sich ändert oder entschieden wird." Gemeint sind die Empfehlungen, also Teil 1 A und
Teil 2 A (vorgelegt als "4AA"). Den zweiten Satz setzt Entwurf 4.1 um.

### L2 – Gelten Regeln, die bisher nur im Java-Entwurf 4.1 oder in der Test-README stehen?

**Anlass:** Einige Sprachregeln stehen im Stand `fe3eea1` noch nicht in der Spec, sondern nur in Dokumenten der
Java-Version. Nach dem Java-Entwurf (Abschnitt 5, Zeile M0), den du freigegeben hast, kommen sie in deren Etappe M0
in die Spec. Nach Entwurf 2 (Anti-Ziele) zählt ein Verhalten, das nicht in der Spec steht, als Spec-Abweichung. Der
LLVM-Compiler braucht diese Regeln:
- **Test-README, Abschnitt *Where an error is reported*** (ab M1): Dort steht, auf welcher Zeile eine Meldung steht,
  z.B. "an unterminated block comment … on the line of the `/*`". Die Test-README sagt selbst: "The section *Where an
  error is reported* is not yet part of the spec … until then this file is their only source." Für einen Teil der
  Fälle legt die Spec im Stand `fe3eea1` die Zeile inzwischen selbst fest (z.B. Spec 10.1, 10.3, 10.4, 10.6); dort
  gilt ohnehin die Spec. Die Frage betrifft nur die übrigen Fälle (Liste in Entwurf 7, Unterschied 8), z.B.
  `invalid/lexer/unterminated_block_comment.ipp` (Etappe M1).
- **Java-Entwurf 4.1, Zeile *Folgefehler des Parsers*** (ab M3, laut Java-Entwurf freigegeben am 02.11.2026): Nach
  einem Syntaxfehler überspringt der Parser Tokens bis einschließlich zum nächsten `;` oder bis vor das nächste `}`
  und meldet keinen weiteren Parser-Fehler, bis er ein `;` oder `}` gelesen hat, das er nicht übersprungen hat. 31 der
  36 Dateien unter `invalid/parser/` erwarten mehrere Fehler und brauchen diese Regel.
- **Java-Entwurf 4.1, Zeile `DLL_PATH`** (ab M10): Eine DLL mit Ordner wird neben die `.exe` kopiert. Dafür gibt es
  keinen Test unter `run/`. Was unter Linux für eine `.so` gilt, sagt die Zeile nicht.

**Optionen:**
- **A:** Diese drei Regeln gelten für den LLVM-Compiler wie die Spec, bis sie in der Spec stehen; danach gilt der
  Wortlaut der Spec. Was eine Regel für Linux nicht sagt (z.B. `.so` bei `DLL_PATH`), ist eine Sprachfrage nach
  Entwurf 4.
- **B:** Es gilt nur die Spec. Was davon abhängt, baut der LLVM-Compiler erst, wenn es in der Spec steht und das
  Submodul diesen Stand hat. Bis dahin werden die betroffenen Tests mit einem Eintrag in
  `tests/known-deviations.txt` übersprungen, der auf L2 verweist (Entwurf 7). Das betrifft schon in M1 jeden Test,
  dessen Markierung von einem der Fälle aus Entwurf 7, Unterschied 8 abhängt.

**Empfehlung:** A. Die Zeilen aus Java-Entwurf 4.1 hast du freigegeben, die Regeln der Test-README sollen nach dem
von dir freigegebenen Java-Entwurf in die Spec kommen, die Tests verlangen sie schon, und sonst würden ab M1 viele
Tests übersprungen.

**Antwort (24.12.2026):** A (Wortlaut bei L1: "Mach einfach wie empfphlen.").

### L3 – Ein Pull Request je Aufgabe oder je Etappe?

**Anlass:** B4 (oben). In der Java-Version geht jede Aufgabe einzeln per Pull Request nach `ipp-reference`; die
nächste Aufgabe beginnt erst nach deinem Merge, "damit jeder Pull Request nur die Commits seiner Aufgabe enthält"
(Regeldatei der Java-Version, `CLAUDE.md` 2.5).

**Beispiel:** Etappe M1 hat drei Aufgaben (Zahlen, Zeichenketten, Operatoren).

**Optionen:**
- **A:** Ein Pull Request je Etappe. Jede Aufgabe wird trotzdem einzeln geprüft (Implementer und frische Prüfer).
  Du mergst einmal am Ende der Etappe, nach der Prüfung durch mindestens zwei unabhängige Prüfer. Beim Beispiel: ein
  Pull Request mit drei Aufgaben.
- **B:** Ein Pull Request je Aufgabe, wie in der Java-Version. Die nächste Aufgabe beginnt erst nach deinem Merge.
  Beim Beispiel: drei Pull Requests, und die Arbeit wartet jeweils auf deinen Merge.

**Empfehlung:** A. Die Arbeit wartet nicht auf jeden einzelnen Merge, und jede Aufgabe ist trotzdem einzeln geprüft
und als eigener Commit im Pull Request sichtbar.

**Antwort (24.12.2026):** A (Wortlaut bei L1: "Mach einfach wie empfphlen.").

---

## Sprachfragen für die gemeinsame Spec

Noch keine.

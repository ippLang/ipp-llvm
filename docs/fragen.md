# Fragen-Dokument – LLVM-Compiler für i++

> **Art dieses Dokuments:** Arbeitsdokument im Sinn von Entwurf 3.2 (`docs/entwurf.md`). Es legt **kein
> Sprachverhalten** fest. Es sammelt Fragen an den Besitzer nach Entwurf 4 und seine Antworten.
>
> **Aufbau:**
> - *Beantwortete Grundsatzfragen* `B1` bis `B5` (24.12.2026) und die Quelle `Q1` der Clean-Code-Regeln.
> - *LLVM-spezifische Fragen* haben die Nummern `L1`, `L2` usw.
> - *Sprachfragen für die gemeinsame Spec* haben die Nummern `S1`, `S2` usw. Ist eine Frage nach Entwurf 4 ins
>   Fragen-Dokument der Java-Version übertragen, steht hier zusätzlich die dortige Nummer.
>
> Jede offene Frage hat neutrale Optionen, eine Empfehlung und bis zur Entscheidung **keine Antwort**. Eine Antwort
> steht unter ihrer Frage mit Datum und im Wortlaut des Besitzers. Was der Bauende daraus folgert, steht im
> Entwurf, in `AGENTS.md`, im Arbeitsplan oder direkt unter der Antwort und ist dort als Folgerung oder Festlegung des
> Bauenden gekennzeichnet.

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

### L4 – Zustimmung zu den Änderungen am Entwurf nach der Freigabe

**Anlass:** Du hast den Entwurf am 24.12.2026 freigegeben (Commit `2a57768`). Bei der Prüfung von Aufgabe M0.2 hat der
Bauende danach Stellen geändert, die mehrdeutig, widersprüchlich oder lückenhaft waren. Laut Kopf des Entwurfs braucht
er vor einer Abweichung von einer ausdrücklichen Aussage deine Zustimmung; die hat er nicht vorher eingeholt. Kein
Punkt ändert das Verhalten eines i++-Programms.

**Die Änderungen:**
1. **Testdateien lesen** (Abschnitt 7, Unterschied 7 und 9, g1 bis g6): Wo die Test-README offen lässt, wie eine Datei
   gelesen wird, gilt das Verhalten des Testgerüsts der Java-Version. Beispiel: Eine Datei unter `invalid/` ohne
   Markierung lässt ihre Tests fehlschlagen.
2. **Bewusste Unterschiede zum Testgerüst der Java-Version** (Unterschied 9, g7 bis g10). Beispiel: Eine Datei unter
   `invalid/` hat vier Tests statt einem.
3. **Grund (b)** (Abschnitt 7, *Was "grün" heißt*) steht jetzt im Wortlaut der Test-README.
4. **Kommentare** (Abschnitt 9; Abschnitt 9.1, Beispiel zu Regel 8): In `.cpp`- und `.h`-Dateien sind alle Kommentare
   deutsch, auch unter `tests/`. Vorher verlangte der Entwurf für Tests an einer Stelle deutsche und an einer anderen
   englische Kommentare. Ein einzelner GoogleTest-Test braucht keinen Kommentar mehr. Typen unter `tests/` nennen ihre
   Quellen wie Typen im Hauptcode.
5. **Wiederholungen** (Abschnitt 9.1, Regel 6): Auch leere Zeilen, `#include`-Zeilen und `namespace`-Zeilen zählen
   nicht mit; vorher waren nur Zeilen aus Klammern ausgenommen.
6. **Clean-Code-Prüfung** (Abschnitt 9.1, *Prüfung*): Die Zeichenfolge `NOLINT` ist außer in den zwei Zeilen aus Regel
   2 überall verboten, weil sie `clang-tidy` abschaltet. Dazu genauere Angaben zu den Beispielen des Selbsttests.
7. **Pfade** von `clang-tidy` und `clang-format`: Abschnitt 3 verweist auf `AGENTS.md` 2.3.

**Optionen:**
- **A:** Du stimmst allen sieben Punkten zu.
- **B:** Du lehnst einzelne Punkte ab (Nummern nennen). Dort gilt wieder der Wortlaut der Freigabe, und der Bauende
  passt den Code an. Bei Punkt 4 musst du dann sagen, welche der zwei alten Aussagen gilt.

**Empfehlung:** A. Mit den Punkten 1 bis 3 lesen beide Compiler dieselben Testdateien gleich, soweit sie nicht bewusst
abweichen; die Punkte 4 bis 7 machen die Regeln eindeutig prüfbar.

**Antwort (24.12.2026):** Punkt 4: "Nein immer English". Zu den Punkten 5 und 6 fragte der Besitzer nach; nach der
Erklärung antwortete er auf die Frage nach den Punkten 1, 2, 3, 5, 6 und 7: "ja, Rest A".

*Folgerung des Bauenden:* Alle Kommentare in `.cpp`- und `.h`-Dateien sind englisch, unter `src/` und unter `tests/`,
auch die Doku-Kommentare und die zwei Ausnahmezeilen aus Abschnitt 9.1, Regel 2. Die übrigen Aussagen von Punkt 4
(kein Kommentar für einen einzelnen GoogleTest-Test nötig; Typen unter `tests/` nennen ihre Quellen) gelten, weil die
Ablehnung nur die Sprache nennt.

### L5 – Nachtrag zu L4 und Lücken im Entwurf

**Anlass:** Die Prüfung am Ende von M0 hat gezeigt, dass L4 unvollständig war (Teil 1). Außerdem hat sie Lücken und
Fehler im Entwurf gefunden (Teil 2). Kein Punkt ändert das Verhalten eines i++-Programms.

**Teil 1 – Was in L4 fehlte.** Alles hier steht schon so im Entwurf.
1. **Nebeneinander mit der Java-Version** (Abschnitt 4.1): Die sechs Regeln dort hat der Bauende erst nach deiner
   Freigabe aus deinem Satz "Die Hauptsache ist nur, dass das llvm und Java im workflow sich nicht stören, wenn etwas
   sich ändert oder entschieden wird." abgeleitet. L4 hat das nicht erwähnt. Beispiel: Ein neuer Stand der
   Java-Version wird nur mit einer eigenen Aufgabe übernommen, nie mitten in einer Aufgabe.
2. **Grund (b)** (L4 Punkt 3) ist mehr als eine Formulierung. Vorher wurde ein Test übersprungen, wenn eine frühere
   Phase *die erwarteten* Fehler meldet, jetzt bei *jedem* Fehler einer früheren Phase. Ein falscher Fehler fällt
   trotzdem auf, weil der Test der früheren Phase dann fehlschlägt.
3. **Warnungen in `valid/`** (L4 Punkt 1, g5): Hier weicht das Testgerüst vom Wortlaut der Test-README ab ("Warnings
   are only compared in files that contain an `// expect-warning` marker"). In `valid/` werden Warnungen nie
   verglichen, auch nicht mit dieser Markierung. Das Testgerüst der Java-Version verhält sich ebenso.
4. **Wiederholungen** (L4 Punkt 5): Die nicht mitgezählten Zeilen unterbrechen eine Folge gleicher Zeilen auch nicht.
   Beispiel: Drei gleiche Zeilen, eine leere Zeile und zwei gleiche Zeilen ergeben fünf gleiche Zeilen.

**Teil 2 – Vorgeschlagene Änderungen.** Als die Frage gestellt wurde, standen die Punkte 5 bis 9 noch nicht im Entwurf;
seit der Antwort stehen sie dort.
5. **Nummern für Sprachfragen:** LLVM-spezifische Fragen heißen `L<n>`, Sprachfragen haben noch keine Nummer. Ein Test,
   der von einer offenen Sprachfrage abhängt, lässt sich deshalb nicht in `tests/known-deviations.txt` eintragen.
   Vorschlag: Sprachfragen heißen hier `S<n>`.
6. **Etappe mit offener Sprachfrage:** Der Entwurf sagt nicht, ob eine Etappe fertig sein kann, solange eine Sprachfrage
   offen ist. Vorschlag wie in Java-Entwurf 3.1: Ja, wenn jede offene Frage im Arbeitsplan steht und dir vorgelegt
   ist. Der abhängige Teil wird nachgeholt, sobald die Antwort in der Spec steht.
7. **Zwei Berichtigungen:** Das Beispiel `run/defer.ipp` (Abschnitt 7) gibt es nicht; es wird `run/stack_overflow.ipp`.
   Und Spec 10.1 und 12.3 legen die Zeile für mehr Fälle einer doppelten Deklaration fest, als Abschnitt 7 sagt.
8. **Name im Grund (c)** (`phase <Name> is not built yet`): Der Entwurf sagt nicht, welche Phase `<Name>` ist. Vorschlag:
   die erste Phase, die nicht gebaut ist. So verhält sich das Testgerüst schon.
9. **Nicht eingebundene `.h`-Dateien** (Abschnitt 9.1, *Prüfung*): Die Clean-Code-Prüfung meldet eine `.h`-Datei, die
   keine `.cpp`-Datei einbindet, weil `clang-tidy` sie sonst nie prüft. Das Skript tut das schon.

**Optionen:**
- **A:** Du stimmst allen neun Punkten zu.
- **B:** Du lehnst einzelne Punkte ab (Nummern nennen). Bei 1 entfällt die Regel, die du nennst; bei 2 und 4 gilt wieder
  der Wortlaut der Freigabe; bei 3 gilt der Wortlaut der Test-README; bei 5 bis 8 bleibt der Entwurf, wie er ist;
  bei 9 wird die Prüfung wieder ausgebaut.

**Empfehlung:** A. Die Punkte 5 und 6 werden schon in M1 gebraucht, die übrigen beschreiben, was das Testgerüst tut.

**Antwort (24.12.2026):** A für alle neun Punkte. Der Bauende hatte L5 (Punkte 1 bis 8), Punkt 9 und L6 im Chat
zusammen vorgelegt und geschrieben: "Wenn alles passt, reicht **„1A, 2 ja, 3B“**." Dabei war 1 die Frage L5 (Punkte 1
bis 8), 2 der Punkt 9 und 3 die Frage L6. Der Besitzer antwortete: "passt".

### L6 – Beginnt M1, bevor PR #14 der Java-Version gemergt ist?

**Anlass:** Spec 2 verweist für `\` am Ende einer Direktivenzeile auf Spec 16, aber dort fehlt die Regel. Der Besitzer
hat sie für die Java-Version am 30.10.2026 festgelegt (F35 Teil a, Antwort A). Die Antwort steht im Fragen-Dokument der
Java-Version, der Spec-Text bisher nur in PR #14 der Java-Version, der am 24.12.2026 noch offen ist. Option A von F35
Teil a lautet: "Steht ein Backslash als **letztes Zeichen** einer Direktivenzeile (direkt vor dem Zeilenumbruch, ohne
Leerzeichen und ohne Kommentar dahinter), setzt die nächste Zeile die Direktive fort. Das gilt für jede Direktive. Der
Zeilenumbruch zählt dann als Leerraum zwischen Tokens."

**Optionen:**
- **A:** M1 wartet auf den Merge von PR #14 und übernimmt zuerst die neue Spec.
- **B:** M1 beginnt mit dem Stand `fe3eea1`. Die Regel aus F35 Teil a gilt für den LLVM-Compiler schon vorab. Den Rest
  von PR #14 übernimmt nach dem Merge eine eigene Aufgabe.

**Empfehlung:** B. Der Lexer wartet dann nicht auf die Java-Version, und die späteren Ergänzungen sind klein.

**Antwort (24.12.2026):** B (Wortlaut bei L5: "passt").

### L7 – Sechs Einzelheiten, die L4 und L5 nicht genannt haben

**Anlass:** Die Textprüfung in Aufgabe M0.3 hat Stellen im Entwurf gefunden, zu denen der Besitzer nicht gefragt
wurde. Kein Punkt ändert das Verhalten eines i++-Programms.
1. **Englisch** (Abschnitt 9, *Sprache*) sind auch Namen im Code und Kommentare in `.cmake`-Dateien und
   `CMakeLists.txt`. Beispiel: `tokenStart`, nicht `tokenAnfang`.
2. **Beispiele der Clean-Code-Prüfung** (Abschnitt 9.1, *Prüfung*): Nennt ein Beispiel einen Pfad unter `tests/`, wird es
   ohne Regel 7 (magische Zahlen) geprüft, wie jede Datei unter `tests/`.
3. **`.h`-Dateien unter `src/`** (Abschnitt 9.1, *Prüfung*; strenger als L5 Punkt 9): Sie müssen von einer `.cpp`-Datei
   unter `src/` eingebunden sein. Eine Testdatei genügt nicht, weil dort Regel 7 nicht geprüft wird.
4. **Etappe mit offener Sprachfrage** (Abschnitt 3.1, Punkt 1; genauer als L5 Punkt 6): Vorgelegt sein müssen nur die
   Sprachfragen, die diese Etappe betreffen. Beispiel: Eine offene Frage zum Präprozessor (M2) hält M1 nicht auf.
5. **Quellen im Doku-Kommentar** (Abschnitt 9): Auch die Test-README und der Entwurf zählen als Quelle, und die Liste der
   Quellen nennt nur Beispiele. In der freigegebenen Fassung war die Liste abschließend und nannte beide nicht.
6. **Ordner der Beispiele** (Abschnitt 9.1, *Prüfung*): Auch die `.h`-Dateien unter `tests/clean-code/samples/` sind vom
   Lauf über `src/` und `tests/` ausgenommen, nicht nur die Dateien `.cpp.sample`.

**Optionen:**
- **A:** Du stimmst allen sechs Punkten zu.
- **B:** Du lehnst einzelne Punkte ab (Nummern nennen). Bei 1 sagst du, welche Sprache gilt; bei 2 und 3 entfällt der
  Satz, und der Bauende passt das Skript an; bei 4 gilt wieder L5 Punkt 6 für jede offene Sprachfrage; bei 5 gilt wieder
  die Liste der freigegebenen Fassung, und der Bauende ändert die Doku-Kommentare, die Test-README oder Entwurf nennen;
  bei 6 sind wieder nur die Dateien `.cpp.sample` ausgenommen, und der Bauende passt Skript und Beispiele an.

**Empfehlung:** A. Die Punkte 1, 2, 3, 5 und 6 sind schon so gebaut; mit Punkt 4 hält eine Frage zu einer späteren
Etappe M1 nicht auf.

**Antwort (25.12.2026):** A für alle sechs Punkte (Wortlaut: "L7 A").

### L8 – Dürfen Unteragenten außerhalb des Repositorys Kopien anlegen und eigene Python-Skripte ausführen?

**Anlass:** In Aufgabe M1.1 haben Implementer und Prüfer in einer Kopie des Quelltexts absichtlich Fehler eingebaut, um
zu sehen, ob die Tests sie bemerken. Die dafür nötigen Befehle `mkdir`, `cp`, `tar`, `diff` und `python3` mit selbst
geschriebenen Skripten standen nicht in der Liste in `AGENTS.md` 2.3. Der Controller hatte sie in einzelnen Aufträgen
erlaubt, obwohl die Regel das nicht vorsah.

**Optionen:**
- **A:** Die Liste erlaubt diese Befehle, aber nur für Ordner außerhalb des Repositorys.
- **B:** Die Liste bleibt, wie sie ist. Solche Tests gibt es ab M1.2 nicht mehr.

**Empfehlung:** A. In M1.1 haben solche Tests fast alle Testlücken gefunden.

**Antwort (25.12.2026):** A (Wortlaut: "A, ergänze die Regel und mach dann weiter.").

---

## Sprachfragen für die gemeinsame Spec

S1 bis S18 betreffen den Lexer. Der Besitzer hat sie am 25.12.2026 beantwortet. Die Fälle, die
Arbeitsplan Teil 3, Etappe M1, *Offene Fragen*, nennt, werden trotzdem erst gebaut, wenn die Antwort in der Spec steht
und das Submodul diesen Stand hat (Entwurf 3.1, Punkt 1).
`(Zeile <n>)` in den Beispielen ist eine Anmerkung; sie und die Leerzeichen davor gehören nicht zum Code. Die Optionen
nennen alle Fehler des Lexers. Einen Fehler einer anderen Stufe, z.B. des Parsers, weil hinter einem falschen Literal das
`;` fehlt, nennen sie nur, wenn sich die Optionen darin unterscheiden. F210 und F211
stehen erst in PR #14 der Java-Version.

### S1 – Darf eine Variable `when` heißen?

Spec 2.3: "Whether `when` is a keyword, and with it whether `i32 when = 1;` is allowed, is not fixed yet." In der
Java-Version ist das F137 Teil 5 (ohne Antwort). `when` steht heute hinter einem Typmuster:
`case Circle c when c.radius > 1.0 -> big(c);`. Offen ist diese Zeile:

```
i32 when = 1;
```

- **A:** Fehler auf dieser Zeile. `when` ist überall reserviert, wie `case`.
- **B:** Erlaubt. `when` hat nur direkt hinter einem Typmuster in einem `case` eine besondere Bedeutung.

**Empfehlung:** A. Weitere Stellen für `when` brauchen dann keine Sonderregel.

**Antwort (25.12.2026):** A (Wortlaut: "S1 A").

### S2 – Welche Zeile nennt der Fehler in einem Literal über mehrere Zeilen?

Die Spec nennt die Zeile nicht. In der Java-Version ist das für Textblöcke F210 Teil 1 (ohne Antwort; dort wird A
empfohlen). `\q` gibt es nicht:

```
str t = """          (Zeile 1)
    eins
    zwei \q          (Zeile 3)
    """;
str s = "eins \      (Zeile 5)
    zwei \q";        (Zeile 6)
```

- **A:** Zeile 1 und Zeile 5, also dort, wo das Literal beginnt.
- **B:** Zeile 3 und Zeile 6, also dort, wo `\q` steht.

**Empfehlung:** B. In einem langen Textblock findet man den Fehler sofort.

**Antwort (25.12.2026):** B (Wortlaut: "S2 B").

### S3 – Was meldet der Compiler bei ungültigem UTF-8?

Spec 1: "The file must be valid UTF-8; otherwise it is an error." Zeile und Anzahl der Fehler sind offen. Beispiel: Zeile
7 und Zeile 9 enthalten je ein ungültiges Byte, Zeile 7 in einem Kommentar.

- **A:** Genau ein Fehler, auf Zeile 7 (erstes ungültiges Byte). Sonst wird an der Datei nichts geprüft.
- **B:** Je ein Fehler auf Zeile 7 und Zeile 9. Der Rest der Datei wird normal geprüft.
- **C:** Genau ein Fehler, immer auf Zeile 1.

**Empfehlung:** A. Meist ist die ganze Datei falsch gespeichert; eine Meldung mit der ersten Stelle reicht.

**Antwort (25.12.2026):** A (Wortlaut: "S3 A").

### S4 – Wie viele Fehler gibt ein String, der über das Zeilenende läuft?

Dass der String ein Fehler ist, steht in Spec 2.7; dass der Fehler auf Zeile 1 gemeldet wird, in der Test-README (gilt
nach L2). Offen ist, wo der Lexer weiterliest. In der Java-Version ist das für
Zeichen-Literale F211 (ohne Antwort; dort wird B empfohlen).

```
str d = "Hello       (Zeile 1)
World";              (Zeile 2)
```

- **A:** Zwei Fehler, Zeile 1 und Zeile 2. Das `"` in Zeile 2 beginnt einen neuen String, der auch nicht geschlossen ist.
- **B:** Ein Fehler, Zeile 1. Auf der Zeile direkt danach meldet der Compiler kein weiteres nicht geschlossenes Literal.

Dieselbe Antwort gilt für Zeichen-Literale. **Empfehlung:** A. Die Regel hat keine Ausnahme, und kein echter Fehler
bleibt verborgen.

**Antwort (25.12.2026):** A (Wortlaut: "S4 A").

### S5 – Was gilt, wenn hinter dem öffnenden `"""` Text steht?

Spec 2.7: "Between this opening `"""` and the end of its line there must be nothing but spaces and tabs; otherwise it is
an error." Offen ist, wo der Lexer weiterliest.

```
str t = """text      (Zeile 1)
    mehr
    """;             (Zeile 3)
```

- **A:** Ein Fehler, Zeile 1. Der Compiler liest den Textblock trotzdem bis zum schließenden `"""`.
- **B:** Fehler auf Zeile 1 und Zeile 3. Der Textblock endet mit Zeile 1; das `"""` in Zeile 3 beginnt einen neuen.

**Empfehlung:** A. Das Ende des Textblocks ist eindeutig, und Zeile 3 ist nicht falsch.

**Antwort (25.12.2026):** A (Wortlaut: "S5 A").

### S6 – Welche Unicode-Version bestimmt, was ein Buchstabe ist?

Spec 2.2: "A **letter** is a character of the Unicode general category L (Lu, Ll, Lt, Lm or Lo)". Eine Version nennt sie
nicht, und neue Versionen bringen neue Buchstaben. Beispiel: `i32 X = 1;`, wobei `X` für das Zeichen U+2EBF0 steht, das
es erst seit Unicode 15.1 gibt.

- **A:** Die Spec nennt eine feste Version, 15.0. Beide Compiler melden im Beispiel einen Fehler.
- **B:** Die Spec nennt keine Version; jeder Compiler benutzt seine eigene. Dann kann ein Compiler das Beispiel annehmen
  und der andere es ablehnen.

**Empfehlung:** A. Beide Compiler verhalten sich gleich, und 15.0 ist die Version von Java 21.

**Antwort (25.12.2026):** A (Wortlaut: "S6 A").

### S7 – Wie wird der Pfad zwischen `<` und `>` in `import` gelesen?

Spec 12.3 nennt "how `<path>` is read into tokens and parsed" ausdrücklich "Not fixed yet". In der Java-Version ist das
F206 Teil 2 (ohne Antwort; dort wird A empfohlen).

```
import <geometry/3D.ipp> as geo;     (Zeile 1)
import < std.ipp >;                  (Zeile 2)
import <my lib/x.ipp> as x;          (Zeile 3)
```

Für Zeile 1 und Zeile 3 gibt es die genannten Ordner und Dateien.

- **A:** Alles zwischen `<` und `>` ist Text, wie in `"…"`. Zeile 1 und Zeile 3 sind gültig. Zeile 2 ist ein Fehler, weil
  der Pfad mit einem Leerzeichen statt mit `.ipp` endet.
- **B:** Wie A, aber jedes Leerzeichen und jeder Kommentar zwischen `<` und `>` ist ein Fehler. Zeile 1 ist gültig,
  Zeile 2 und Zeile 3 sind Fehler.
- **C:** Zwischen `<` und `>` steht normaler Code. Zeile 1 ist ein Fehler, weil `3D` eine falsche Zahl ist. Zeile 2 ist
  gültig. Zeile 3 ist ein Fehler, weil zwischen `my` und `lib` kein `/` steht.

**Empfehlung:** A. `<…>` und `"…"` erlauben dann dieselben Dateinamen.

**Rückfrage (25.12.2026):** "S7 wie macht das c/c++?" Antwort des Bauenden: wie A. Mit GCC und Clang (C und C++)
ausprobiert: `#include <geometry/3D.h>` und `#include <my lib/x.h>` gehen; `#include < stdio.h >` ist ein Fehler, weil die
Leerzeichen zum Dateinamen gehören; ein Kommentar zwischen `<` und `>` gehört ebenfalls zum Dateinamen.

**Antwort (25.12.2026):** A (Wortlaut: "S7 A").

### S8 – Darf ein Tab vor einer Direktive stehen?

Spec 16.1: "A directive is the first token on its line (spaces before it are allowed; so are comments, section 2.1)".
Offen ist, ob "spaces" auch Tabs meint. In der Java-Version ist das F84 (ohne Antwort; dort wird A empfohlen). `→` steht
im Beispiel für einen Tab:

```
→#define LOGGING
```

- **A:** Ja. Leerzeichen, Tabs und Kommentare sind erlaubt. Die Zeile ist eine Direktive.
- **B:** Nein. Nur Leerzeichen und Kommentare sind erlaubt. Die Zeile ist ein Fehler.

**Empfehlung:** A. Spec 2.1 erlaubt Tabs vor jedem anderen Token, und Einrückung mit Tabs ist verbreitet.

**Antwort (25.12.2026):** A (Wortlaut: "S8 A").

### S9 – Darf ein Literal über mehrere Zeilen in einer Direktive stehen?

**Teil 1 – Textblock.** Spec 16.1: Eine Direktive "ends at the end of that line". Zu einem Textblock, der über mehrere
Zeilen geht, sagt die Spec dort nichts. In der Java-Version gibt es dazu keine Frage.

```
#define TEXT """     (Zeile 1)
    Hallo
    """              (Zeile 3)
str s = TEXT;
```

- **A:** Ja. Der Textblock gehört ganz zur Direktive; sie endet am Ende von Zeile 3.
- **B:** Nein. Fehler auf Zeile 1, weil eine Direktive am Zeilenende endet.

**Empfehlung:** A. Ein Textblock ist ein einziges Token und wird nicht zerschnitten. Für B spricht, dass ein
Zeilenumbruch in einem Block-Kommentar die Direktive beendet (Spec 2.1).

**Teil 2 – String mit Zeilenfortsetzung.** Option A von F35 Teil a (vom Besitzer am 30.10.2026 gewählt, Wortlaut bei L6)
sagt, dass ein Backslash als letztes Zeichen einer Direktivenzeile die Direktive fortsetzt. Ein Beispiel mit einem String
gab es dort nicht.

```
#define S "a \       (Zeile 1)
  b"                 (Zeile 2)
```

- **A:** Erlaubt. Die Direktive endet am Ende von Zeile 2; `S` steht für `"a b"`.
- **B:** Fehler auf Zeile 1, weil die Direktive dort endet.

**Empfehlung:** A. Das entspricht dem Wortlaut von F35 Teil a.

Die Antworten auf beide Teile gelten für jede Direktive, z.B. auch für `#error`.

**Antwort (25.12.2026):** A für beide Teile (Wortlaut: "S9 A").

### S10 – Was gilt für ein `_` direkt hinter dem Suffix `f`?

Spec 2.4: "In a decimal literal, `_` stands only directly between two digits of the same digit part". Ebenfalls in Spec
2.4 steht, dass ein Literal vor dem ersten Zeichen endet, das nicht dazugehören kann: "If this character is a letter
(2.2), a digit or `.`, that is an error." `_` fehlt in dieser Aufzählung, und ein Name darf mit `_` beginnen (Spec 2.2).
In der Java-Version gibt es dazu keine Frage.

```
#define _a + 2f
f32 x = 1f_a;        (Zeile 2)
```

- **A:** Fehler auf Zeile 2. `1f_a` ist ein falsch geschriebenes Zahl-Literal, wie `100_` und `1fx`.
- **B:** Kein Fehler. Der Lexer liest das Literal `1f` und den Namen `_a`; nach dem Ersetzen steht dort `1f + 2f`.

**Empfehlung:** A. Für `_` hinter einer Ziffer gilt schon dasselbe (`100_` ist in Spec 2.4 ein Fehler).

**Antwort (25.12.2026):** A (Wortlaut zu S10 und S11: "wie empfohlen").

*Hinweis:* In der Fassung, die dem Besitzer vorlag, stand im Makro `+ 2` statt `+ 2f`. Dann ist Zeile 2 auch unter B ein
Fehler, weil `1f + 2` zwei verschiedene Typen hat (Spec 4.1).

### S11 – Zählt ein falsch geschriebenes Zahl-Literal als erstes Token seiner Zeile?

Spec 16.1: "A directive is the first token on its line". Was gilt, wenn vor dem Direktivennamen etwas steht, das der Lexer
als Fehler meldet, sagt die Spec nicht. In der Java-Version gibt es dazu keine Frage. Die Regel für `\` am Zeilenende
steht bei L6.

```
100_ #define X 5 \   (Zeile 1)
+ 1 \                (Zeile 2)
+ 2                  (Zeile 3)
```

Zeile 1 enthält unter jeder Option einen Fehler, weil `100_` falsch geschrieben ist (Spec 2.4).

- **A:** Fehler auf Zeile 1 und Zeile 2. `100_` zählt als Token. `#define` ist dann nicht das erste Token, Zeile 1 ist
  keine Direktive, und das `\` in Zeile 2 setzt keine Direktive fort.
- **B:** Fehler nur auf Zeile 1. `100_` zählt nicht. Die Direktive gilt und geht bis Zeile 3.

Dieselbe Antwort gilt, wenn statt `100_` ein Zeichen vor `#define` steht, das zu keinem Token gehört, z.B. `€`. Spec 2
nennt `€` "not part of any token"; unter A muss die Spec deshalb ausdrücklich sagen, dass es in Spec 16.1 trotzdem als
erstes Token seiner Zeile zählt.
**Empfehlung:** A. Auch in `100 #define X 5`, mit einem richtigen Literal, ist `#define` nicht das erste Token.

**Antwort (25.12.2026):** A (Wortlaut zu S10 und S11: "wie empfohlen").

*Folgerung des Bauenden:* Dasselbe gilt für alles andere, was auf derselben Zeile vor einem Direktivennamen beginnt und endet
und was der Lexer als Fehler meldet: ein falsch geschriebenes Zeichen-Literal, einen falsch geschriebenen String oder
Textblock und ein `\`. Beginnt die Zeile dagegen mit einem `#`, das keinen Direktivennamen beginnt (z.B.
`#foo #define X 5`), gilt S18. Für ein Literal, das auf einer
früheren Zeile beginnt, gilt S12.

### S12 – Ist eine Direktive erlaubt, wenn auf ihrer Zeile vorher ein Literal über mehrere Zeilen endet?

Spec 16.1: "A directive is the first token on its line". Für einen Block-Kommentar, der auf einer früheren Zeile beginnt,
sagt Spec 2.1, dass der Direktivenname dahinter das erste Token seiner Zeile ist. Für ein Literal über mehrere Zeilen
(Textblock oder String mit Zeilenfortsetzung) sagt die Spec nichts. Gemeint ist ein Literal, das nicht selbst in einer
Direktive begonnen hat. Hat es in einer Direktive begonnen, gilt S9. In der Java-Version gibt es dazu keine Frage.

```
str t = """           (Zeile 1)
    Hallo
    """ #define X 5   (Zeile 3)
;                     (Zeile 4)
```

- **A:** Fehler auf Zeile 3. Der Textblock steht auch auf dieser Zeile, also ist `#define` dort nicht das erste Token.
- **B:** Kein Fehler. Der Textblock zählt nur zu Zeile 1, wo er beginnt. `#define X 5` ist eine Direktive, und das `;` in
  Zeile 4 beendet die Deklaration von `t`.

Dieselbe Antwort gilt, wenn das Literal falsch geschrieben ist, z.B. mit `\q` in Zeile 2. Der Fehler für `\q` kommt dann
unter beiden Optionen dazu.
**Empfehlung:** A. Vor `#define` stehen auf Zeile 3 die Zeichen `"""`, und Spec 16.1 erlaubt dort nur Leerzeichen und
Kommentare.

**Antwort (25.12.2026):** A (Wortlaut: "S12 A").

### S13 – Wie viele Fehler gibt ein nicht geschlossenes Literal, das auf einer späteren Zeile noch einen Fehler enthält?

Test-README, *Where an error is reported* (gilt nach L2): "an unterminated string, text block or character literal: on the
line of the opening quote". Spec 2.8: "A `\` in a literal must be followed by one of the forms in the table; otherwise it is
an error." Ob beide Fehler gemeldet werden, wenn beides zutrifft, sagt keine der beiden Stellen. S2 betrifft nur
geschlossene Literale. In der Java-Version gibt es dazu im Stand `fe3eea1` keine Frage.

```
str s = "eins \      (Zeile 1)
    zwei \q          (Zeile 2)
i32 k = 1;           (Zeile 3)
```

Das schließende `"` fehlt, und `\q` gibt es nicht.

- **A:** Ein Fehler, Zeile 1.
- **B:** Zwei Fehler, Zeile 1 und Zeile 2.

Dieselbe Antwort gilt für einen Textblock ohne schließendes `"""`.
**Empfehlung:** A. Ein nicht geschlossener Textblock geht bis zum Ende der Datei. Unter B würde dann auch richtiger Code
dahinter Fehler ergeben, z.B. ein `\` am Ende einer Direktivenzeile.

**Antwort (25.12.2026):** A (Wortlaut: "S13 A").

### S14 – Ist `'''` ein leeres Zeichen-Literal und der Anfang eines zweiten oder ein einziges falsches Literal?

Spec 2.6 nennt `''` ein leeres Zeichen-Literal und einen Fehler. Dieselbe Stelle zeigt `chr j = ''';` mit dem Kommentar
"error: ' must be written as \'". Ob das dritte `'` ein neues Literal beginnt, sagt sie nicht. In der Java-Version gibt es
dazu im Stand `fe3eea1` keine Frage.

```
chr j = ''' /*       (Zeile 1)
i32 k = 100_;        (Zeile 2)
*/                   (Zeile 3)
```

Zeile 1 enthält unter jeder Option einen Fehler.

- **A:** `''` ist ein leeres Literal. Das dritte `'` beginnt ein zweites, das bis zum Ende von Zeile 1 nicht geschlossen
  wird; das `/*` gehört dazu. Zeile 2 ist also Code, und `100_` ist dort ein Fehler. Das `*/` in Zeile 3
  beendet dann keinen Kommentar, sondern ist die Tokens `*` und `/`; einen weiteren Fehler meldet der Parser dort nach der
  Regel aus L2 nicht.
- **B:** `'''` ist ein einziges falsch geschriebenes Literal. Danach beginnt `/*` einen Kommentar bis Zeile 3. Zeile 2 steht
  im Kommentar und ergibt keinen Fehler.

Bei `chr j = ''';` steht der Fehler des Lexers unter beiden Optionen auf derselben Zeile.
**Empfehlung:** A. Das nächste `'`, das nicht zu einer Escape-Sequenz gehört, schließt ein Zeichen-Literal immer; `'''`
braucht keine Sonderregel.

**Antwort (25.12.2026):** A (Wortlaut: "S14 A").

*Hinweis:* In der Fassung, die dem Besitzer vorlag, stand bei A auch auf Zeile 3 ein Fehler. Der Unterschied zwischen den
Optionen (Zeile 2) war derselbe.

### S15 – Wo endet ein Zeichen-Literal mit einem `\` direkt vor dem Zeilenende?

Spec 2.6: "A character literal must not contain a line break; otherwise it is an error." Spec 2.8: "A line continuation in a
character literal or in a text block is an error." Ein Textblock geht hinter einer solchen Zeilenfortsetzung weiter. Ob das
auch für ein Zeichen-Literal gilt, sagt die Spec nicht.

```
chr a = 'x\          (Zeile 1)
chr b = 'y';         (Zeile 2)
```

Zeile 1 enthält unter jeder Option einen Fehler.

- **A:** Fehler nur auf Zeile 1. Das Literal endet am Zeilenende und ist nicht geschlossen; Zeile 2 ist richtig.
- **B:** Fehler auf Zeile 1 und Zeile 2. Das Literal geht in Zeile 2 weiter und endet erst am `'` vor `y`. Das `'` hinter `y`
  beginnt dann ein neues Literal, das nicht geschlossen ist.

**Empfehlung:** A. Ein Zeichen-Literal endet dann immer spätestens am Zeilenende, und Zeile 2 ist nicht falsch.

**Antwort (25.12.2026):** A (Wortlaut: "S15 A").

### S16 – Wie viele Fehler gibt ein geschlossenes Literal mit Fehlern auf mehreren Zeilen?

Nach der Antwort auf S2 steht der Fehler dort, wo `\q` steht. Ob der Compiler bei mehreren solchen Stellen in einem Literal
jede meldet, sagt die Spec nicht. S13 betrifft nur nicht geschlossene Literale. In der Java-Version gibt es dazu im Stand
`fe3eea1` keine Frage.

```
str t = """          (Zeile 1)
    eins \q          (Zeile 2)
    zwei \q          (Zeile 3)
    """;             (Zeile 4)
```

- **A:** Zwei Fehler, Zeile 2 und Zeile 3.
- **B:** Ein Fehler, Zeile 2. Der Compiler meldet nur die erste falsche Stelle eines Literals.

**Empfehlung:** A. Man sieht alle falschen Stellen auf einmal. Weil das Literal geschlossen ist, steht sein Ende fest, und
der Code dahinter ergibt dadurch keine falschen Fehler.

**Antwort (25.12.2026):** A (Wortlaut zu S16 und S17: "16 und 17 wie empfohlen").

### S17 – Was gilt, wenn in `import <…` auf derselben Zeile kein `>` steht?

Nach der Antwort auf S7 ist alles zwischen `<` und `>` Text, wie in `"…"`. Wo der Pfad endet, wenn das `>` auf der Zeile
fehlt, sagt weder die Spec noch diese Antwort. In der Java-Version gehört das zu F206 Teil 2.

```
import <std.ipp;          (Zeile 1)
i32 a = 100_;             (Zeile 2)
i32 b = 5 > 4 ? 1 : 2;    (Zeile 3)
```

Zeile 1 enthält unter jeder Option einen Fehler.

- **A:** Fehler auf Zeile 1 und Zeile 2. Der Pfad endet spätestens am Zeilenende, wie ein String. Zeile 2 ist normaler Code,
  und `100_` ist dort ein Fehler. Zeile 3 ist richtig.
- **B:** Fehler auf Zeile 1 und Zeile 3. Der Pfad geht bis zum nächsten `>`, also bis in Zeile 3. Der Fehler in Zeile 2 wird
  nicht gemeldet, und hinter dem `>` steht in Zeile 3 nur noch `4 ? 1 : 2;`, das ist keine Deklaration.

**Empfehlung:** A. Ein vergessenes `>` stört dann nur seine eigene Zeile.

**Antwort (25.12.2026):** A (Wortlaut zu S16 und S17: "16 und 17 wie empfohlen").

### S18 – Setzt ein `\` eine Zeile fort, die mit einem unbekannten Direktivennamen wie `#foo` beginnt?

Spec 2.10 nennt `foo` einen Namen ("The name of the directive is the sequence of letters (2.2) and `-` directly after the
`#`"), sagt aber auch: "Each directive (section 16) begins with a **directive name**", und `#foo` ist keiner. Ob die Zeile
trotzdem eine Direktivenzeile ist, die ein `\` nach der Regel aus L6 fortsetzt, sagt die Spec nicht. In der Java-Version gibt
es dazu im Stand `fe3eea1` keine Frage.

```
#defin X 5 \         (Zeile 1)
+ 1 \                (Zeile 2)
+ 2                  (Zeile 3)
```

Zeile 1 enthält unter jeder Option einen Fehler, weil es `#defin` nicht gibt (gemeint war `#define`).

- **A:** Fehler nur auf Zeile 1. Die Zeile gilt als Direktive mit falschem Namen; sie geht bis Zeile 3.
- **B:** Fehler auf Zeile 1 und Zeile 2. Zeile 1 ist keine Direktive. Das `\` in Zeile 2 setzt also keine fort und ist ein
  Fehler.

Dieselbe Antwort gilt für ein `#` ohne Namen direkt dahinter, z.B. `# define X 5 \`.
**Empfehlung:** A. Ein Tippfehler im Namen ergibt dann einen Fehler und nicht auf jeder Fortsetzungszeile einen weiteren.

**Antwort (25.12.2026):** A (Wortlaut: "A", direkt nach der Vorlage von S18).

*Folgerungen des Bauenden:*
- Steht hinter `#foo` auf derselben Zeile ein Direktivenname (`#foo #define X 5 \`) oder ein weiteres `#`, das keinen
  Direktivennamen beginnt (`#foo #bar X \`), ändert das nichts: Die Zeile ist eine Direktive mit falschem Namen.
- Steht vor dem ersten solchen `#` auf seiner Zeile etwas anderes, das der Lexer als Fehler meldet (`100_ #foo X \`), oder das Ende eines Literals,
  das auf einer früheren Zeile beginnt, dann beginnt die Zeile nicht mit dem `#`. Sie ist wie bei S11 und S12 keine
  Direktive. Das gilt nicht für eine Zeile, die zu einer Direktive gehört, die auf einer früheren Zeile begonnen hat (durch
  ein `\` am Zeilenende, L6, oder ein Literal über mehrere Zeilen, S9): Dort ist das `#` nur ein Fehler, und die Direktive
  geht weiter.

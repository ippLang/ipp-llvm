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

### L9 – Beginnt M2, bevor PR #14 der Java-Version gemergt ist, und was gilt dann schon?

**Anlass:** PR #14 der Java-Version schreibt Spec 16 neu und ist am 26.12.2026 noch offen. L6 hat dieselbe Frage nur für M1
beantwortet. Nach Entwurf 3.1, Punkt 1 wird eine Antwort erst gebaut, wenn sie in der Spec steht. Dort fehlen noch:
1. die Antworten des Besitzers auf Sprachfragen dieses Dokuments (`S<n>`) und zwei frühere Antworten aus dem
   Fragen-Dokument der Java-Version: F35 Teil b vom 30.10.2026 (`#ifdef Target` und `#ifdef Arch` sind Fehler; PR #14
   ergänzt dasselbe für `#ifndef`) und F216 vom 09.12.2026 (ein zweites `#default` in einem `#switch-start` ist ein Fehler);
2. zwei Regeln aus PR #14, die vorhandene Tests verlangen: `#else`, `#endif`, `#case`, `#default` und `#switch-end` ohne
   passenden offenen Block sind Fehler, ebenso eine Direktive, die nicht am Anfang ihrer Zeile steht (Spec 16.1).

**Optionen:**
- **A:** M2 wartet auf den Merge von PR #14. Die Antworten auf die Sprachfragen dieses Dokuments fehlen danach trotzdem
  noch in der Spec.
- **B:** M2 beginnt mit dem Stand `fe3eea1`. Was unter 1 und 2 steht, gilt für den LLVM-Compiler schon vorab, auch im
  Lexer, dessen Abbrüche damit wegfallen. `#target`, `#arch`, `#<` und `>#` kommen nach dem Merge mit einer eigenen Aufgabe.
- **C:** M2 beginnt mit dem Stand `fe3eea1`, aber nichts gilt vorab. Mindestens drei vorhandene Tests scheitern dann
  (`conditionals.ipp`, `switch.ipp` und `macros.ipp` unter `invalid/preprocessor/`).

**Empfehlung:** B. PR #14 regelt keinen der offenen Fälle ganz, und Warten allein bringt die Antworten nicht in die Spec.

**Antwort (26.12.2026):** B (Wortlaut: "L9 B").

*Folgerung des Bauenden:* Vorab gelten die Antworten auf S1 bis S42, auch in Parser und Treiber (z.B. S1 und S24) und auch
die künftigen auf S29 bis S32 und S34 bis S42. Für spätere Sprachfragen gilt wieder Entwurf 3.1, Punkt 1.

### L10 – Darf der Entwurf Python 3 für alle Skripte unter `scripts/` nennen?

**Anlass:** Entwurf 3, *Abhängigkeiten*, nannte Python 3 bis zu dieser Antwort nur "für Prüfskripte unter `scripts/`".
`scripts/generate-unicode-tables.py` ist kein Prüfskript: Es erzeugt `src/lexer/UnicodeTables.h`. Zum Übersetzen von
`ippc` braucht man kein Python.

**Optionen:**
- **A:** Ja. Der Entwurf nennt Python 3 als eigenen Punkt: "Python 3 für die Skripte unter `scripts/`".
- **B:** Nein. Der Entwurf bleibt, und der Bauende ersetzt das Skript durch eines ohne Python.

**Empfehlung:** A. Es kommt keine neue Abhängigkeit dazu.

**Antwort (26.12.2026):** A (Wortlaut: "L10 ja").

### L11 – Gelten die Antworten auf S43 bis S48 vorab?

**Anlass:** Nach der Antwort auf L9 gelten Antworten auf Sprachfragen, bevor sie in der Spec stehen; der Bauende bezieht das
auf S1 bis S42 (Folgerung unter L9). S43 bis S48 stehen erst seitdem in diesem Dokument. Ohne neue Antwort gilt für sie
Entwurf 3.1, Punkt 1: Lexer (S43 bis S45) und Präprozessor (S46 bis S48) brechen in diesen Fällen ab, bis die Antwort in der
Spec steht und das Submodul diesen Stand hat.

**Optionen:**
- **A:** Ja. Die Antworten auf S43 bis S48 gelten vorab, wie bei L9. Entwurf 3.1, Punkt 1 nennt dann S1 bis S48.
- **B:** Nein. Der Compiler bricht dort ab, bis die Antworten in der Spec stehen.

**Empfehlung:** A. Sobald S43 bis S45 beantwortet und eingebaut sind, hat der Lexer dann keinen Abbruch mehr.

---

## Sprachfragen für die gemeinsame Spec

S1 bis S19 betreffen den Lexer. Der Besitzer hat S1 bis S18 am 25.12.2026 und S19 am 26.12.2026 beantwortet. Nach der
Antwort auf L9 gelten die Antworten vorab. Der Lexer setzt sie seit Aufgabe M2.1 um, außer der auf S1: Ob `when` ein Name sein
darf, prüft der Parser (M3). Auch S43 bis S45 betreffen den Lexer; sie sind in M2.1 aufgefallen und offen. Dort bricht er ab
(Arbeitsplan Teil 3, Etappe M2, *Offene Fragen*).
`(Zeile <n>)` in den Beispielen ist eine Anmerkung; sie und die Leerzeichen davor gehören nicht zum Code. Die Optionen
nennen alle Fehler des Lexers, ab S20 auch alle des Präprozessors. Einen Fehler einer anderen Stufe, z.B. des Parsers, weil
hinter einem falschen Literal das `;` fehlt, nennen sie nur, wenn sich die Optionen darin unterscheiden. F210, F211, F216
und F220 stehen erst in PR #14 der Java-Version, nicht im Stand `fe3eea1`.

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

*Folgerung des Bauenden:* Der eine Fehler steht für alles, was auf der Zeile des öffnenden `"""` hinter ihm falsch ist. Eine
falsche Escape-Sequenz auf einer späteren Zeile ist ein eigener Fehler (S16), wenn der Textblock geschlossen ist (sonst gilt
S13).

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

*Folgerungen des Bauenden:*
- Ein Pfad beginnt an einem Zeichen `<`, vor dem als letztes Token `import` oder `from` steht. Das gilt auch, wenn das Zeichen
  sonst der Anfang von `<=`, `<<`, `<<=`, `<<<` oder `<<<=` wäre. Leerraum und Kommentare zwischen beiden ändern nichts
  (Spec 2.1). Was gilt, wenn eine Direktive oder ein Fehler dazwischen steht, fragt S43.
- Eine Direktive endet am Ende ihrer Zeile (Spec 16.1). Ein `import` in einer Direktive und ein `<` im Code dahinter gehören
  deshalb nicht zusammen: Stehen `i32 a = b`, `#define I import` und `< c;` auf drei Zeilen, ist das `<` der Operator.
- Der Pfad endet am nächsten `>` derselben Zeile, auch wenn davor `//`, `/*` oder ein Anführungszeichen steht. Ob ein `\` im
  Pfad eine Escape-Sequenz beginnt, fragt S45.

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

*Folgerung des Bauenden:* Zwei falsche Escape-Sequenzen eines Strings auf derselben Zeile sind zwei Fehler auf dieser Zeile. Ein
Zeichen-Literal steht immer auf einer Zeile und ergibt nur einen Fehler, auch wenn mehreres daran falsch ist.

### S17 – Was gilt, wenn in `import <…` auf derselben Zeile kein `>` steht?

Nach der Antwort auf S7 ist alles zwischen `<` und `>` Text, wie in `"…"`. Wo der Pfad endet, wenn das `>` auf der Zeile
fehlt, sagt weder die Spec noch diese Antwort. In der Java-Version gehört das zu F206 Teil 2.

```
import <std.ipp;                (Zeile 1)
const i32 a = 100_;             (Zeile 2)
const i32 b = 5 > 4 ? 1 : 2;    (Zeile 3)
```

Zeile 1 enthält unter jeder Option einen Fehler.

- **A:** Fehler auf Zeile 1 und Zeile 2. Der Pfad endet spätestens am Zeilenende, wie ein String. Zeile 2 ist normaler Code,
  und `100_` ist dort ein Fehler. Zeile 3 ist richtig.
- **B:** Fehler auf Zeile 1 und Zeile 3. Der Pfad geht bis zum nächsten `>`, also bis in Zeile 3. Der Fehler in Zeile 2 wird
  nicht gemeldet, und hinter dem `>` steht in Zeile 3 nur noch `4 ? 1 : 2;`, das ist keine Deklaration.

**Empfehlung:** A. Ein vergessenes `>` stört dann nur seine eigene Zeile.

**Antwort (25.12.2026):** A (Wortlaut zu S16 und S17: "16 und 17 wie empfohlen").

*Hinweis:* Als der Besitzer antwortete, fehlte in Zeile 2 und 3 des Beispiels das `const`. Zeile 3 war damit unter A nicht
richtig, wie die Option sagte: Nach Spec 5.1 darf dort keine Variable stehen. (Gemeldet hätte der Parser das nach der Regel aus
L2 nicht.) Was A bedeutet, ist in beiden Fassungen dasselbe: Der Pfad endet spätestens am Zeilenende.

*Folgerung des Bauenden:* Das `import` hat damit seinen Pfad gehabt. Ein `<` hinter einem solchen Pfad ist der Operator und
beginnt keinen zweiten Pfad, auch wenn zwischen beiden noch etwas steht, das der Lexer als Fehler meldet.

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
  Direktive. Das gilt nicht für eine Zeile, die schon vor diesem `#` zu einer Direktive gehört, weil die Direktive weiter vorn
  auf derselben Zeile begonnen hat (`#define X 100_ #foo Y \`) oder auf einer früheren Zeile (durch
  ein `\` am Zeilenende, L6, oder ein Literal über mehrere Zeilen, S9): Dort ist das `#` nur ein Fehler, und die Direktive
  geht weiter.

### S19 – Setzt ein `\` die Direktive fort, wenn es am Ende eines nicht geschlossenen Zeichen-Literals steht?

Nach der Antwort auf S15 endet ein Zeichen-Literal spätestens am Zeilenende, auch mit einem `\` direkt davor. Nach der Regel
aus L6 setzt ein `\` als letztes Zeichen einer Direktivenzeile die Direktive fort. Ob ein `\`, das noch zum nicht
geschlossenen Literal gehört, das auch tut, sagt weder die Spec noch eine der beiden Antworten. In der Java-Version gibt es
dazu im Stand `fe3eea1` keine Frage.

```
#define X 'a \       (Zeile 1)
+ 1 \                (Zeile 2)
+ 2                  (Zeile 3)
```

Zeile 1 enthält unter jeder Option einen Fehler, weil das Literal nicht geschlossen ist.

- **A:** Fehler nur auf Zeile 1. Das `\` setzt die Direktive fort; sie geht bis Zeile 3.
- **B:** Fehler auf Zeile 1 und Zeile 2. Das `\` gehört nur zum Literal, die Direktive endet mit Zeile 1. Das `\` in Zeile 2
  setzt also keine fort und ist ein Fehler.

**Empfehlung:** A. Ein vergessenes `'` ergibt dann einen Fehler und nicht auf jeder Fortsetzungszeile einen weiteren, wie bei
S18.

**Antwort (26.12.2026):** A (Wortlaut: "S19 A").

*Folgerung des Bauenden:* Dasselbe gilt für `'''` (`#define X ''' \`), weil das dritte `'` nach S14 ein Zeichen-Literal beginnt,
und für einen Import-Pfad ohne `>` (`#define X import <a \`), der nach S17 ebenfalls am Zeilenende endet. Das
gilt, wenn direkt vor dem Zeilenende eine ungerade Anzahl von `\` steht, z.B. eines oder drei. Was bei einer geraden Anzahl gilt,
fragt S44 (für einen Import-Pfad zusammen mit S45).

S20 bis S42 betreffen den Präprozessor (Spec 16), S24, S34, S37 und S41 dazu den Parser. Im Stand `fe3eea1` gibt es dazu in
der Java-Version keine Frage, außer es steht dabei. Der Besitzer hat S20 bis S28 und S33 am 26.12.2026 beantwortet; sie
lagen ihm im Chat in gekürzter Fassung vor, mit denselben Optionen. S29 bis S32 und S34 bis S42 sind offen. Die Angaben zu
C++ sind aus dem Standardentwurf und dem Quelltext von Clang gelesen und nicht ausprobiert, außer es steht dabei.

### S20 – Prüft der Compiler hinter einem `#error` weiter?

Spec 16.4: "`#error "message"` in a branch that is used stops the compilation with that message." PR #14 sagt "stops
compilation with an error with that message". Ob hinter dem `#error` noch Fehler gemeldet werden, ist damit nicht klar.
In der Java-Version gibt es dazu keine Frage.

```
#error "a"           (Zeile 1)
#ifdef               (Zeile 2)
#endif               (Zeile 3)
```

`#ifdef` ohne Namen ist ein Fehler (S21).

- **A:** Fehler auf Zeile 1 und Zeile 2. `#error` ist ein Fehler wie jeder andere; das Programm wird nicht übersetzt.
- **B:** Fehler nur auf Zeile 1. Der Compiler hört beim ersten `#error` auf.

**Empfehlung:** A. Der Test `invalid/preprocessor/conditionals.ipp` verlangt es: `#error` in Zeile 19, weitere Fehler in
Zeile 27 und 31. Unter B müsste er geändert werden.
**C++:** Der Standard sagt nur, dass `#error` das Programm ungültig macht ([cpp.error]). Clang behandelt es wie jeden
Fehler und liest weiter (im Quelltext gelesen, nicht ausgeführt).

**Antwort (26.12.2026):** A (Wortlaut: "S20 A").

### S21 – Muss eine Direktive genau ihre Form haben?

Spec 16 zeigt die Formen nur in Beispielen. Was gilt, wenn etwas fehlt oder zu viel ist, sagt sie nicht. In der
Java-Version gibt es dazu keine Frage.

```
#ifdef                         (Zeile 1)
#endif                         (Zeile 2)
#ifndef A B                    (Zeile 3)
#endif A                       (Zeile 4)
#switch-start Target           (Zeile 5)
#case(win) const i32 K = 1;    (Zeile 6)
#switch-end                    (Zeile 7)
```

- **A:** Fehler auf Zeile 1, 3, 4 und 6. Jede Direktive hat genau eine Form; alles Fehlende und alles Zusätzliche außer
  Kommentaren ist ein Fehler.
- **B:** Fehler auf Zeile 1, 3 und 6. Wie A, aber hinter `#else`, `#endif`, `#default` und `#switch-end` darf weiterer
  Text stehen und wird überlesen.
- **C:** Fehler nur auf Zeile 1. Nur Fehlendes ist ein Fehler, Zusätzliches wird überlesen.

**Empfehlung:** A. Eine Regel ohne Ausnahme, und Code hinter `#case(win)` geht nicht still verloren. Statt `#endif A`
schreibt man `#endif // A`. Unter C müsste `conditionals.ipp:31` geändert werden.
**C++:** wie A: "a preprocessing token cannot follow a #else or #endif directive" ([cpp.cond]). Clang gibt dafür nur
eine Warnung.

**Antwort (26.12.2026):** A (Wortlaut: "S21 A").

*Folgerung des Bauenden:* Das sind die Formen (`NAME` und `VALUE` sind Platzhalter für einen Namen):
- `#define NAME`, wenn hinter `NAME` nicht direkt ein `(` steht (S27); dahinter beliebig viele Tokens, auch keins;
- `#define NAME(`, dann null oder mehr Parameternamen mit je einem `,` zwischen zweien, dann `)`, dahinter beliebig viele
  Tokens, auch keins;
- `#undef NAME`, `#ifdef NAME`, `#ifndef NAME`, `#switch-start NAME`;
- `#case(VALUE)`;
- `#else`, `#endif`, `#default`, `#switch-end`;
- `#error`, dahinter genau ein String oder Textblock (ob auch einer mit `u8` davor, fragt S46).

Ob eine Direktive ihre Form hat, wenn in ihr etwas steht, das der Lexer als Fehler meldet, fragt S47.

Ein Direktivenname zählt bei "beliebig viele Tokens" nicht mit: Mitten in der Zeile ist er ein Fehler (L9, Punkt 2), und am
Anfang einer fortgesetzten Zeile gilt S38.

### S22 – Was gilt für den Block hinter einem fehlerhaften `#ifdef` oder `#switch-start`?

Dass Zeile 1 im Beispiel ein Fehler ist, entscheidet S21. Offen ist, was mit den Zeilen dahinter geschieht. In der
Java-Version gibt es dazu keine Frage.

```
#ifdef               (Zeile 1)
#error "a"           (Zeile 2)
#else                (Zeile 3)
#error "b"           (Zeile 4)
#endif               (Zeile 5)
```

- **A:** Fehler nur auf Zeile 1. Der Block gehört zum fehlerhaften `#ifdef`, und alle seine Zweige fallen weg.
- **B:** Fehler auf Zeile 1 und Zeile 4. Der Block gehört dazu, und es gilt der `#else`-Zweig, als wäre der Name nicht
  definiert.
- **C:** Fehler auf Zeile 1 bis 5. Das fehlerhafte `#ifdef` öffnet keinen Block; `#else` und `#endif` stehen dann
  allein.

**Empfehlung:** A. Ein Schreibfehler ergibt genau einen Fehler. C widerspricht den Tests (`conditionals.ipp:28`, `:32`,
`switch.ipp:6`, `:7`).
**C++:** Der Standard regelt es nicht. Clang verwirft ohne Namen den ganzen Block, wie A (im Quelltext gelesen); bei
`#ifndef A B` gibt es nur eine Warnung und wertet `A` aus.

**Antwort (26.12.2026):** A (Wortlaut: "S22 A").

*Folgerung des Bauenden:* Dasselbe gilt für jede andere fehlerhafte Direktive am Anfang ihrer Zeile (Spec 16.1), die einen
Block öffnet, z.B. `#switch-start Colour`, `#ifdef Target` und `#ifndef A B`. Offen ist es in einem Makro-Aufruf (S30
Teil 4) und in einer fortgesetzten Zeile (S38). Zu einem `#ifdef` mitten in der Zeile und zu den übrigen Direktiven siehe
S40, zu `#error` S48.

### S23 – Darf ein Makro-Argument leer sein?

Spec 16.4: "A macro with parameters needs exactly as many arguments as it has parameters." Ob "nichts" ein Argument ist,
sagt sie nicht. In der Java-Version gibt es dazu keine Frage.

**Teil 1 – Aufruf.**

```
#define CALL(f, a) f(a)      (Zeile 1)
#define ID(x) x              (Zeile 2)
fn start() {                 (Zeile 3)
  CALL(stop, );              (Zeile 4)
  stop(ID());                (Zeile 5)
}
```

`stop` ist eine Funktion ohne Parameter.

- **A:** Fehler auf Zeile 4 und 5. Jedes Argument braucht mindestens ein Token.
- **B:** Fehler nur auf Zeile 5. `ID()` hat kein Argument; hinter einem Komma darf ein Argument leer sein.
- **C:** Kein Fehler. Beide Aufrufe ergeben `stop();`.

**Empfehlung:** A. Ein vergessenes Argument fällt sofort auf. Der Test `invalid/preprocessor/macros.ipp:10` (`SQUARE()`)
schließt C aus.
**C++:** wie C ([cpp.replace.general]: "including those arguments consisting of no preprocessing tokens").

**Teil 2 – Definition.** Darf die Parameterliste leer sein?

```
#define ONE() 1              (Zeile 1)
const i32 A = ONE();         (Zeile 2)
```

- **A:** Ja. Kein Fehler; `ONE` hat null Parameter und wird mit null Argumenten aufgerufen.
- **B:** Nein. Fehler auf Zeile 1.

**Empfehlung:** A. Die Regel "genau so viele Argumente wie Parameter" passt ohne Ausnahme. **C++:** wie A.

**Antwort (26.12.2026):** A für beide Teile (Wortlaut: "S23 A"; der Bauende hat danach geschrieben, dass er das als A
für beide Teile versteht, und der Besitzer hat nicht widersprochen).

*Folgerung des Bauenden:* Gezählt wird, was im Aufruf steht, wie bei S28 Teil 2. Mit `#define EMPTY` ist `ID(EMPTY)` also
kein Fehler, auch nicht im Ersatztext eines Makros. Offen ist nur, was gilt, wenn ein Argument dort erst durch das Einsetzen
eines Parameters leer wird (S42).

### S24 – Prüfen die späteren Stufen weiter, wenn eine frühere einen Fehler findet?

Der Compiler prüft in der Reihenfolge Lexer, Präprozessor, Parser, Analyzer. Kein Dokument sagt, ob der Präprozessor
nach einem Fehler des Lexers noch läuft. In der Java-Version gibt es dazu keine Frage.

```
const i32 a = 100_;      (Zeile 1)   Fehler des Lexers
#ifdef                   (Zeile 2)   Fehler des Präprozessors
#endif                   (Zeile 3)
const i32 ok = 1;        (Zeile 4)
const i32 b = ;          (Zeile 5)   Fehler des Parsers
```

- **A:** Fehler auf Zeile 1, 2 und 5. Lexer, Präprozessor und Parser laufen immer.
- **B:** Fehler auf Zeile 1 und 2. Der Präprozessor läuft immer, der Parser nur, wenn es bis dahin keinen Fehler gab.
- **C:** Fehler nur auf Zeile 1. Nach der ersten Stufe mit einem Fehler ist Schluss.

Der Analyzer ist hier nicht gemeint; ob er nach einem Fehler des Parsers läuft, ist eine eigene, spätere Frage.
**Empfehlung:** A. Man sieht alle Fehler auf einmal, und die Optionen von S12 und S14 setzen es schon voraus. Nachteil:
Ein Fehler des Lexers kann Folgefehler ergeben. In `#define X 100_` bleibt `X` ohne Ersatztext, und jede Benutzung von
`X` kann einen weiteren Fehler ergeben.
**C++:** GCC und Clang melden Fehler aller Stufen zusammen (Kenntnisstand, nicht ausgeführt).

**Antwort (26.12.2026):** A (Wortlaut: "S24 A").

*Hinweis:* In der Fassung, die dem Besitzer vorlag, fehlte die Zeile `const i32 ok = 1;`. Der Lexer liefert für `100_` kein
Token; der Parser meldet deshalb schon in Zeile 1 einen Fehler und nach der Regel aus L2 keinen weiteren, bis er ein `;`
oder `}` gelesen hat, das er nicht übersprungen hat. Ohne diese Zeile hätte er den Fehler in der letzten Zeile also nicht
gemeldet. Was A bedeutet, ist in beiden Fassungen dasselbe: Alle drei Stufen laufen.

*Folgerung des Bauenden:* Für eine Datei mit ungültigem UTF-8 gilt weiter S3: genau ein Fehler, und keine weitere Stufe
prüft sie.

### S25 – Wird ein Makro in seinem eigenen Argument ersetzt?

Spec 16.4: "A macro is not replaced again inside its own replacement." Ein Argument steht nach dem Einsetzen in der
Ersetzung.

```
#define SQUARE(x) ((x) * (x))         (Zeile 1)
const i32 A = SQUARE(SQUARE(2));      (Zeile 2)
```

- **A:** Kein Fehler, `A` ist 16. Das Argument wird ersetzt, bevor es eingesetzt wird.
- **B:** Fehler auf Zeile 2. Das innere `SQUARE` bleibt stehen, und eine Funktion `SQUARE` gibt es nicht.

**Empfehlung:** A. So liest man den Aufruf, und der Satz der Spec verhindert weiterhin eine Ersetzung ohne Ende.
**C++:** wie A ([cpp.subst]: Argumente sind "completely macro replaced before being substituted").

**Antwort (26.12.2026):** A (Wortlaut: "S25 A").

### S26 – Wann werden Makros im Ersatztext ersetzt?

Spec 16.4: "A `#define` is valid from its line to the end of the file." Das `B` in Zeile 1 steht vor der Definition von
`B`.

```
#define A B                (Zeile 1)
#define B 1                (Zeile 2)
const i32 X = A;           (Zeile 3)
```

- **A:** Kein Fehler, `X` ist 1. Ersetzt wird dort, wo `A` benutzt wird, mit den Makros, die dort gelten.
- **B:** Fehler auf Zeile 3. Der Ersatztext wird in Zeile 1 festgelegt; `B` ist dort noch kein Makro und bleibt stehen.

Dieselbe Antwort gilt, wenn `B` zwischen `#define A B` und der Benutzung mit `#undef` und `#define` einen anderen Wert
bekommt: Unter A gilt der neue, unter B der alte.
**Empfehlung:** A. Die Reihenfolge der `#define`-Zeilen ist dann gleichgültig. **C++:** wie A ([cpp.rescan]).

**Antwort (26.12.2026):** A (Wortlaut: "S26 A").

### S27 – Zählt ein Leerzeichen zwischen dem Makro-Namen und `(`?

Spec 2.1 sagt, dass Leerraum außer dem Trennen von Tokens keine Bedeutung hat. Dann wäre `NEG (` dasselbe wie `NEG(`. PR
#14 enthält ein Beispiel, das A entspricht, aber keine Regel.

```
#define NEG (-1)           (Zeile 1)
const i32 A = NEG;         (Zeile 2)
```

- **A:** Kein Fehler, `A` ist -1. Eine Parameterliste beginnt nur, wenn `(` direkt hinter dem Namen steht.
- **B:** Fehler auf Zeile 1. `(` beginnt immer eine Parameterliste, und `-1` ist kein Name.

Bei der Benutzung (`SQUARE (2)`) ist Leerraum unter beiden Optionen erlaubt.
**Empfehlung:** A. Ersatztext in Klammern ist üblich. **C++:** wie A ([cpp.pre]: "a ( character not immediately preceded
by whitespace").

**Antwort (26.12.2026):** A (Wortlaut: "S27 A").

*Folgerung des Bauenden:* Ein Kommentar zwischen dem Namen und `(` zählt wie ein Leerzeichen (Spec 2.1).

### S28 – Welche Kommas trennen die Argumente eines Makros?

Spec 16.4: "A macro with parameters needs exactly as many arguments as it has parameters." Welches `,` in einem Aufruf
zwei Argumente trennt, sagt die Spec nicht. In der Java-Version gibt es dazu keine Frage.

**Teil 1 – Kommas innerhalb weiterer Klammern.**

```
#define FIRST(a, b) a                (Zeile 1)
fn f() {                             (Zeile 2)
  i32 p = FIRST(g(1, 2), 3);         (Zeile 3)
  i32[] q = FIRST({1, 2}, 3);        (Zeile 4)
  i32 r = FIRST(h<i32, i64>(1), 3);  (Zeile 5)
}
```

- **A:** Fehler auf Zeile 5. Ein `,` trennt nicht, wenn es innerhalb des Aufrufs in einem weiteren Paar `( )`, `[ ]`
  oder `{ }` steht.
- **B:** Fehler auf Zeile 4 und 5. Ein `,` trennt nur dann nicht, wenn es innerhalb des Aufrufs in einem weiteren Paar
  `( )` steht.
- **C:** Fehler auf Zeile 3, 4 und 5. Jedes `,` trennt.

Spitze Klammern zählen unter keiner Option, weil `<` auch "kleiner" heißen kann.
**Empfehlung:** A. Ein Array-Literal darf dann direkt im Aufruf stehen. **C++:** wie B ([cpp.replace.general]: "between
matching inner parentheses do not separate arguments").

**Teil 2 – Kommas aus einem Makro.**

```
#define FIRST(a, b) a                (Zeile 1)
#define PAIR 1, 2                    (Zeile 2)
const i32 X = FIRST(PAIR);           (Zeile 3)
```

- **A:** Fehler auf Zeile 3. Gezählt wird, was im Aufruf steht: ein Argument.
- **B:** Kein Fehler, `X` ist 1. Gezählt wird nach dem Ersetzen von `PAIR`.

**Empfehlung:** A. Man sieht am Aufruf, wie viele Argumente er hat. **C++:** wie A.

**Rückfragen (26.12.2026):** "S28 Die antwort zur frage ist wahrscheinlich missverständlich formuliert und somit unklar.
Deutlicher definieren." und "Genau diese Formulierung ist mir unklar: "Kommas innerhalb von ( ), [ ] und { } teilen
nicht." man kann es auch so lesen mit punkt anstatt komma. Also was genau ist gemeint". Der Bauende hat danach erklärt,
dass das Zeichen `,` zwischen zwei Argumenten gemeint ist, und zu beiden Teilen gesagt, welche Option C/C++ entspricht
(Teil 1 B, Teil 2 A).

**Antwort (26.12.2026):** Teil 1 B, Teil 2 A (Wortlaut: "mache es wie in c/c++").

*Folgerung des Bauenden:* Steht der Aufruf im Ersatztext eines Makros, zählen die `,`, die dort nach dem Einsetzen der
Argumente stehen, wie in C/C++. Mit `FIRST` und `PAIR` aus Teil 2 und `#define PASS(x) FIRST(x)` wird `PASS(PAIR)` zu
`FIRST(1, 2)` und dann zu `1`.

*Hinweis:* Vor der Antwort stand im Chat, dass unter B eine zusätzliche runde Klammer hilft. Für Zeile 5 stimmt das. Für
ein Array-Literal stimmt es nicht: Nach Spec 8 steht es nur direkt hinter `=` oder nach `new`, also nicht allein in `( )`. Ein
Array-Literal mit mehreren Elementen lässt sich unter B über ein Makro übergeben: `#define LIST {1, 2}` und `FIRST(LIST,
3)`.

### S29 – Was gilt für ein Makro mit Parametern ohne `(` dahinter?

Spec 16.4: "A macro with parameters needs exactly as many arguments as it has parameters." Ob das auch gilt, wenn hinter dem
Namen kein `(` steht, sagt sie nicht.

```
#define SQUARE(x) ((x) * (x))     (Zeile 1)
const i32 SQUARE = 5;             (Zeile 2)
#define S SQUARE                  (Zeile 3)
const i32 B = S(2);               (Zeile 4)
```

**Teil 1 – Zeile 2.**
- **A:** Fehler. Hinter dem Namen eines Makros mit Parametern muss immer ein `(` stehen. Woher das `(` kommen darf, sagt
  Teil 2.
- **B:** Kein Fehler. Ohne `(` ist `SQUARE` ein gewöhnlicher Name.

**Teil 2 – Zeile 4.** Der Ersatztext von `S` endet mit `SQUARE`, das `(` steht erst dahinter im Code.
- **A:** Kein Fehler, `B` ist 4. Das `(` darf von dort kommen.
- **B:** Fehler. Der Aufruf muss ganz im selben Text stehen.

Die Antwort zu Teil 2 gilt auch, wenn nur das `)` erst hinter dem Makro steht und wenn der Name ein Argument ist: Mit
`#define CALL(f, a) f(a)` ist `CALL(SQUARE, 2)` unter A 4 und unter B ein Fehler.
**Empfehlung:** Teil 1 A, ein vergessenes `(` fällt dann sofort auf. Teil 2 A, ein Makro darf dann einen anderen Namen
bekommen. **C++:** Teil 1 wie B, Teil 2 wie A.

### S30 – Was gilt für eine Direktive mitten in einem Makro-Aufruf und für einen Aufruf ohne `)`?

Spec 16.4: "A macro with parameters needs exactly as many arguments as it has parameters." Spec 16.1: "A directive is the
first token on its line". Zu einer Direktive zwischen den Argumenten und zu einem fehlenden `)` sagt die Spec nichts.

```
#define ADD(a, b) ((a) + (b))     (Zeile 1)
const i32 X = ADD(1,              (Zeile 2)
#define K 2                       (Zeile 3)
  2);                             (Zeile 4)
const i32 Y = ADD(1               (Zeile 5)
const i32 Z = 3;                  (Zeile 6, letzte Zeile)
```

Die Optionen nennen nur die Fehler des Präprozessors. Was der Parser an der Stelle eines fehlerhaften Aufrufs liest, fragt
S41.

**Teil 1 – Zeile 3.**
- **A:** Fehler auf Zeile 3. Die Direktive wirkt nicht; der Aufruf geht in Zeile 4 weiter.
- **B:** Kein Fehler. Die Direktive wirkt, und `X` ist 3.

**Teil 2 – fehlendes `)`.**
- **A:** Fehler auf Zeile 5, wo der Aufruf beginnt.
- **B:** Fehler auf Zeile 6, wo das letzte Token der Datei steht.

**Teil 3 – beides zusammen.** `LOGGING` ist definiert, `ADD` wie oben:

```
#ifdef LOGGING                    (Zeile 1)
const i32 W = ADD(1;              (Zeile 2)
#endif                            (Zeile 3, letzte Zeile)
```

- **A:** Fehler nur auf der Zeile, die Teil 2 festlegt: Zeile 2 bei Teil 2 A, Zeile 3 bei Teil 2 B. Fehlt das `)`, gelten
  die Direktiven dahinter wie sonst.
- **B:** Dazu Fehler auf Zeile 1 und Zeile 3. `#endif` steht mitten im Aufruf und ist wie bei Teil 1 A ein Fehler; das
  `#ifdef` bleibt offen.

**Teil 4 – ein ganzer Block im Aufruf.** `ADD` wie oben:

```
const i32 V = ADD(1,              (Zeile 1)
#ifdef LOGGING                    (Zeile 2)
  2                               (Zeile 3)
#endif                            (Zeile 4)
  );                              (Zeile 5)
```

- **A:** Fehler auf Zeile 2 und Zeile 4. Beide Direktiven wirken nicht; der Aufruf ist `ADD(1, 2)`.
- **B:** Fehler auf Zeile 2 und dazu ein Fehler, weil das zweite Argument leer ist (seine Zeile legt S31 Teil 4 fest). Das
  `#ifdef` öffnet einen Block, der wie bei S22 ganz wegfällt.

Teil 3 und Teil 4 sind nur wichtig, wenn Teil 1 mit A beantwortet wird.
**Empfehlung:** Teil 1 A, weil sonst unklar ist, ob das Makro vor oder nach der Direktive gilt. Teil 2 A, wie bei einem
nie geschlossenen `#ifdef`. Teil 3 A, ein vergessenes `)` ergibt dann genau einen Fehler.
Teil 4 A, für jede Direktive im Aufruf gilt dann dieselbe Regel.
**C++:** Teil 1 wie A ([cpp.replace.general]: "the program is ill-formed"). Teil 2 bis 4: Fehler, die Zeilen legt der
Standard nicht fest.

### S31 – Auf welcher Zeile steht ein Fehler, wenn mehrere Zeilen beteiligt sind?

Spec 16.4: "An error inside replaced tokens points to where the macro is used and where it is defined." PR #14 (20.1):
"on the line where the macro is used and also names the line where the macro is defined".

```
#define ID(x) x              (Zeile 1)
#define BAD ID(1, 2)         (Zeile 2)
const i32 A = BAD;           (Zeile 3)
const i32 B = ID(            (Zeile 4)
  missing);                  (Zeile 5)
#switch-start Target         (Zeile 6)
#case( \                     (Zeile 7)
  windoze)                   (Zeile 8)
#switch-end                  (Zeile 9)
```

`missing` ist nicht deklariert.

- **Teil 1 – Makro in einem Makro** (`ID` hat ein Argument zu viel): **A:** Zeile 3, wo der Code das äußere Makro
  benutzt. **B:** Zeile 2, wo `ID` steht.
- **Teil 2 – Fehler in einem Argument:** **A:** Zeile 4, wo das Makro steht. **B:** Zeile 5, wo `missing` steht.
- **Teil 3 – fortgesetzte Direktive:** **A:** Zeile 7, wo die Direktive beginnt. **B:** Zeile 8, wo `windoze` steht.
  Fehlt etwas, z.B. der Name hinter `#ifdef \`, gilt unter B die letzte Zeile der Direktive.
  Unter jeder Option gilt: Ein doppelt definiertes Makro ist ein Fehler auf der Zeile des zweiten `#define`, ein nicht
  geschlossener Block einer auf der Zeile der Direktive, die ihn öffnet (Test-README, L2). Ein
  Direktivenname in einer fortgesetzten Zeile ist, soweit er ein Fehler ist, einer auf der Zeile, auf der er steht. Ob er am
  Anfang der Zeile einer ist, fragt S38; mitten in der Zeile ist er immer einer (L9, Punkt 2). Für ein richtig
  geschriebenes `#error` über mehrere Zeilen gilt S48.
- **Teil 4 – falsche Zahl von Argumenten oder leeres Argument (S23) in einem Aufruf über mehrere Zeilen,** z.B. `ID(1,` in
  einer Zeile und `2)` in der nächsten: **A:** die Zeile, auf der der Aufruf beginnt. **B:** die Zeile, auf der das
  erste überzählige Argument beginnt; bei einem leeren Argument die Zeile des `,` oder `)` dahinter; fehlt ein Argument, die
  Zeile des `)`.

**Empfehlung:** Teil 1 A (die Meldung nennt Zeile 2 zusätzlich), Teil 2 B, Teil 3 B, Teil 4 A, weil die falsche Zahl den
ganzen Aufruf betrifft. Zu Teil 2 und 3: Bei S2 hat der Besitzer ebenfalls die Zeile gewählt, auf der der Fehler steht.
**C++:** Der Standard legt keine Zeilen fest.

### S32 – Welche Namen dürfen Makros und ihre Parameter haben?

Spec 16.4 nennt ein Makro "a name replaced by tokens". Spec 16.2 sagt über `Target` und `Arch`: "they cannot be defined or
undefined". Ob ein Schlüsselwort ein solcher Name ist und was für Parameter gilt, sagt die Spec nicht.

```
#define if 1                 (Zeile 1)
#define F(a, a) a            (Zeile 2)
#define G(Target) Target     (Zeile 3)
const i32 Target = 1;        (Zeile 4)
```

**Teil 1 – Schlüsselwörter (Zeile 1).** Dieselbe Antwort gilt für Parameter und für `#undef`, `#ifdef` und `#ifndef`.
- **A:** Fehler auf Zeile 1. Makros und Parameter heißen wie Variablen, also nie wie ein Schlüsselwort.
- **B:** Kein Fehler. Das Makro ersetzt das Schlüsselwort.

**Teil 2 – derselbe Parametername zweimal (Zeile 2).**
- **A:** Fehler auf Zeile 2.
- **B:** Kein Fehler. Es gilt der letzte Parameter dieses Namens.

**Teil 3 – `Target` und `Arch` (Zeile 3 und 4).**
- **A:** Fehler auf Zeile 3. Ein Parameter darf nicht so heißen; außerhalb von Direktiven sind es gewöhnliche Namen.
- **B:** Kein Fehler. Verboten sind beide Namen nur direkt hinter `#define`, `#undef`, `#ifdef` und `#ifndef` (Spec 16.2;
  F35 Teil b und L9).
- **C:** Fehler auf Zeile 3 und 4. Beide Namen sind überall reserviert.

**Empfehlung:** A für alle drei Teile. Der Code bedeutet dann, was dort steht, und eine Klasse darf `Target` heißen.
**C++:** Schlüsselwörter und doppelte Parameter sind verboten ([cpp.replace.general]); Clang warnt bei Schlüsselwörtern
nur.

### S33 – Was ergibt ein Makro ohne Ersatztext im Code?

Spec 16.4 nennt `#define LOGGING` "a switch for #ifdef".

```
#define PUBLIC               (Zeile 1)
PUBLIC const i32 A = 1;      (Zeile 2)
```

- **A:** Kein Fehler. `PUBLIC` wird durch nichts ersetzt.
- **B:** Fehler auf Zeile 2. Ein solcher Name dient nur `#ifdef` und `#ifndef`.

**Empfehlung:** A. Es ist dieselbe Regel wie für jedes Makro, nur mit null Tokens. **C++:** wie A.

**Rückfrage (26.12.2026):** "S33 Wie ist das in c/c++?" Antwort des Bauenden: wie A, mit einem Beispiel (`#define
EXPORT` ohne Ersatztext).

**Antwort (26.12.2026):** A (Wortlaut: "mache es wie in c/c++"). *Folgerung des Bauenden:* Der Satz stand direkt hinter
einer Erklärung zu S28; der Bauende bezieht ihn auch auf S33, weil der Besitzer dort nach C/C++ gefragt hatte. Der Bauende
hat das danach zweimal im Chat geschrieben, und der Besitzer hat nicht widersprochen.

### S34 – Welche Fehler werden in einem weggelassenen Zweig gemeldet?

Spec 16.4: "Dropped branches only need to consist of valid tokens. Names and types are not checked there." `OFF` ist
nicht definiert:

```
#ifdef OFF                   (Zeile 1)
const f64 BIG = 1e999;       (Zeile 2)
#ifdef                       (Zeile 3)
#endif                       (Zeile 4)
#define Target 1             (Zeile 5)
#endif                       (Zeile 6)
```

**Teil 1 – Zeile 2.** Spec 2.5 nennt `1e999` einen Fehler, weil die Zahl zu groß ist; die Tests melden ihn erst im
Parser. Dasselbe gilt für `u8"\uD83D"`.
- **A:** Kein Fehler. Der Wert eines Literals wird nur in Code geprüft, der übrig bleibt.
- **B:** Fehler auf Zeile 2.

**Teil 2 – Zeile 3 und 5.**
- **A:** Kein Fehler. In einem weggelassenen Zweig zählt nur, welche Blöcke geöffnet und geschlossen werden.
- **B:** Fehler auf Zeile 3 und Zeile 5. Direktiven werden überall geprüft; nur wirken sie dort nicht. Das ist mehr, als der
  zitierte Satz verlangt.

Gemeint sind nur Direktiven innerhalb des Zweigs. `#else`, `#endif`, `#case`, `#default` und `#switch-end` des Blocks, zu
dem der Zweig gehört, stehen nicht in ihm und werden immer geprüft. In einem Block, der nach S22 ganz wegfällt, gilt für
`#else`, `#case` und `#default` dieselbe Antwort wie zu Teil 2, z.B. für `#case(windoze)` hinter `#switch-start Colour`.
Das `#endif` oder `#switch-end`, das ihn schließt, wird immer geprüft: Nach der Antwort auf S21 ist `#endif A` hinter
`#ifndef A B` ein Fehler. (Für `#switch-end` ist das eine Folgerung des Bauenden.)

Ein unbekannter Direktivenname wie `#foo` ist unter jeder Option auch dort ein Fehler (Spec 2.10).
**Empfehlung:** A für beide Teile. Was wegfällt, wird nicht geprüft. **C++:** wie A ([cpp.cond]: "directives are
processed only through the directive name").

### S35 – Ist `#undef` eines unbekannten Namens ein Fehler?

Spec 16.4: "Defining a name that is already defined is an error; `#undef NAME` removes it first." Was gilt, wenn der Name
nicht definiert ist, sagt sie nicht.

```
#undef X                     (Zeile 1)
#define X 1                  (Zeile 2)
```

- **A:** Kein Fehler. `#undef` stellt nur sicher, dass `X` danach nicht definiert ist.
- **B:** Fehler auf Zeile 1. Es gibt nichts zu entfernen.

**Empfehlung:** A. Eine Datei kann damit vor einem `#define` sicher aufräumen. **C++:** wie A ([cpp.scope]: "It is
ignored").

### S36 – Werden Makros in `#switch-start` und `#case` ersetzt?

Spec 16.3: "An unknown name or value and the same value twice are errors." Ob ein Makro dort vorher ersetzt wird, sagt sie
nicht.

```
#define T Target             (Zeile 1)
#switch-start T              (Zeile 2)
#switch-end                  (Zeile 3)
#define win 5                (Zeile 4)
#switch-start Target         (Zeile 5)
#case(win)                   (Zeile 6)
#switch-end                  (Zeile 7)
```

- **A:** Fehler auf Zeile 2. In Direktivenzeilen wird nichts ersetzt; `T` ist nicht `Target`. Zeile 6 ist richtig.
- **B:** Fehler auf Zeile 6. Es wird ersetzt: Zeile 2 ist richtig, und Zeile 6 heißt `#case(5)`.

**Empfehlung:** A. Welcher Zweig gilt, sieht man dann an der Zeile selbst. **C++:** wie A, außer wo es anders dasteht,
z.B. bei `#if` ([cpp.pre]).

### S37 – Darf ein Import aus einem Makro kommen?

Nach der Antwort auf S7 ist `<…>` hinter `import` und `from` Text. Der Lexer erkennt das, bevor Makros ersetzt werden.

```
#define P <a.ipp>            (Zeile 1)
#define I import             (Zeile 2)
import P;                    (Zeile 3)
import "b.ipp";              (Zeile 4)
I "c.ipp";                   (Zeile 5)
```

Alle drei Module gibt es.

- **A:** Fehler auf Zeile 3. Ein Pfad mit `<…>` muss direkt hinter einem geschriebenen `import` oder `from` stehen, also ohne
  ein Token dazwischen, auch ohne den Namen eines leeren Makros; auch `I <c.ipp>;` ist ein Fehler. Zeile 5 ist richtig. (Was
  gilt, wenn eine Direktive oder etwas dazwischen steht, das der Lexer als Fehler meldet, fragt S43.)
- **B:** Kein Fehler. Beides darf aus einem Makro kommen. Ein Pfad wie `<geometry/3D.ipp>` ginge in Zeile 1 trotzdem
  nicht, weil der Lexer `3D` dort als falsche Zahl meldet.
- **C:** Fehler auf Zeile 3 und 5. Ein Import steht immer ganz im Text.

**Empfehlung:** A. Sie folgt aus S7 und braucht für Zeile 5 keine Ausnahme von der Makro-Ersetzung.
**C++:** anders als alle drei: Der Dateiname darf aus einem Makro kommen, das Wort `import` nicht ([cpp.import],
[cpp.pre]).

### S38 – Was bedeutet ein Direktivenname am Anfang einer fortgesetzten Zeile?

Nach F35 Teil a (Wortlaut bei L6) setzt die nächste Zeile hinter einem `\` am Zeilenende die Direktive fort. Zeile 2 im
Beispiel gehört also zu `#define`. Offen ist, was `#undef` dort bedeutet. Mitten in der Zeile (`+ 2 #undef A`) ist ein
Direktivenname immer ein Fehler (L9, Punkt 2).

```
#define A 1 \                (Zeile 1)
#undef A                     (Zeile 2)
```

- **A:** Fehler auf Zeile 2. Die Zeile gehört zu `#define`, und eine Direktive darf nicht in einer anderen stehen. Das
  `#undef` wirkt nicht. Ein `#ifdef` dort öffnet also keinen Block, und ein `#endif` dahinter steht allein. Ob
  `#define A 1` trotzdem gilt, legt S40 Teil 5 fest.
- **B:** Kein Fehler. `#undef A` gehört zum Ersatztext von `A`; `A` bleibt definiert.

**Empfehlung:** A. Ein versehentliches `\` fällt dann sofort auf, und ein Direktivenname steht nie im Ersatztext.
**C++:** wie B; die Zeilen werden verbunden.

### S39 – Randformen von `#switch-start` (F220)

F220 steht in PR #14 mit drei Teilen, ohne Antwort; empfohlen ist dort jeweils A. F220 Teil 3 hat nur die Optionen A und B
und nennt keine Fehlerzeilen. Die Zeilen, das dritte Beispiel und Option C von Teil 3 sind hier ergänzt.

**Teil 1 – Verschachtelung.**

```
#switch-start Target         (Zeile 1)
#case(win)                   (Zeile 2)
#switch-start Arch           (Zeile 3)
#case(x86_64)                (Zeile 4)
#switch-end                  (Zeile 5)
#switch-end                  (Zeile 6)
```

- **A:** Erlaubt. `#case`, `#default` und `#switch-end` gehören zum innersten offenen `#switch-start`. **B:** Fehler auf
  Zeile 3.

**Teil 2 – Tokens vor dem ersten `#case` oder `#default`.**

```
#switch-start Target         (Zeile 1)
const i32 A = 1;             (Zeile 2)
const i32 B = 2;             (Zeile 3)
#case(win)                   (Zeile 4)
#switch-end                  (Zeile 5)
```

- **A:** Ein Fehler, auf Zeile 2. **B:** Kein Fehler; beide Zeilen fallen weg. **C:** Kein Fehler; beide Zeilen gelten
  für jedes Ziel.

**Teil 3 – `#ifdef` über `#case`, `#default` oder `#switch-end` hinweg.** `LOGGING` ist definiert.

```
#switch-start Target         (Zeile 1)
#case(win)                   (Zeile 2)
#ifdef LOGGING               (Zeile 3)
#case(unix)                  (Zeile 4)
#endif                       (Zeile 5)
#switch-end                  (Zeile 6)
```

Der zweite Fall ist ein `#ifdef`, das vor `#switch-start` beginnt:

```
#ifdef LOGGING               (Zeile 1)
#switch-start Target         (Zeile 2)
#case(win)                   (Zeile 3)
#endif                       (Zeile 4)
#switch-end                  (Zeile 5)
```

Der dritte Fall ist ein `#ifdef`, das erst hinter `#switch-end` schließt:

```
#switch-start Target         (Zeile 1)
#case(win)                   (Zeile 2)
#ifdef LOGGING               (Zeile 3)
#switch-end                  (Zeile 4)
#endif                       (Zeile 5)
```

- **A:** Fehler auf Zeile 4, in allen drei Beispielen. Dort ist noch ein anderer Block offen. Die Direktive wirkt nicht; im
  zweiten und dritten Beispiel bleibt deshalb der Block aus Zeile 1 offen, und auch Zeile 1 ist ein Fehler.
- **B:** Erlaubt. Beide Schachtelungen sind unabhängig.
- **C:** Im ersten und dritten Beispiel Fehler auf Zeile 3 (nicht geschlossen) und Zeile 5 (steht allein), im zweiten auf
  Zeile 2 (nicht geschlossen) und Zeile 5 (steht allein). Eine Direktive, die zum äußeren Block gehört, beendet den inneren.

Dieselbe Antwort gilt für `#ifndef`, für `#default` statt `#case` und für `#else` statt `#endif`.

**Empfehlung:** A für alle drei Teile. Blöcke stehen dann immer sauber ineinander.
**C++:** kein `#switch`; `#if`-Blöcke müssen sauber geschachtelt sein.

### S40 – Was bewirkt eine fehlerhafte Direktive, wenn S22 nicht gilt?

Die Antwort auf S22 betrifft nur ein fehlerhaftes `#ifdef`, `#ifndef` oder `#switch-start` am Anfang seiner Zeile. In der
Java-Version gibt es dazu keine Frage. Nicht gefragt ist nach `#else`, `#case`, `#default`, `#endif` und `#switch-end` ohne
passenden offenen Block: Sie sind nur ein Fehler, und der Code dahinter gilt weiter; das verlangen `conditionals.ipp` und
`switch.ipp`.

```
#ifdef OFF           (Zeile 1)
#else                (Zeile 2)
#else                (Zeile 3)
#error "a"           (Zeile 4)
#endif               (Zeile 5)
#define N 1          (Zeile 6)
#define N 1 +        (Zeile 7)
const i32 X = N;     (Zeile 8)
```

`OFF` ist nicht definiert. Zeile 3 (zweites `#else`) und Zeile 7 (`N` ist schon definiert) sind unter jeder Option
Fehler.

**Teil 1 – der Zweig hinter dem zweiten `#else`.** Dieselbe Antwort gilt für den Zweig hinter einem fehlerhaften `#case`
und hinter einem zweiten `#default` in einem offenen `#switch-start`. Ist eine Direktive nur wegen der Schachtelung ein
Fehler (S39 Teil 3), gilt nicht dieser Teil, sondern die Antwort auf S39.
- **A:** Kein weiterer Fehler. Der Zweig fällt weg.
- **B:** Auch Zeile 4 ist ein Fehler. Der Text dahinter gehört zum Zweig davor, als stünde die fehlerhafte Direktive nicht
  da. Gibt es davor keinen Zweig, z.B. bei einem fehlerhaften ersten `#case`, gilt für den Text S39 Teil 2.

**Teil 2 – die zweite Definition.**
- **A:** Kein weiterer Fehler. Die erste Definition bleibt, `X` ist 1.
- **B:** Auch Zeile 8 ist ein Fehler. Die zweite Definition gilt, und hinter `+` fehlt ein Operand.

**Teil 3 – `#default` hinter einem fehlerhaften `#case`.**

```
#switch-start Target         (Zeile 1)
#case(windoze)               (Zeile 2)
#default                     (Zeile 3)
#error "unsupported target"  (Zeile 4)
#switch-end                  (Zeile 5)
```

- **A:** Fehler nur auf Zeile 2. Ist ein `#case` fehlerhaft und passt kein anderes, fällt auch `#default` weg.
- **B:** Fehler auf Zeile 2 und 4. Kein `#case` passt, also gilt `#default`.

**Teil 4 – `#else`, `#default`, `#endif` und `#switch-end` mit Text dahinter (S21).** `OFF` ist nicht definiert:

```
#ifdef OFF           (Zeile 1)
#else A              (Zeile 2)
#error "a"           (Zeile 3)
#endif A             (Zeile 4)
```

- **A:** Fehler auf Zeile 2 und 4. `#endif A` schließt den Block trotzdem; der Zweig hinter `#else A` fällt weg.
- **B:** Fehler auf Zeile 2, 3 und 4. Beide Direktiven wirken, als stünde das `A` nicht da.
- **C:** Fehler auf Zeile 1, 2 und 4. Keine von beiden wirkt; der Block bleibt offen. Zusammen mit S34 Teil 2 A widerspricht
  das der Antwort auf S21: In deren Beispiel wäre Zeile 6 dann kein Fehler.

**Teil 5 – `#undef` und `#define` mit falscher Form.** Dieselbe Antwort gilt für beide mitten in der Zeile. Sie gilt auch
für ein `#define` oder `#undef`, in dem ein weiterer Direktivenname steht, mitten in der Zeile (`#define X 1 #undef A`) oder,
wenn S38 mit A beantwortet wird, am Anfang einer fortgesetzten Zeile.

```
#define A 1          (Zeile 1)
#undef A B           (Zeile 2)
#define A 2          (Zeile 3)
#define F(x 1        (Zeile 4)
#ifdef F             (Zeile 5)
#error "b"           (Zeile 6)
#endif               (Zeile 7)
```

- **A:** Fehler auf Zeile 2, 3 und 4. Eine solche Direktive wirkt nicht.
- **B:** Fehler auf Zeile 2, 4 und 6. Sie wirkt, soweit ihr Name lesbar ist.

**Teil 6 – Direktiven für Blöcke mitten in der Zeile.** `A` ist definiert. Im ersten Beispiel ist Zeile 1 unter jeder
Option ein Fehler, im zweiten Zeile 2:

```
const i32 C = 1; #ifdef A      (Zeile 1)
#endif                         (Zeile 2)
```

```
#ifdef A                       (Zeile 1)
const i32 D = 1; #endif        (Zeile 2)
```

- **A:** Kein weiterer Fehler. Das `#ifdef` öffnet einen Block, der wie bei S22 ganz wegfällt, und das `#endif` schließt
  den Block.
- **B:** In beiden Beispielen Fehler auf Zeile 1 und 2. Das `#ifdef` öffnet keinen Block, und das `#endif` schließt keinen.

Dieselbe Antwort gilt für `#ifndef` und `#switch-start` (wie `#ifdef`) und für `#switch-end` (wie `#endif`). Für `#else`,
`#case` und `#default` heißt A: Der Zweig dahinter fällt weg. B heißt: Sie wirken nicht.

**Empfehlung:** A für alle Teile. In Teil 1 bis 4 und 6 ergibt dann jeder Schreibfehler genau einen Fehler, wie bei S22. In
Teil 5 ist A die einfachere Regel; sie kann einen Folgefehler ergeben.

### S41 – Was liest der Parser an der Stelle eines fehlerhaften Makro-Aufrufs?

Nach der Antwort auf S24 läuft der Parser auch nach einem Fehler des Präprozessors. Was er dort liest, wo ein Aufruf mit
falscher Zahl von Argumenten, einem leeren Argument (S23) oder ohne `)` (S30) steht, sagt weder die Spec noch eine Antwort.
Dasselbe gilt für den Namen eines Makros mit Parametern ohne `(` dahinter, wenn S29 Teil 1 mit A beantwortet wird. In der
Java-Version gibt es dazu keine Frage.

**Teil 1 – die Stelle des Aufrufs.**

```
#define ADD(a, b) ((a) + (b))     (Zeile 1)
const i32 X =                     (Zeile 2)
  ADD(1)                          (Zeile 3)
;                                 (Zeile 4)
```

Zeile 3 ist unter jeder Option ein Fehler, weil `ADD` zwei Argumente braucht.

- **A:** Kein weiterer Fehler. Wegen dieses Aufrufs meldet der Parser nichts.
- **B:** Auch Zeile 4 ist ein Fehler. Der Aufruf fällt weg, und vor dem `;` fehlt ein Ausdruck.

**Teil 2 – wie weit ein Aufruf ohne `)` reicht.** `ADD` wie oben:

```
const i32 Y = ADD(1               (Zeile 1)
const i32 Z = 3;                  (Zeile 2)
const i32 V = 4;                  (Zeile 3)
const i32 W = ;                   (Zeile 4)
```

Der Fehler für das fehlende `)` steht auf der Zeile, die S30 Teil 2 festlegt. Die Optionen nennen nur weitere Fehler und
setzen Teil 1 A voraus.
- **A:** Keiner. Der Rest der Datei gehört zum Aufruf, und der Parser liest ihn nicht.
- **B:** Fehler auf Zeile 4. Der Aufruf endet vor dem nächsten `;`, hier dem in Zeile 2, und der Parser liest dort weiter.

**Empfehlung:** Teil 1 A. Ein Schreibfehler ergibt dann genau einen Fehler, wie bei S22. Teil 2 B. Man sieht dann auch die
Fehler dahinter, wie bei S24. **C++:** Der Standard regelt beides nicht.

### S42 – Darf ein Argument im Ersatztext eines Makros durch das Einsetzen leer werden?

Nach S23 ist ein leeres Argument ein Fehler. Gezählt wird, was im Aufruf steht (S28 Teil 2). Steht der Aufruf im Ersatztext
eines Makros, kann ein Argument erst durch das Einsetzen leer werden. Dazu sagen die Spec und die Antworten nichts. In der
Java-Version gibt es dazu keine Frage.

```
#define EMPTY                (Zeile 1)
#define ID(x) x              (Zeile 2)
#define PASS(x) ID(x)        (Zeile 3)
fn start() {                 (Zeile 4)
  stop(PASS(EMPTY));         (Zeile 5)
}                            (Zeile 6)
```

`stop` ist eine Funktion ohne Parameter. `PASS(EMPTY)` hat ein Argument. Nach dem Einsetzen steht im Ersatztext `ID()`.

- **A:** Ein Fehler, wie bei einem geschriebenen `ID()`. Er steht auf der Zeile, die S31 Teil 1 festlegt: Zeile 5, wenn dort
  A gewählt wird, und Zeile 3, wenn dort B gewählt wird.
- **B:** Kein Fehler. Aus Zeile 5 wird `stop();`.

**Empfehlung:** A. Für `ID()` gilt dann überall dieselbe Regel. **C++:** wie B, weil dort jedes Argument leer sein darf.

S43 bis S48 sind offen. S43 bis S45 betreffen den Lexer, S46 bis S48 den Präprozessor. S43 bis S45, S47 und S48 sind am
26.12.2026 beim Bau und bei der Prüfung von Aufgabe M2.1 aufgefallen; S46 liegt dem Besitzer seit dem 26.12.2026 im Chat vor.
In der Java-Version gibt es dazu im Stand `fe3eea1` keine eigene Frage; S43 und S45 gehören dort zu F206 Teil 2.

### S43 – Was darf zwischen `import` oder `from` und einem Pfad `<…>` stehen?

Nach der Antwort auf S7 ist alles zwischen `<` und `>` Text. Der Lexer erkennt einen solchen Pfad daran, dass vor dem `<` ein
`import` oder `from` steht. Leerraum und Kommentare dazwischen sind erlaubt (Spec 2.1). Was für anderes gilt, sagt weder die Spec
noch die Antwort. Die Datei `geometry/3D.ipp` gibt es.

**Teil 1 – eine Direktive am Anfang ihrer Zeile.**

```
import                       (Zeile 1)
#define X 1                  (Zeile 2)
<geometry/3D.ipp> as geo;    (Zeile 3)
```

- **A:** Kein Fehler. Die Direktive ändert nichts; hinter ihr beginnt das `<` den Pfad.
- **B:** Fehler auf Zeile 3. Ein Pfad `<…>` steht immer ohne Direktive dazwischen hinter `import` oder `from`. Hier ist das `<` der
  Operator und `3D` eine falsche Zahl.

Dieselbe Antwort gilt, wenn hinter `import` ein Block mit `#ifdef`, `#ifndef` oder `#switch-start` beginnt, für jeden seiner
Zweige, der mit einem `<` anfängt. Unter A beginnt dieses `<` einen Pfad, gleich was in den anderen Zweigen steht. Unter B ist es
der Operator: Im verwendeten Zweig ist der Import ein Fehler, in einem weggelassenen gibt es nur einen, wenn dort etwas wie `3D`
steht. Für ein `<` hinter dem Ende eines Blocks gilt Teil 3. Steht das `import` in einem anderen Zweig desselben Blocks als das
`<`, gehören beide unter keiner Option zusammen.

**Teil 2 – etwas, das der Lexer als Fehler meldet.**

```
import 100_                  (Zeile 1)
<geometry/3D.ipp> as geo;    (Zeile 2)
```

Zeile 1 ist unter jeder Option ein Fehler, weil `100_` falsch geschrieben ist.

- **A:** Kein weiterer Fehler. Hinter `100_` beginnt das `<` trotzdem den Pfad.
- **B:** Auch Zeile 2 ist ein Fehler. Das `<` ist der Operator und `3D` eine falsche Zahl.

Dieselbe Antwort gilt für jedes andere falsch geschriebene Literal, ein Zeichen wie `€`, ein `\` und ein `#` ohne Direktivennamen,
das keine Direktive beginnt. Für einen Pfad ohne `>` gilt S17.

**Teil 3 – ein `<` hinter dem Ende eines Blocks.** Dieser Teil ist nur nötig, wenn Teil 1 mit A beantwortet wird.
`OFF` ist nicht definiert. Der Lexer liest die Datei vor dem Präprozessor und weiß das nicht.

```
import                       (Zeile 1)
#ifdef OFF                   (Zeile 2)
"a.ipp"                      (Zeile 3)
#endif                       (Zeile 4)
<geometry/3D.ipp> as geo;    (Zeile 5)
```

- **A:** Kein Fehler. Ein `<` beginnt einen Pfad, wenn es eine Auswahl von Zweigen gibt, bei der als letztes Token `import` oder
  `from` davor steht. Hier ist das so, wenn Zeile 3 wegfällt.
- **B:** Fehler auf Zeile 5. Ein `<` beginnt einen Pfad nur, wenn bei jeder Auswahl von Zweigen `import` oder `from` davor steht.
  Hier ist es der Operator und `3D` eine falsche Zahl.

Eine Auswahl nimmt aus jedem Block, der vor dem `<` endet, genau einen Zweig; fehlt bei `#ifdef` oder `#ifndef` das `#else` oder
bei `#switch-start` das `#default`, kann sie auch keinen nehmen. Aus einem Block, in dem das `<` selbst steht, nimmt sie immer den
Zweig mit dem `<`; die anderen Zweige dieses Blocks zählen nicht. Jeder Block zählt für sich: Ob zwei Blöcke dieselbe Bedingung
haben, beachtet der Lexer unter keiner Option.
**Empfehlung:** A für alle drei Teile. Mit `"…"` statt `<…>` sind die Beispiele von Teil 1 und 3 heute schon richtig, und in Teil 2
ergibt ein Schreibfehler genau einen Fehler.

### S44 – Setzt die Escape-Sequenz `\\` am Zeilenende eines nicht geschlossenen Literals eine Direktive fort?

Nach der Antwort auf S19 setzt ein `\` am Ende eines nicht geschlossenen Zeichen-Literals die Direktive fort. `\\` ist eine
Escape-Sequenz und steht für ein einziges `\` (Spec 2.8). F35 Teil a (Wortlaut bei L6) spricht von einem Backslash "als letztes
Zeichen einer Direktivenzeile". Ob das zweite `\` von `\\` dazu zählt, sagt keine der Stellen.

```
#define X 'a\\       (Zeile 1)
+ 1 \                (Zeile 2)
+ 2                  (Zeile 3)
```

Zeile 1 ist unter jeder Option ein Fehler, weil das Literal nicht geschlossen ist.

- **A:** Kein weiterer Fehler. Das letzte Zeichen der Zeile ist ein `\`; die Direktive geht bis Zeile 3.
- **B:** Auch Zeile 2 ist ein Fehler. Das `\` gehört zu `\\`, und die Direktive endet mit Zeile 1. Das `\` in Zeile 2 setzt also
  keine fort.

Dieselbe Antwort gilt für einen nicht geschlossenen String (`#define X "a\\`). Für einen Import-Pfad ohne `>` gilt sie nur, wenn
S45 mit B beantwortet wird; bei S45 A gibt es dort keine Escape-Sequenzen, und das letzte `\` setzt die Direktive bei jeder
Anzahl fort (Folgerung des Bauenden aus S19).
**Empfehlung:** A. Das ist der Wortlaut von F35 Teil a, und ein vergessenes `'` ergibt wie bei S19 genau einen Fehler.
**C++:** wie A; dort werden die Zeilen verbunden, bevor Literale gelesen werden (Kenntnisstand, nicht ausgeführt).

### S45 – Gibt es in einem Pfad `<…>` Escape-Sequenzen?

Die Antwort auf S7 lautet: "Alles zwischen `<` und `>` ist Text, wie in `"…"`." In `"…"` beginnt ein `\` eine Escape-Sequenz
(Spec 2.8). Ob das auch in `<…>` so ist, sagt sie nicht. Spec 12.3: "folder separators must be `/` (not `\`)". `OFF` ist nicht
definiert, `geometry/point.ipp` und `geometry/line.ipp` gibt es, und `\u006C` steht in `"…"` für den Buchstaben `l`:

```
import <geometry\point.ipp>;          (Zeile 1)
import <geometry/\u006Cine.ipp>;      (Zeile 2)
#ifdef OFF                            (Zeile 3)
import <geometry\point.ipp>;          (Zeile 4)
#endif                                (Zeile 5)
```

Zeile 1 ist unter jeder Option ein Fehler.

- **A:** Fehler auf Zeile 1 und 2. Ein `\` ist in `<…>` ein Zeichen wie jedes andere, und nach Spec 12.3 darf es im Pfad nicht
  stehen. Zeile 4 fällt weg.
- **B:** Fehler auf Zeile 1 und 4. Es gelten dieselben Escape-Sequenzen wie in `"…"`. `\p` ist keine, und das meldet der Lexer auch in
  einem weggelassenen Zweig. Zeile 2 ist richtig.

Die Zeilenfortsetzung (`\` direkt vor dem Zeilenende) gibt es in `<…>` unter keiner Option, weil der Pfad nach S17 spätestens am
Zeilenende endet.
**Empfehlung:** A. Ein Dateiname braucht keine Escape-Sequenzen, und die Regel bleibt einfach. **C++:** Was ein `\` in `<…>`
bedeutet, legt dort jeder Compiler selbst fest (Kenntnisstand, nicht nachgeschlagen).

### S46 – Darf hinter `#error` ein String mit `u8` stehen?

Spec 16.4 zeigt nur die Form `#error "message"`. Nach der Antwort auf S21 hat jede Direktive genau eine Form. Spec 2.7 nennt auch
`u8"…"` und `u8"""…"""` Stringliterale; ihr Wert ist eine Folge von Bytes und kein Text vom Typ `str`. Nach Spec 8 darf ein
Stringliteral mit `u8` nirgends stehen außer als Startwert oder hinter `new`. Ob das auch für Direktiven gilt, sagt die Spec nicht;
für Importe nennt Spec 12.3 dieselbe Frage offen.

```
#error u8"a"         (Zeile 1)
```

Zeile 1 ist unter jeder Option ein Fehler.

- **A:** Der Compiler meldet den Text `a`, wie bei `#error "a"`.
- **B:** Der Compiler meldet, dass hinter `#error` ein String ohne `u8` stehen muss.

In einem weggelassenen Zweig ist die Zeile unter A kein Fehler; unter B gilt für sie S34 Teil 2.
**Empfehlung:** B. Die Meldung ist Text, und das `u8` hat dort keine Wirkung.

### S47 – Ist eine Direktive fehlerhaft, wenn der Lexer in ihr einen Fehler meldet?

Nach S21 ist alles Fehlende und alles Zusätzliche in einer Direktive ein Fehler. Nach S22 fällt hinter einem fehlerhaften `#ifdef`
der ganze Block weg. Was der Lexer als Fehler meldet, z.B. `€` oder `100_`, ergibt kein Token. Ob es trotzdem als Zusätzliches
zählt, sagt keine Antwort. S24 erwähnt nur den Ersatztext: In `#define X 100_` bleibt `X` ohne Ersatztext. `OFF` ist nicht
definiert:

```
#ifdef OFF €         (Zeile 1)
#error "a"           (Zeile 2)
#else                (Zeile 3)
#error "b"           (Zeile 4)
#endif               (Zeile 5)
```

Zeile 1 ist unter jeder Option ein Fehler, weil `€` zu keinem Token gehört.

- **A:** Kein weiterer Fehler. Zeile 1 ist eine fehlerhafte Direktive, und der ganze Block fällt weg (S22).
- **B:** Auch Zeile 4 ist ein Fehler. Es zählen nur die Tokens. `#ifdef OFF` hat die richtige Form, also gilt der `#else`-Zweig.

Dieselbe Antwort gilt für jede Direktive außer im Ersatztext eines `#define`, z.B. für `#else 100_`, `#endif €` und
`#undef X 100_`. Was eine fehlerhafte Direktive bewirkt, legen S22 (`#ifdef`, `#ifndef`, `#switch-start`), S48 (`#error`) und S40
(die übrigen) fest. Kommentare zählen nach S21 nicht, auch kein nicht geschlossener Block-Kommentar (Folgerung des Bauenden).

Fehlt durch den Fehler des Lexers ein Teil der Direktive, z.B. der Name in `#ifdef 100_`, ist sie unter jeder Option fehlerhaft.
Unter A wird der fehlende Teil nicht zusätzlich gemeldet. Unter B meldet der Präprozessor auch ihn, auf der Zeile, die S31 Teil 3
festlegt; in `#ifdef 100_` ist es dieselbe. Was sonst an der Direktive falsch ist, meldet er unter jeder Option (S21).
**Empfehlung:** A. `#ifdef OFF €` wird dann behandelt wie `#ifdef OFF A`, und ein Schreibfehler ergibt genau einen Fehler.

### S48 – Was gilt für ein `#error` über mehrere Zeilen und für eines mit falscher Form?

S31 Teil 3 fragt nach der Zeile, wenn an einer fortgesetzten Direktive etwas falsch ist. Ein richtig geschriebenes `#error` ist
aber selbst der Fehler. S22 und S40 legen fest, was fehlerhafte Direktiven bewirken, nennen `#error` aber nicht.

**Teil 1 – die Zeile eines richtig geschriebenen `#error`.** Dieselbe Antwort gilt für einen Textblock. Steht sein öffnendes
`"""` auf der Zeile von `#error`, ergeben beide Optionen diese Zeile.

```
#error \             (Zeile 1)
  "a"                (Zeile 2)
```

- **A:** Fehler auf Zeile 1, wo `#error` steht.
- **B:** Fehler auf Zeile 2, wo der String oder das öffnende `"""` hinter `#error` steht.

**Teil 2 – ein `#error` mit falscher Form.** `B` ist nach S21 zu viel:

```
#error "a" B         (Zeile 1)
```

- **A:** Ein Fehler auf Zeile 1, wegen des `B`. Die Meldung `a` kommt nicht dazu.
- **B:** Zwei Fehler auf Zeile 1: einer wegen des `B` und die Meldung `a`.

Dieselbe Antwort gilt für ein `#error` mitten in der Zeile (L9, Punkt 2) und, wenn S46 mit B beantwortet wird, für `#error u8"a"`.

**Empfehlung:** A für beide Teile. Die Direktive ist der Fehler, und ein Schreibfehler ergibt genau einen Fehler.

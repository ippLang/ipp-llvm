# LLVM-Compiler für i++ – Entwurf

Stand: 26.12.2026 · Branch: `ipp-reference` des Repositorys `ippLang/ipp-llvm`

> **Art dieses Dokuments:** Arbeitsdokument im Sinn der Schreibregeln (Abschnitt 3.2). Es legt **kein
> Sprachverhalten** fest. Was die Sprache i++ ist, legt allein die Spec fest (Abschnitt 1, *Dokumente*).
>
> **Für den Bauenden verbindlich** sind die Abschnitte 1 bis 9 mit allen Unterabschnitten. Abschnitt 10 ist nur
> Information.
>
> Frei ist, was Abschnitt 8 aufzählt, und jede Einzelheit, die dieses Dokument nicht festlegt, solange sie nichts
> ändert, was nach Abschnitt 8 von außen sichtbar ist. Will der Bauende von einer ausdrücklichen Aussage dieses
> Dokuments abweichen, braucht er vorher die Zustimmung des Besitzers.
>
> **Verhältnis zur Spec:** Widerspricht dieses Dokument der Spec, gilt die Spec.
>
> **Freigabe:**
> - Entwurf als Ganzes: **erteilt am 24.12.2026** (Wortlaut: Fragen-Dokument, *Antworten vom 24.12.2026, zweite
>   Runde*).
>
> Nach einer Freigabe steht an der jeweiligen Stelle "erteilt am `<Datum>`" (`<Datum>` ist ein Platzhalter).
> L1 bis L6 sind am 24.12.2026 beantwortet: L1, L2, L3 und L5 mit Option A, L4 mit Option A außer Punkt 4, L6 mit
> Option B. L7 ist am 25.12.2026 mit Option A beantwortet, L9 am 26.12.2026 mit Option B
> und L10 am selben Tag mit Option A.
>
> **Nach der Freigabe geändert** (24. bis 26.12.2026, in den Aufgaben M0.2, M0.3 und M1.5): Den Änderungen ohne
> Kennzeichen hat der Besitzer zugestimmt (L4, Wortlaut im Fragen-Dokument), außer der Sprache der Kommentare. Dazu hat er entschieden, dass
> Kommentare in C++-Dateien immer englisch sind. Was L4 ihm nicht oder nicht vollständig genannt hat, steht in L5,
> ebenso die Punkte, die unten mit *L5* gekennzeichnet sind; auch ihnen hat er zugestimmt. Die Punkte, die unten mit
> *L7* gekennzeichnet sind, hat der Bauende festgelegt; der Besitzer hat ihnen danach zugestimmt (Frage L7).
> Die Punkte mit *L6* folgen aus seiner Antwort auf L6, die mit *L9* aus seiner Antwort auf L9;
> dem Punkt mit *L10* hat er vorher zugestimmt (Frage L10).
> Für jede weitere Änderung gilt die Pflicht zur vorherigen Zustimmung (oben) ohne Ausnahme.
> - Abschnitt 2, *Anti-Ziele*, und Abschnitt 4.1, Regeln 2 und 5: Ausnahme für die Regel aus L6 und für die Regeln aus L9.
> - Abschnitt 3, *Abhängigkeiten*: Verweis auf die Pfade in `AGENTS.md` 2.3; Python 3 für alle Skripte unter `scripts/`
>   als eigener Punkt (L10).
> - Abschnitt 3.1, Punkt 1: Etappe mit offener Sprachfrage (L5), nur Fragen, die die Etappe betreffen (L7); Ausnahme
>   für die Regel aus L6 und für die Regeln aus L9.
> - Abschnitt 4: Nummern `S<n>` (L5), Verweis auf die Ausnahmen (L6, L9).
> - Abschnitt 4.1: sechs Regeln, die schon in Commit `2a57768` stehen, aber nach der Freigabe entstanden (L5).
> - Abschnitt 7: Unterschied 7 (Prüfung der Markierungen); Unterschied 9 (neu); in *Was "grün" heißt* der Wortlaut
>   von Grund (b). Mit L5: Unterschied 3 (Name der Phase), Unterschied 8 (doppelte Deklaration), Beispiel der
>   End-to-End-Tests, Verweis `S<n>` in *Bekannte Test-Abweichungen*.
> - Abschnitt 9: Doku-Kommentare (Liste der Quellen (L7), Typen unter `tests/`); *Sprache* der Kommentare; ein
>   einzelner GoogleTest-Test braucht keinen Kommentar mehr; Namen im Code und Kommentare in CMake-Dateien englisch (L7).
> - Abschnitt 9.1: Regel 2 (die zwei Ausnahmezeilen englisch); Regel 6 (entfernte Zeilen); *Prüfung* (`NOLINT`;
>   Beispiele: Ordner der Beispiele (L7), Ausnahme von Regel 7 (L7); nicht eingebundene `.h`-Dateien (L5), strenger
>   für `src/` (L7)).
>
> Solange bei "Entwurf als Ganzes" *ausstehend* steht, führt der Bauende nur Aufgabe M0.1 des Arbeitsplans aus
> (Texte, README, Submodul). Er beginnt keine andere Aufgabe und schreibt keinen Code.
>
> **Begriffe in diesem Dokument:**
> - *Besitzer*: der Eigentümer der Repositorys `ippLang/ipp-llvm` und `ippLang/CompilerInfrastructure`. Er entwirft
>   die Sprache und trifft jede Entscheidung über sie.
> - *Bauender*: wer den LLVM-Compiler nach diesem Dokument baut, also eine KI-Sitzung und ihre Unteragenten.
> - *LLVM-Compiler*: der Compiler in diesem Repository, Programm `ippc`.
> - *Java-Version*: der Referenz-Compiler in Java im Repository `ippLang/CompilerInfrastructure`, Branch
>   `ipp-reference`.
> - *Submodul*: der Ordner `external/CompilerInfrastructure/`. Er ist ein Git-Submodul mit dem Repository der
>   Java-Version, festgelegt auf einen Commit ihres Branches `ipp-reference` (Abschnitt 3, *Spec-Stand*).
> - *Ziel*: eine der zwei Plattformen aus Abschnitt 2, *Windows* (`x86_64-pc-windows-msvc`) oder *Linux*
>   (`x86_64-unknown-linux-gnu`).
> - *Stufe*: eine Stufe der Pipeline aus Abschnitt 6.1 (Lexer, Präprozessor, Parser …).
> - *Phase*: einer der vier Prüfschritte der Phasen-Tests aus der Test-README: Lexer, Präprozessor, Parser,
>   Analyzer. Jede Phase prüft die gleichnamige Stufe.
> - *Optimierungsstufe*: `-O0`, `-O1` oder `-O2` (Abschnitt 6.6); sie ist keine *Stufe*.
> - *Controller*, *Implementer*, *Prüfer*, *Fund*: wie in `AGENTS.md`, Kopf und Abschnitt 3.
> - *Etappe*: einer der Arbeitsabschnitte M0 bis M12 aus Abschnitt 5.
> - *Spec-Abweichung*: Der LLVM-Compiler verhält sich anders, als die Spec es festlegt (er nimmt ein Programm an oder
>   lehnt es ab, meldet eine Warnung oder übersetzt ein Verhalten anders). Eine Spec-Abweichung ist immer ein Fehler.
> - *Test-Abweichung*: Eine `.ipp`-Testdatei im Submodul widerspricht der Spec oder der Test-README (Abschnitt 3.1,
>   Punkt 3).
> - *B1* bis *B5*, *Q1*, *L1*, *L2* … und *S1*, *S2* … sind Einträge im Fragen-Dokument `docs/fragen.md`.
>
> **Abschnittsnummern:** Eine Nummer ohne Zusatz ("Abschnitt 4") meint einen Abschnitt **dieses** Dokuments.
> Abschnitte der Spec heißen immer *Spec `<Nummer>`*, z.B. Spec 13.3; Abschnitte des Entwurfs der Java-Version
> heißen *Java-Entwurf `<Nummer>`* (`<Nummer>` ist ein Platzhalter). Steht in einer übernommenen Stelle des
> Java-Entwurfs ein Verweis ohne Zusatz ("Abschnitt 6.2"), meint er einen Abschnitt des Java-Entwurfs.
>
> **Klarstellung zur Schreibweise:** In Tabellen steht `\|` für das Zeichen `|`. `…` (ein Zeichen, U+2026) ist ein
> Platzhalter für beliebigen passenden Inhalt, `...` (drei Punkte) ist das Token `ELLIPSIS`. Spitze Klammern sind in
> i++-Code echte Syntax; nur in Kommandozeilen und Fließtext sind `<Name>` Platzhalter.

## 1. Worum es geht

In diesem Repository entsteht ein **zweiter, vollständiger Compiler für i++**. Er übersetzt i++ mit LLVM in
ausführbare Programme für Windows x86-64 und Linux x86-64. Er ist ein eigenes Projekt: Mit der Java-Version teilt
er nur die Spec und die `.ipp`-Testdateien, keinen Code.

**Dokumente:**

| Dokument | Pfad | verbindlich für |
|---|---|---|
| **Spec** (englisch) | `external/CompilerInfrastructure/src/main/java/org/example/compiler/frontend/ipp/ipp-Specification.md` | die Sprache. Allein sie legt fest, was i++ ist. |
| **Test-README** (englisch) | `external/CompilerInfrastructure/src/test/resources/ipp/README.md` | Aufbau der `.ipp`-Tests und ihre Markierungen, mit den Unterschieden aus Abschnitt 7 |
| **Java-Entwurf** (deutsch) | `external/CompilerInfrastructure/docs/superpowers/specs/2026-10-28-ipp-reference-compiler-design.md` | nur die Stellen, auf die dieses Dokument mit *Java-Entwurf `<Nummer>`* verweist |
| **Entwurf** (deutsch) | `docs/entwurf.md` (dieses Dokument) | Ablauf, Etappen, Architektur, Tests, Code-Stil |
| **Arbeitsplan** (deutsch) | `docs/arbeitsplan.md` | Aufgaben je Etappe, Listen (Teil 2) |
| **Fragen-Dokument** (deutsch) | `docs/fragen.md` | Fragen an den Besitzer und seine Antworten (Abschnitt 4) |
| **Regeldatei** (deutsch) | `AGENTS.md` | Einstieg für jede KI-Sitzung; Arbeitsregeln |

Daraus folgt:

- Der Code muss **lesbar und nachvollziehbar** sein, nicht maximal schnell oder clever.
- Jede Stufe muss **für sich verständlich** sein.
- Der Code folgt dem Code-Stil aus Abschnitt 9.

## 2. Ziele, Nicht-Ziele, Anti-Ziele

**Ziele**
- **Oberste Priorität: keine Spec-Abweichung.** Der LLVM-Compiler nimmt genau die Programme an, die die Spec
  erlaubt, lehnt genau die ab, die sie verbietet, und übersetzt jedes Programm mit genau dem Verhalten, das sie
  beschreibt. Geht diese Priorität gegen eine andere (Termin, Bequemlichkeit, Leistung), gewinnt die Spec.
- **Zweite Priorität: Unmissverständlichkeit aller Texte** nach Abschnitt 3.2.
- Die ganze Sprache aus der Spec wird übersetzt, in dem Stand, den das Submodul festlegt (Abschnitt 3).
- **Ziele des Compilers** (B1): Windows x86-64 (`x86_64-pc-windows-msvc`, PE32+-Programme `.exe`) und Linux x86-64
  (`x86_64-unknown-linux-gnu`, ELF-Programme).
- Jedes Programm unter `run/` läuft auf **beiden** Zielen und wird geprüft, mit der einen Ausnahme aus Abschnitt 7
  (Grund (f)).

**Nicht-Ziele** (vorerst)
- macOS, Mach-O, ARM. Die Architektur lässt Platz dafür (Spec 16.2: `Target` = `macos`, `Arch`), gebaut wird es
  nicht.
- Debug-Informationen (DWARF, PDB), inkrementelles Kompilieren, IDE-Unterstützung.
- Eigene Optimierungs-Pässe. Optimiert wird mit den Pässen von LLVM (Abschnitt 6.6).

**Anti-Ziele** – das wäre ein Fehlschlag, auch wenn es funktioniert:
- **jede Spec-Abweichung**, auch eine markierte oder begründete. Ein Verhalten, das nur in einem Kommentar, in diesem
  Dokument, im Java-Entwurf oder in der Java-Version steht und nicht in der Spec, gilt als Spec-Abweichung.
  Ausnahme: die Regeln aus L2 und L9 und die Regel aus L6 (Abschnitt 3.1, Punkt 1), bis sie in der Spec stehen.
- Entscheidungen über das Verhalten von Programmen, die der Bauende allein trifft (Abschnitt 4).
- fremde Bibliotheken und Werkzeuge außer denen aus Abschnitt 3, *Abhängigkeiten*.
- eine C-Laufzeit unter Windows; unter Linux eine andere Bibliothek als die libc (B2, Abschnitt 6.9).
- Code, den ein Einsteiger nicht nachvollziehen kann (Tricks ohne Erklärung, unnötige Abstraktionen).

## 3. Rahmen

- **Sprache und Werkzeuge:** C++20, CMake mit Ninja, die Presets aus `CMakePresets.json`. Gebaut und getestet wird
  in der Flatpak-Sandbox von CLion mit deren GCC
  (`flatpak run --command=bash com.jetbrains.CLion -c '<Befehle>'`), sodass derselbe Stand in CLion und im Terminal
  baut (README, Abschnitt *LLVM build*).
- **Abhängigkeiten** (abschließende Liste):
  - LLVM mit dem Unterprojekt lld aus `llvm-project`, gebaut mit `scripts/build-llvm.sh`
    (`LLVM_ENABLE_PROJECTS=lld`, Ziel-Backend `X86`);
  - GoogleTest in der Fassung, die `llvm-project` mitbringt (`third-party/unittest`), installiert mit der LLVM
    (`LLVM_INSTALL_GTEST=ON`);
  - zum Testen: Wine (Windows-Programme ausführen) sowie `clang-tidy` und `clang-format` aus CLion (Abschnitt 9 und 9.1;
    Pfade in `AGENTS.md` 2.3);
  - Python 3 für die Skripte unter `scripts/`;
  - unter Linux zur Laufzeit der übersetzten Programme: die libc des Systems (Abschnitt 6.9).

  Eine weitere Abhängigkeit braucht vorher die Zustimmung des Besitzers.
- **Spec-Stand:** Das Submodul ist auf einen Commit des Branches `ipp-reference` der Java-Version festgelegt (B3). Spec,
  Test-README und `.ipp`-Testdateien gelten in diesem Stand. Der Rest dieses Punkts ist eine Festlegung des Bauenden:
  Einen neuen Stand übernimmt nur der Controller, mit einer eigenen Aufgabe im Arbeitsplan:
  `git -C external/CompilerInfrastructure fetch`, Wechsel auf die Spitze von `origin/ipp-reference` der Java-Version
  (oder auf den Commit, den der Besitzer nennt), alle Tests, jede neue Spec-Abweichung als Aufgabe eintragen, Zeile in
  Arbeitsplan Teil 2.4. Im Submodul wird nie eine Datei geändert und nie committet.
- **Branches:** Vom Besitzer (B4) stammen nur "PR nach ipp-reference" und "Merge durch dich"; der gemeinsame Branch
  `ipp-reference` folgt (Folgerung des Bauenden) aus seinem Auftrag vom 24.12.2026 ("Mache es für die llvm variante wie
  bei der Java version auf einem Referenz branch", Wortlaut: Fragen-Dokument, Q1). Alles Übrige in diesem Punkt ist eine
  Festlegung des Bauenden nach dem Vorbild der Regeldatei der Java-Version (`external/CompilerInfrastructure/CLAUDE.md`
  2.5); die Erlaubnis zum Pushen auf den eigenen Arbeitsbranch hat der Besitzer am 24.12.2026 erteilt (Fragen-Dokument,
  Frage 3 der zweiten Runde).
  - `ipp-reference` ist der gemeinsame Branch des LLVM-Compilers. `main` wird nicht mehr geändert.
  - Jede Etappe arbeitet auf einem eigenen Arbeitsbranch `ipp-m<n>`, der von `origin/ipp-reference` abzweigt
    (`<n>` ist die Nummer der Etappe).
  - Ein Pull Request je Etappe nach `ipp-reference`, am Ende der Etappe (L3, Antwort A). Gemergt wird mit Merge-Commit,
    durch den Besitzer. Kein Squash, kein Rebase.
  - Auf den eigenen Arbeitsbranch darf der Controller jederzeit pushen, nie mit `--force`.
- **Ausführen von Programmen:** Linux-Programme laufen direkt. Windows-Programme laufen unter Wine (Abschnitt 7,
  *End-to-End-Tests*).

## 3.1 Spec-Treue: wie sie abgesichert wird

1. **Die Spec zuerst.** Was gebaut wird, steht vorher in der Spec. Gibt es dort eine Lücke (ein Verhalten ist nicht
   festgelegt, oder zwei Stellen widersprechen sich), wird nicht weitergebaut, was davon abhängt. Die Lücke wird
   nach Abschnitt 4 behandelt. Ausnahmen: Die Regeln aus L2, die Regel aus L6 (`\` am Ende einer Direktivenzeile)
   und die Regeln aus L9 (die Antworten des Besitzers auf S1 bis S42, auch für Parser und Treiber, und auf F35 Teil b und
   F216 der Java-Version; F35 Teil b auch für `#ifndef`; dazu zwei Regeln aus PR #14 der Java-Version) gelten schon,
   bevor sie in der Spec stehen. Sonst gilt: Erst wenn die Antwort in der Spec steht und das Submodul
   diesen Stand hat, wird der abhängige Teil gebaut. Eine Etappe darf mit offenen Sprachfragen abgeschlossen werden,
   wenn jede, die diese Etappe betrifft, in Arbeitsplan Teil 2.1 steht und dem Besitzer vorgelegt ist. Der abhängige
   Teil wird nachgeholt, sobald die Antwort in der Spec steht und das Submodul diesen Stand hat (bei den Ausnahmen oben:
   sobald der Besitzer geantwortet hat).
2. **Jede Regel hat Tests.** Die `.ipp`-Testdateien im Submodul sind die Tests der Sprachregeln. Der LLVM-Compiler
   muss jede von ihnen in den Phasen und Etappen bestehen, die Abschnitt 7 festlegt. Fehlt zu einer Regel ein Test,
   schreibt der Bauende keinen eigenen `.ipp`-Test, sondern trägt die Regel in Arbeitsplan Teil 2.5 ein; sie geht
   mit den offenen Fragen an den Besitzer (Abschnitt 4). **Einzige Ausnahme:** der Durchstich-Test aus Abschnitt 7,
   *Eigene End-to-End-Tests*.
3. **Test-Abweichungen.** Widerspricht eine `.ipp`-Testdatei im Submodul der Spec oder der Test-README, ändert der
   Bauende sie nicht. Er trägt sie in Arbeitsplan Teil 2.5 und in `tests/known-deviations.txt` ein (Abschnitt 7,
   *Bekannte Test-Abweichungen*) und legt sie dem Besitzer vor. Beantwortet die Spec den Fall nicht eindeutig, ist
   das eine Lücke nach Punkt 1.
4. **Prüfung je Aufgabe und am Ende jeder Etappe** nach `AGENTS.md` 3. Am Ende einer Etappe prüfen **mindestens
   zwei** Unteragenten, die nichts voneinander wissen, Implementierung und Tests gegen die betroffenen
   Spec-Abschnitte. Sie suchen gezielt nach Spec-Abweichungen, auch nach Verhalten, das die Spec gar nicht vorsieht.
   Eine Etappe mit einer offenen Spec-Abweichung gilt nicht als fertig. Eine Test-Abweichung mit Eintrag nach
   Punkt 3 hält eine Etappe nicht auf.

## 3.2 Unmissverständliche Texte: Schreibregeln

Für dieses Dokument, `AGENTS.md`, den Arbeitsplan, das Fragen-Dokument, die README und jede andere `.md`-Datei
dieses Repositorys gelten die Schreibregeln aus Java-Entwurf 3.2 mit diesen Einschränkungen:
- Regel 1 gilt mit ihren ersten drei Sätzen ("Ein Begriff, eine Bedeutung.", "Jeder Fachbegriff wird einmal
  definiert und danach immer gleich benutzt." und "Keine Synonyme für dasselbe … und kein Wort für zwei Dinge.");
  ihre übrigen Sätze betreffen nur die Nummern der Spec.
- Regel 2 gilt nicht (sie betrifft nur die Spec).
- Regel 7 (Beispiel und Gegenbeispiel) gilt nur für die Regeln in Abschnitt 9.1 und für das Format von
  `tests/known-deviations.txt` (Abschnitt 7). Das Gegenbeispiel ist mit "Gegenbeispiel:" eingeleitet.
- Die Regeln 3 bis 6 und 8 bis 11 gelten ganz.

Wie Texte vor dem Commit geprüft werden, regelt `AGENTS.md` 2.2. Java-Entwurf 3.2, Absatz *Prüfung*, gilt hier nicht.

## 4. Fragen an den Besitzer

Der Bauende entscheidet **keine** Sprachfrage. Der Besitzer hat zu Frage B5 geantwortet (Wortlaut im
Fragen-Dokument), dass es auf die Frage ankommt: LLVM-Spezifisches gehört ins LLVM-Repository, Java-Spezifisches in
die Java-Version, sonst teilen sich beide die Spec. Daraus folgert der Bauende diese Einteilung; der Besitzer hat sie
am 24.12.2026 bestätigt (L1 Teil 1, Antwort A):

1. **Sprachfrage:** Die Spec legt ein Verhalten eines i++-Programms nicht eindeutig fest (Lücke oder Widerspruch).
   Die Antwort gilt für jeden Compiler und gehört zur gemeinsamen Spec. Im Fragen-Dokument dieses Repositorys hat
   sie eine Nummer `S<n>`. Diese Nummer behält sie auch, wenn die Frage in der Java-Version eine eigene Nummer hat.
2. **LLVM-spezifische Frage:** Wie der LLVM-Compiler etwas umsetzt, ohne dass sich ein Verhalten eines
   i++-Programms ändert, z.B. ein Punkt dieses Entwurfs, eine Abhängigkeit, eine Option von `ippc` oder das
   Verhalten des Testgerüsts. Sie kommt ins Fragen-Dokument dieses Repositorys mit einer Nummer `L<n>`.

**Ablauf bei einer Sprachfrage** (L1 Teil 2, Antwort A):
- Der Bauende schreibt die Frage in `docs/fragen.md` unter *Sprachfragen für die gemeinsame Spec*, mit neutralen
  Optionen, einer Empfehlung und **ohne Antwort**, und trägt eine Zeile in Arbeitsplan Teil 2.1 ein.
- Er legt sie dem Besitzer vor. Ins Fragen-Dokument der Java-Version überträgt sie der Besitzer oder eine Sitzung der
  Java-Version nach deren Regeln. Der Bauende ändert nichts im Repository der Java-Version und nichts im Submodul
  (Abschnitt 3).
- Bis die Antwort in der Spec steht und das Submodul diesen Stand hat, baut der Bauende nichts, was von ihr abhängt
  (Ausnahmen: Abschnitt 3.1, Punkt 1).

**Für beide Arten:** Offene Fragen werden gesammelt und am Ende einer Etappe gemeinsam vorgelegt. Nur eine Frage,
die die ganze Etappe aufhält, geht sofort an den Besitzer. Dem Besitzer wird nie mehr zugeschrieben, als er
beantwortet hat; was der Bauende aus einer Antwort folgert, ist als *Folgerung des Bauenden* gekennzeichnet.

### 4.1 Nebeneinander mit der Java-Version

Vorgabe des Besitzers vom 24.12.2026: "Die Hauptsache ist nur, dass das llvm und Java im workflow sich nicht stören,
wenn etwas sich ändert oder entschieden wird." Daraus folgen diese Regeln (Festlegung des Bauenden):

1. **Keine Schreibzugriffe über Kreuz.** Der LLVM-Compiler ändert nichts im Repository der Java-Version: keine Datei,
   keinen Branch, keinen Pull Request, keine Frage dort. Die Java-Version braucht nichts über dieses Repository zu
   wissen.
2. **Änderungen der Java-Version kommen nur gewollt an.** Das Submodul steht auf einem festen Commit (Abschnitt 3,
   *Spec-Stand*). Was die Java-Version ändert oder entscheidet (Spec, Tests, Antworten auf Fragen), wirkt hier erst,
   wenn der Controller das Submodul mit einer eigenen Aufgabe auf einen neuen Stand setzt; nie mitten in einer
   Aufgabe. Diese Aufgabe beginnt nur am Anfang einer Etappe oder auf Wunsch des Besitzers. Ausnahme: Die Regel aus L6
   und die Regeln aus L9 gelten schon vorher.
3. **Entscheidungen dieses Repositorys bleiben hier.** Eine Antwort auf eine LLVM-spezifische Frage (`L<n>`) ändert
   kein Sprachverhalten und nichts im Repository der Java-Version.
4. **Sprachfragen gehen über den Besitzer.** Eine Sprachfrage, die hier auffällt, legt der Bauende dem Besitzer vor
   (Abschnitt 4); in die gemeinsame Spec kommt sie nur über die Java-Version und auf deren Weg.
5. **Regeln aus L2, L6 und L9 weichen der Spec.** Kommt eine dieser Regeln mit anderem Wortlaut in die Spec, gilt ab dem
   neuen Stand des Submoduls die Spec. Der Controller trägt jeden solchen Unterschied bei der Übernahme als Aufgabe ein.
6. **Getrennte Ordner.** Dieses Repository arbeitet nur in seinen eigenen Worktrees (`ipp-llvm-m<n>`) und nie im
   Checkout der Java-Version (`/home/richard/IdeaProjects/CompilerInfrastructure`).

## 5. Etappen

Die Etappen M1 bis M12 haben dieselben Sprachmittel wie in der Java-Version (Java-Entwurf 5, Tabelle, Spalte
*Inhalt*), damit die Marken `// stage: M<n>` der `.ipp`-Testdateien im Submodul ohne Änderung gelten. Die Etappe M0
ist hier die Einrichtung dieses Repositorys.

**Etappe einer Testdatei:** wie Java-Entwurf 5, Absatz *Etappe einer Testdatei*. Die *aktuelle Etappe* steht in
`tests/current-stage.txt` **dieses** Repositorys, nicht in der Datei der Java-Version. Die Etappe einer Datei gilt
für beide Ziele.

**Etappe eines Einheitentests:** Ein GoogleTest-Test, dessen erste Anweisung `IPP_REQUIRE_STAGE(M<n>);` ist, hat die
Etappe `M<n>`. Ist sie später als die aktuelle Etappe, wird er mit dem Grund
`stage M<n> is later than current stage M<c>` übersprungen (`<c>` ist die Nummer der aktuellen Etappe). Ein Test
ohne diese Anweisung läuft immer.
Beispiel: `TEST(LexerTokens, plusIsOneToken) { IPP_REQUIRE_STAGE(M1); … }` wird in M0 übersprungen und läuft ab M1.
Gegenbeispiel: Steht `IPP_REQUIRE_STAGE(M1);` nicht als erste Anweisung, ist das ein Fund des Prüfers; der Test
wird trotzdem übersprungen, sobald er das Makro erreicht, aber was davor steht, läuft schon in früheren Etappen.

| Etappe | Inhalt | fertig, wenn |
|---|---|---|
| **M0** | Einrichtung: diese Dokumente, das Submodul, das Testgerüst nach Abschnitt 7 mit `tests/current-stage.txt` = `M0`, die Prüfung nach Abschnitt 9.1, der Neubau der LLVM mit GoogleTest. | Entwurf freigegeben; kein Test schlägt fehl; jeder Phasen-Test einer `.ipp`-Datei wird nach Grund (a) oder (e) aus Abschnitt 7 übersprungen |
| **M1** | Lexer vollständig (Spec 2) | alle Lexer-Phasen-Tests und alle Einheitentests mit Etappe M1 grün |
| **M2** | Präprozessor (Spec 16) | alle Präprozessor-Phasen-Tests grün |
| **M3** | **Durchstich:** `fn i64 main() { return 42; }` wird auf beiden Zielen zu einem Programm mit Exit-Code 42. Jede Stufe aus Abschnitt 6.1 ab dem Parser existiert in einfachster Form, dazu `ipp::ast`, der Laufzeit-Einstieg (vorläufig, Abschnitt 6.9) und der Treiber. | der Durchstich-Test (Abschnitt 7) ist auf beiden Zielen grün |
| **M4** | Sprachmittel aus Java-Entwurf 5, Zeile M4 | die `.ipp`-Tests mit `// stage: M4` sind in allen Phasen grün, die zugehörigen Programme in `run/` laufen auf beiden Zielen |
| **M5** | Sprachmittel aus Java-Entwurf 5, Zeile M5 | wie M4, für `// stage: M5` |
| **M6** | Sprachmittel aus Java-Entwurf 5, Zeile M6 | wie M4, für `// stage: M6` |
| **M7** | Sprachmittel aus Java-Entwurf 5, Zeile M7 | wie M4, für `// stage: M7`, und zusätzlich alle `programs/`-Tests mit Etappe bis M7 grün |
| **M8** | Sprachmittel aus Java-Entwurf 5, Zeile M8 | wie M7, für `// stage: M8` |
| **M9** | Sprachmittel aus Java-Entwurf 5, Zeile M9 | wie M7, für `// stage: M9` |
| **M10** | `DLL_PATH` und `import_from` für beliebige native Bibliotheken (Windows `.dll`, Linux `.so`, Spec 15); Ersetzen der vorläufigen Hilfsfunktionen (Abschnitt 6.9) | wie M7, für `// stage: M10` |
| **M11** | Sprachmittel aus Java-Entwurf 5, Zeile M11 | wie M7, für `// stage: M11` |
| **M12** | Optimierungsstufen `-O1` und `-O2` (Abschnitt 6.6); Warnungen, die zu keinem Sprachmittel einer früheren Etappe gehören; Aufräumen | alle Tests grün; die README beschreibt Aufruf und Optionen von `ippc` |

**Klarstellung:** "Sprachmittel aus Java-Entwurf 5, Zeile `M<n>`" übernimmt aus dieser Zeile nur die Sprachmittel.
Sätze dort über eigene Werkzeuge der Java-Version (COFF-Schreiber, eigener Linker, `kernel32`-Hilfsfunktionen) und
über Änderungen an Testdateien (Zeile M5: `import print …` ergänzen) gelten hier nicht; Werkzeuge und Laufzeit haben
hier die Form aus Abschnitt 6.

Tests der aktuellen Etappe dürfen fehlschlagen, solange die Etappe nicht fertig ist. Was "grün" heißt, legt
Abschnitt 7 fest. Jede Etappe beginnt in einer frischen Sitzung mit einer Etappen-Beschreibung (`AGENTS.md` 3).

## 6. Architektur

### 6.1 Ablauf

```
Quelldateien ──Lexer──> Tokens ──Präprozessor──> Tokens ──Parser──> AST (pro Modul)
  ──Analyzer (alle Module zusammen)──> geprüfter AST + Symbole/Typen
  ──IR-Generator──> LLVM-IR ──Pass-Pipeline (LLVM)──> optimierte LLVM-IR
  ──Codegenerierung (LLVM TargetMachine)──> Objektdatei (COFF bzw. ELF)
  ──Linker (lld, im Prozess)──> Programm (.exe bzw. ELF)
```

Jede Stufe ist ein eigenes Verzeichnis unter `src/` mit eigenem Namensraum und eine eigene CMake-Bibliothek:
- `ipp::lexer`;
- `ipp::preprocessor`;
- `ipp::parser`;
- `ipp::analyzer`;
- `ipp::irgen` (IR-Generator);
- `ipp::passes` (Pass-Pipeline);
- `ipp::codegen`;
- `ipp::link`.

Eine Stufe benutzt nur Stufen, die im Ablauf vor ihr stehen. Dazu kommen zwei gemeinsame Bibliotheken, die jede Stufe
benutzen darf: `ipp::ast` (die Knoten des AST) und `ipp::diagnostics` (Meldungen und Positionen). Der Treiber
`ipp::driver` ist keine Stufe; er ruft die Stufen nacheinander auf.

### 6.2 Frontend

- **Lexer:** ein `switch` über das erste Zeichen eines Tokens mit kleinen Hilfsfunktionen je Token-Art (Zahl,
  Name oder Schlüsselwort, Zeichenkette …). Er arbeitet auf UTF-8-Quelltext und liefert Tokens mit Position.
- **Präprozessor:** wie in Spec 16. Er arbeitet auf Tokens und gibt Tokens zurück. Er bekommt das Ziel
  (`Target`, `Arch`, Spec 16.2) vom Treiber.
- **Parser:** rekursiver Abstieg. Ausdrücke laufen über eine Rangfolge-Tabelle, die die Klammer-Pflicht der Spec
  durchsetzt.
- **Nach einem Syntaxfehler:** Im Stand `fe3eea1` legt die Spec nicht fest, ob und wie der Parser nach einem
  Syntaxfehler weiter Fehler meldet. Java-Entwurf 4.1 (Zeile *Folgefehler des Parsers*) und 6.2 enthalten dazu eine
  vom Besitzer freigegebene Regel, die noch nicht in der Spec steht. Nach L2 (Antwort A) gilt sie für den
  LLVM-Compiler, bis sie in der Spec steht (Abschnitt 4.1, Punkt 5).
- **AST:** unveränderliche Knoten unter `ipp::ast`. Jede Gruppe (Deklaration, Anweisung, Ausdruck, Typ) hat ein
  `enum class` ihrer Knotenarten. Jeder Knoten trägt seine Position (Datei, Zeile, Spalte).
- **Mehrere Module:** Ein `ModuleLoader` liest jede `.ipp`-Datei unter dem Quellordner und lädt Module der
  Standardbibliothek transitiv (Spec 12). Parser und Analyzer laufen über alle Module zusammen.

### 6.3 Analyzer

Fünf Schritte in dieser Reihenfolge, jeder eine eigene Klasse, mit den Aufgaben aus Java-Entwurf 6.3:
1. Deklarationen einsammeln;
2. Typen auflösen;
3. Ausdrücke und Anweisungen typprüfen;
4. Flussanalysen;
5. Generics: für jede benutzte Belegung eine Kopie anlegen.

Das Ergebnis ist der AST plus Tabellen (Symbol → Deklaration, Ausdruck → Typ), die der IR-Generator liest.

### 6.4 Speicherlayout und Laufzeitmodell

Das ist Umsetzung, kein Sprachverhalten: Ein Programm kann diese Einzelheiten nicht beobachten, außer über
undefiniertes Verhalten. Es gilt das Modell aus Java-Entwurf 6.4 außer dem Punkt *`volatile`* (Objekte mit
vtable-Zeiger, Arrays mit Länge davor, `str` mit Kopf, Lazy Statics mit Zustand und Lock, Laufzeitfehler mit Meldung
auf der Fehlerausgabe und Exit-Code 70). Was dort Windows-spezifisch ist, hat unter Linux diese Form:
- Heap: `malloc` und `free` der libc statt `HeapAlloc` und `HeapFree`.
- Locks: `pthread_mutex_t` mit dem Attribut `PTHREAD_MUTEX_RECURSIVE` statt `CRITICAL_SECTION`.
- Laufzeitmeldungen: `write` auf Dateideskriptor 2, dann `exit(70)`.

Auf beiden Zielen gilt:
- `volatile`: atomare Lade- und Speicherbefehle der LLVM-IR mit der Ordnung `seq_cst`.
- **Stack-Überlauf** (Spec 0.2, *runtime error*): Die Laufzeit fängt ihn ab und endet mit Meldung und Exit-Code 70;
  unter Windows mit einem Vectored Exception Handler für `STATUS_STACK_OVERFLOW`, unter Linux mit `sigaltstack` und
  einem Handler für `SIGSEGV`. Das baut die Etappe des Tests `run/stack_overflow.ipp` (M4).

### 6.5 IR-Generator

- Er erzeugt LLVM-IR über `llvm::IRBuilder`. Jede lokale Variable bekommt ein `alloca` im Eingangsblock ihrer
  Funktion; aus diesen macht die Pass-Pipeline SSA-Werte (Abschnitt 6.6).
- Funktionen bekommen nie das Attribut `mustprogress`, weil die Spec eine Schleife ohne Ende nicht zu undefiniertem
  Verhalten macht.
- Jede Kopie einer generischen Funktion oder Klasse wird zu eigenen Funktionen mit eindeutigem Namen (Name
  Mangling, Format in Arbeitsplan Teil 2.6).
- Jede erzeugte Funktion wird mit `llvm::verifyFunction` geprüft; ein Fehler dort ist ein Fehler des Compilers,
  kein Fehler des i++-Programms.

### 6.6 Pass-Pipeline

Eine Klasse `PassPipeline` wählt die Pässe nach der Optimierungsstufe:
- `-O0`: nur `mem2reg` (`llvm::PromotePass`).
- `-O1` und `-O2`: die Standard-Pipelines von LLVM (`PassBuilder::buildPerModuleDefaultPipeline` mit `O1` bzw.
  `O2`), ohne jeden Pass, der ein von der Spec festgelegtes Verhalten ändert. Beispiel: Die Beseitigung von
  Endrekursion (`TailCallElim`) macht aus der Rekursion ohne Ende in `run/stack_overflow.ipp` eine Schleife ohne
  Ende; der Stack-Überlauf mit Exit-Code 70 (Spec 0.2) fände nicht mehr statt. Solche Pässe werden abgeschaltet und
  in Arbeitsplan Teil 2.9 aufgeführt.
- Bis M12 führt `-O1` dieselben Pässe aus wie `-O0` und `-O2` dieselben wie `-O1`.

### 6.7 Codegenerierung

Eine `llvm::TargetMachine` für das Ziel schreibt die Objektdatei: COFF unter Windows, ELF unter Linux. Mit
`--emit=asm` schreibt sie Assembler-Text (Intel-Syntax), mit `--emit=ir` schreibt der Treiber die LLVM-IR als Text.

### 6.8 Linker

- Gelinkt wird mit **lld als Bibliothek im Prozess** (`lld::lldMain`), unter Windows mit dem COFF-Linker, unter
  Linux mit dem ELF-Linker. Von B2 stammt nur "lld"; dass lld als Bibliothek im Prozess läuft, ist eine Festlegung
  des Bauenden. Kein externes Programm.
- **Windows:** Die Import-Bibliothek für `kernel32.dll` erzeugt der Compiler selbst mit
  `llvm::object::writeImportLibrary`; ein Windows-SDK wird nicht gebraucht. Gelinkt wird ohne Standard-Bibliotheken
  (`/nodefaultlib`); der Einstiegspunkt ist der Laufzeit-Einstieg (Abschnitt 6.9).
- **Linux:** gelinkt gegen die libc des Systems, dynamisch, mit dem Lader `/lib64/ld-linux-x86-64.so.2`. Wo die
  libc liegt, legt Aufgabe M3 im Arbeitsplan fest; der Treiber bekommt dafür die Option `--sysroot <Ordner>`
  (Abschnitt 6.10).
- **Native Bibliotheken aus `DLL_PATH`** (Spec 15, ab M10): Import-Bibliothek bzw. Verweis auf die `.so` wie oben.
  Ob und wie eine Bibliothek mit Ordner neben das Programm kopiert wird, legt die Spec im Stand `fe3eea1` nicht fest;
  Java-Entwurf 4.1 (Zeile `DLL_PATH`) enthält dazu eine freigegebene Regel; nach L2 (Antwort A) gilt sie hier. Was
  sie für eine `.so` unter Linux bedeutet, ist eine Sprachfrage nach Abschnitt 4, vor M10.

### 6.9 Laufzeit und Standardbibliothek

- **Laufzeit-Einstieg, vorläufig bis M10:** Der Compiler erzeugt den Einstieg als LLVM-IR. Windows: `main`
  aufrufen, das Ergebnis an `ExitProcess` geben. Linux: eigener Einstieg, der `main` aufruft und das Ergebnis an
  `exit` der libc gibt. Ab M5 bereitet er `main(argc, argv)` vor, nach den Regeln der Spec für beide Ziele
  (Spec 5.3). Eingebaute Hilfsfunktionen (Liste in Arbeitsplan Teil 2.7) rufen unter Windows `kernel32.dll` und
  unter Linux die libc auf. M10 ersetzt sie durch `import_from`, soweit möglich.
- **Standardbibliothek** in i++ unter `stdlib/` (darin der Ordner `std/` und die Datei `std.ipp`). Die
  Installation von `ippc` legt sie in `<Installation>/stdlib/` ab (`<Installation>` ist ein Platzhalter für den
  Installationsordner).

### 6.10 Treiber

- Ein Kommandozeilenprogramm `ippc`:

  `ippc <Quellordner> -o <Ausgabedatei> [--target=win|linux] [--emit=ir|asm|obj|exe] [-O0|-O1|-O2] [--stdlib <Pfad>] [--path <Ordner>] [--sysroot <Ordner>]`

  **Klarstellung:** In dieser Zeile heißt `[ … ]` "optional" und `|` "eine Wahl zwischen den Möglichkeiten".
  Beides tippt man nicht mit. `<Quellordner>`, `<Ausgabedatei>`, `<Pfad>` und `<Ordner>` sind Platzhalter.
- Ohne `--target` gilt das System, auf dem `ippc` läuft (Linux ergibt `linux`, Windows ergibt `win`). Ohne
  `--emit` gilt `exe`, ohne `-O…` gilt `-O0`. `-o` ist Pflicht. `--path` darf mehrmals stehen; gesucht wird in der
  Reihenfolge der Kommandozeile, der erste Treffer gilt.
- Jeder relative Pfad auf der Kommandozeile gilt relativ zum Arbeitsordner, in dem `ippc` gestartet wird. Ohne
  `--stdlib` gilt `<Installation>/stdlib/`.
- `ippc` schreibt Fehler und Warnungen auf die Fehlerausgabe, je eine Zeile `<Datei>:<Zeile>: <Meldung>`.
  `<Meldung>` beginnt mit einem Präfix aus Abschnitt 9. Exit-Code 0 ohne Fehler (Warnungen zählen nicht), 1
  bei Fehlern im Programm, 2 bei falschen Kommandozeilen-Argumenten, 3 bei einem Fehler des Compilers, der über
  `llvm::report_fatal_error` gemeldet wird (Abschnitt 9). **Klarstellung:** Eine fehlgeschlagene Assertion in LLVM
  oder im Compiler bricht den Prozess mit `abort()` ab; dafür legt dieser Entwurf keinen Exit-Code fest.
- **Bis M3** ist `ippc` das Programm aus `src/main.cpp` (Umgebungs-Test aus der Einrichtung). M3 ersetzt es durch
  den Treiber.

## 7. Tests

- **Phasen-Tests:** Das Testgerüst liest die `.ipp`-Dateien unter
  `external/CompilerInfrastructure/src/test/resources/ipp/` und prüft sie nach der Test-README: Ordner `valid/` und
  `invalid/<Phase>/`, Phasen in der Reihenfolge Lexer, Präprozessor, Parser, Analyzer, Markierungen
  `// expect-error` und `// expect-warning`, Etappe der Datei, Gründe für das Überspringen.
- **Unterschiede zur Test-README** (sie beschreibt die Java-Version):
  1. Die Datei der aktuellen Etappe ist `tests/current-stage.txt` dieses Repositorys.
  2. **Leerraum:** Überall, wo die Test-README sich auf Javas `String.strip()` bezieht (Abschnitte *The current stage*,
     *The stage of a `.ipp` file* und *Markers*), sind mit Leerraum genau diese Zeichen gemeint (die Zeichen, für die
     Javas `Character.isWhitespace` wahr ist): U+0009 bis U+000D, U+001C bis U+001F, U+0020, U+1680, U+2000 bis U+2006,
     U+2008 bis U+200A, U+2028, U+2029, U+205F und U+3000 (alle Bereiche mit beiden Grenzen). U+00A0, U+2007 und U+202F
     gehören nicht dazu.
  3. Statt "`UnsupportedOperationException("TODO: …")`" gilt: Eine Stufe, die noch nicht gebaut ist, meldet das dem
     Testgerüst; jeder Test dieser und jeder späteren Phase wird mit dem Grund `phase <Name> is not built yet`
     übersprungen (`<Name>` ist ein Platzhalter für die erste Phase, die nicht gebaut ist). Die Reihenfolge der
     Prüfungen steht in Unterschied 7.
  4. Die Umgehung des Präprozessors für Dateien ohne Direktiven (Test-README, *Phases that do not exist yet*) gibt es
     hier nicht, weil der Präprozessor (M2) vor dem Parser (M3) gebaut wird.
  5. Statt "Java test" mit `@Stage` gilt die Regel für Einheitentests aus Abschnitt 5.
  6. Zu den Gründen für das Überspringen (Test-README, *Reasons for skipping a test*) kommen die Gründe (d) bis (f)
     unten, *Was "grün" heißt*.
  7. **Reihenfolge der Prüfungen** eines Phasen-Tests: zuerst Grund (e), dann der Kopfkommentar (ungültig: Test
     schlägt fehl), dann (a), dann nur unter `invalid/` die Markierungen (keine: Test schlägt fehl, Unterschied 9,
     (g6)), dann (b), dann (c). Der erste Grund, der zutrifft, wird gemeldet. Für einen
     End-to-End-Test: (e), Kopfkommentar, (a), (c), (d), (f). So lässt sich auch eine Datei mit ungültigem
     Kopfkommentar über einen Eintrag nach Abschnitt 3.1, Punkt 3 überspringen.
  8. Der Abschnitt *Where an error is reported* der Test-README sagt von sich, er stehe noch nicht in der Spec. Im
     Stand `fe3eea1` legt die Spec die Zeile für einen Teil seiner Fälle aber selbst fest (z.B. Spec 10.1, 10.3, 10.4,
     10.6); dort gilt die Spec. Nur für diese Fälle steht die Zeile allein in der Test-README:
     - eine unbeendete Zeichenkette, ein unbeendeter Textblock oder ein unbeendetes Zeichen-Literal;
     - ein unbeendeter Block-Kommentar;
     - ein `goto`, das eine Regel verletzt;
     - ein fehlendes `return` (in einer Funktion und in einem Lambda);
     - eine doppelte Deklaration, außer in den Fällen, für die Spec 10.1 oder Spec 12.3 die Zeile selbst nennt;
     - ein nie geschlossenes `#ifdef`, `#ifndef` oder `#switch-start`;
     - ein doppelt definiertes Makro.

     Für diese Fälle gilt die Test-README nach L2 (Antwort A), bis sie in der Spec stehen.
  9. **Lesart des Testgerüsts** (Festlegung des Bauenden vom 24.12.2026 nach dem Vorbild des Testgerüsts der
     Java-Version, `external/CompilerInfrastructure/src/test/java/org/example/compiler/frontend/ipp/IppSourceFileTest.java`
     und `external/CompilerInfrastructure/src/test/java/org/example/compiler/testing/Stages.java`; Grund: beide
     Compiler sollen dieselben Testdateien gleich lesen). Genau diese Regeln:
     - (g1) Eine Zeile im Kopfkommentar, die nur aus Leerraum (Unterschied 2) besteht, gilt als leer und beendet den
       Kopfkommentar nicht.
     - (g2) Leerraum hinter der Etappe in der Etappenzeile wird entfernt: `// stage: M1 ` hat die Etappe M1.
     - (g3) U+FEFF ist kein Leerraum. Beginnt eine Datei mit den Bytes `EF BB BF`, endet der Kopfkommentar vor ihrer
       ersten Zeile; es gibt also keine Etappenzeile, und der Test schlägt fehl wie bei jedem ungültigen
       Kopfkommentar.
     - (g4) Ist eine `.ipp`-Datei kein gültiges UTF-8, schlägt jeder ihrer Tests fehl, an der Stelle der Prüfung des
       Kopfkommentars (Unterschied 7). Ist `tests/current-stage.txt` kein gültiges UTF-8, enthält sie keine gültige
       Etappe; jeder Test, der sie braucht, schlägt fehl.
     - (g5) In einer Datei unter `valid/` werden Warnungen nie verglichen, auch nicht bei einer Markierung
       `// expect-warning`.
     - (g6) Eine Datei unter `invalid/` ohne `// expect-error` und ohne `// expect-warning` lässt jeden ihrer
       Phasen-Tests fehlschlagen (Stelle in der Reihenfolge: Unterschied 7).

     Außer den Unterschieden 1 bis 8 sind genau diese Punkte bewusst anders als in der Java-Version:
     - (g7) Für eine Datei unter `invalid/<Phase>/` gibt es vier Phasen-Tests, einen je Phase. Nur der Test der Phase
       `<Phase>` vergleicht die Markierungen (Fehler und Warnungen, Test-README, *Markers*), und zwar mit den
       Meldungen aller Phasen vom Lexer bis `<Phase>`. Für jeden der vier Tests gilt: Meldet eine Phase vor der, die
       er prüft, einen Fehler, wird er nach Grund (b) übersprungen. Für jeden der drei anderen Tests gilt, wenn
       Unterschied 7 ihn weder überspringt noch fehlschlagen lässt: Er besteht, wenn die Phase, die er prüft, keinen
       Fehler meldet; sonst schlägt er fehl. Warnungen vergleicht er nicht. Beispiel (ab M1):
       `lexer:invalid/analyzer/unused_label.ipp` besteht, wenn der Lexer keinen Fehler meldet, auch wenn die Datei
       `// expect-warning` enthält.
     - (g8) Meldet in einem Test einer Datei unter `valid/` eine Phase vor der geprüften einen Fehler, schlägt der
       Test fehl, an der Stelle von Grund (b) in der Reihenfolge aus Unterschied 7, also vor Grund (c). Grund (b)
       selbst gilt nur unter `invalid/`.
     - (g9) Auch eine `.ipp`-Datei in einem Unterordner von `valid/` oder `invalid/<Phase>/` bekommt vier
       Phasen-Tests und wird wie eine Datei direkt in diesem Ordner geprüft. Eine `.ipp`-Datei an jeder anderen Stelle
       unter `invalid/` (z.B. `invalid/x.ipp`) lässt jeden ihrer vier Phasen-Tests fehlschlagen, an der Stelle der
       Prüfung des Kopfkommentars (Unterschied 7). Die Java-Version liest weder Dateien in Unterordnern noch Dateien
       an anderer Stelle unter `invalid/`. Eine Datei an anderer Stelle soll hier auffallen, deshalb schlagen ihre
       Tests fehl. Im Stand `fe3eea1` gibt es keine Datei der beiden Arten.
     - (g10) Kein Phasen-Test hat ein eigenes Zeitlimit.
- **Ziel der Phasen-Tests:** wie in der Test-README, `Target` = `win`, `Arch` = `x86_64`, weil die Testdateien dafür
  geschrieben sind.
- **Jede Prüfung ist ein CTest-Test.**
  - Ein Phasen-Test ist ein Paar aus Datei und Phase und heißt `<Phase>:<Pfad relativ zu ipp/>`, z.B.
    `lexer:valid/arrays.ipp`. Ein übersprungener Phasen-Test endet mit dem Exit-Code 77 (CTest-Eigenschaft
    `SKIP_RETURN_CODE`) und schreibt den Grund auf die Standardausgabe. Dasselbe gilt für End-to-End-Tests.
  - Jeder GoogleTest-Test ist ein eigener CTest-Test (`gtest_discover_tests`). Ein mit `GTEST_SKIP` übersprungener
    Test erscheint in CTest als *Skipped*.
  - Ein Test, der eine Voraussetzung nicht findet (z.B. Wine), wird angelegt und übersprungen, nicht weggelassen.
  - Die CTest-Eigenschaft `DISABLED` wird nicht benutzt.
- **End-to-End-Tests** (`run/`, ab M3): Markierungen `// expect-exit` und `// expect-output` und ihr Vergleich wie
  Java-Entwurf 7, Punkt *End-to-End-Tests*. Jedes Programm läuft auf **beiden** Zielen, je mit `-O0` und `-O1`. Der
  Test heißt `run-<Ziel>-<Optimierung>:<Pfad>`; dabei ist `<Ziel>` `win` oder `linux` und `<Optimierung>` `O0` oder
  `O1`. Beispiel: `run-linux-O1:run/stack_overflow.ipp`, `run-win-O0:run/stack_overflow.ipp`.
  - **Windows:** Erwartet wird der Wert aus `// expect-exit`, die unteren 32 Bit als `i32` (Spec 5.3). Weil Wine den
    Exit-Code an einen Linux-Prozess nur mit 8 Bit weitergibt, startet ein Start-Programm unter Wine das
    Testprogramm, wartet auf sein Ende und schreibt den vollen 32-Bit-Code als Dezimalzahl in eine Datei, deren Pfad
    das Testgerüst ihm als erstes Argument gibt. Das Testprogramm erbt Standardeingabe, Standardausgabe und
    Fehlerausgabe des Start-Programms unverändert, damit `// expect-output` seine Ausgabe vergleicht. Das
    Start-Programm ist ein Windows-Programm, das das Testgerüst selbst mit LLVM und lld erzeugt (`CreateProcessW`,
    `WaitForSingleObject`, `GetExitCodeProcess`). **Klarstellung:** Am 24.12.2026 nachgewiesen: Ein Kindprozess mit
    dem Exit-Code 1147 ergibt unter Wine für den Linux-Aufrufer 123, `GetExitCodeProcess` im Windows-Elternprozess
    unter Wine liefert 1147.
  - **Linux:** Erwartet werden die unteren 8 Bit dieses Werts, als Zahl von 0 bis 255 (beide eingeschlossen), weil
    die Spec (Spec 5.3) unter Linux nur diese 8 Bit an den Aufrufer gibt. Beispiel: `// expect-exit: -1` erwartet
    unter Linux 255. Gegenbeispiel: Ein Vergleich mit -1 schlägt unter Linux immer fehl.
  - Enthält ein Programm `#switch-start Target`, läuft es nur für `win`, weil seine Markierungen für dieses Ziel
    geschrieben sind; unter Linux wird es nach Grund (f) übersprungen. Im Stand `fe3eea1` enthält kein Programm
    unter `run/` eine solche Direktive.
- **Eigene End-to-End-Tests:** Einziger eigener `.ipp`-Test ist der Durchstich-Test `tests/run/return_42.ipp` mit genau
  dem Programm aus Abschnitt 5, Zeile M3, `// stage: M3` und `// expect-exit: 42`. Er wird wie ein Programm unter `run/`
  geprüft; seine Tests heißen `run-<Ziel>-<Optimierung>:tests/run/return_42.ipp`. Er ist nötig, weil das Submodul kein
  solches Programm enthält.
- **`programs/`:** ab M7 nach der Test-README, Abschnitt *Programs made of several modules*.
- **Einheitentests** (GoogleTest) für Bausteine mit genau bekannten Ergebnissen, z.B. Token-Arten und
  Token-Inhalte des Lexers je Regel aus Spec 2, Name Mangling, den Aufruf von lld.
- **Bekannte Test-Abweichungen:** Die Datei `tests/known-deviations.txt` hat je Zeile einen Eintrag
  `<Testname>` TAB `<Grund>` TAB `Arbeitsplan 2.5, Nr. <n>` (TAB ist das Zeichen U+0009). Leere Zeilen und Zeilen,
  die mit `#` beginnen, werden ignoriert. Ein Test mit Eintrag wird mit dem Grund
  `known deviation: <Grund>` übersprungen. Einträge gibt es nur für Phasen-Tests und End-to-End-Tests, nicht für
  GoogleTest-Tests. Ein Eintrag, zu dem es keinen Test gibt, und eine Zeile in falschem Format lassen den CTest-Test
  `known-deviations` fehlschlagen; das Konfigurieren mit CMake schlägt dadurch nicht fehl. Ein Eintrag verweist auf
  Arbeitsplan Teil 2.5 oder, für einen Test, der von einer offenen Frage abhängt, auf Teil 2.1
  (`Arbeitsplan 2.1, L<n>` oder `Arbeitsplan 2.1, S<n>`).
  Beispiel: `lexer:invalid/lexer/foo.ipp` TAB `stage line missing` TAB `Arbeitsplan 2.5, Nr. 1`.
  Gegenbeispiel: `lexer:invalid/lexer/foo.ipp stage line missing` (Leerzeichen statt TAB, kein Verweis) lässt
  `known-deviations` fehlschlagen.
- **Was "grün" heißt:** Kein Test schlägt fehl, und kein Test wird übersprungen, außer
  - (a) wegen der Etappe,
  - (b) weil eine frühere Phase in einer `invalid/`-Datei Fehler meldet (Test-README, *Reasons for skipping a test*),
  - (c) weil die Stufe noch nicht gebaut ist, bis zu der Etappe, die sie baut,
  - (d) weil Wine fehlt (nur Tests, die ein Windows-Programm ausführen),
  - (e) wegen eines Eintrags in `tests/known-deviations.txt`,
  - (f) weil ein Programm unter `run/` `#switch-start Target` enthält (nur Linux).
- **Meldeform:** Ein Ergebnis wird als "N ausgeführt / M übersprungen / K fehlgeschlagen" gemeldet.
  - M ist die Zahl der Einträge mit "(Skipped)" unter "The following tests did not run" in der Ausgabe von `ctest`.
  - K ist die Zahl der Einträge unter "The following tests FAILED", einschließlich "(Not Run)".
  - N ist die Gesamtzahl aus "… out of `<Zahl>`" minus M; N zählt also die fehlgeschlagenen Tests mit. N + M ist die
    Gesamtzahl.

  Beispiel: 10 Tests, davon 2 übersprungen und 1 fehlgeschlagen, ergeben "8 ausgeführt / 2 übersprungen /
  1 fehlgeschlagen". **Klarstellung:** `ctest` zählt übersprungene Tests in seiner Zeile "… tests passed" als
  bestanden; diese Zeile ergibt keine der drei Zahlen. **Klarstellung:** N enthält auch die Tests mit "(Not Run)",
  obwohl sie nicht gelaufen sind; sie stehen zugleich in K. Anders als in der Regeldatei der Java-Version zählt N
  hier also nicht nur Tests, die wirklich gelaufen sind.

## 8. Was dem Bauenden überlassen bleibt

Genau diese Punkte, dazu jede Einzelheit, die dieses Dokument nicht festlegt. Keiner von ihnen darf etwas ändern,
das man von außen sieht: ob ein Programm angenommen oder abgelehnt wird, ob es Warnungen gibt, auf welcher Zeile
Fehler und Warnungen stehen, Ausgabe (außer dem Wortlaut einer Laufzeitmeldung, Punkt 4) und Exit-Code des
übersetzten Programms.

1. die Aufteilung in Hilfsklassen innerhalb einer Stufe bzw. eines Analyzer-Schritts, und deren Namen
2. das Format der Name-Mangling-Namen (dokumentiert in Arbeitsplan Teil 2.6)
3. die Reihenfolge der Arbeit innerhalb einer Etappe
4. der Wortlaut von Compiler-Meldungen (Präfix nach Abschnitt 9, Zeilenformat nach Abschnitt 6.10) und von
   Laufzeitmeldungen auf der Fehlerausgabe

## 9. Code-Stil

- C++20. Formatierung nach `.clang-format` im Wurzelordner:
  - 2 Leerzeichen Einrückung;
  - `if(`, `for(`, `while(`, `switch(` ohne Leerzeichen vor der Klammer;
  - `else` auf einer neuen Zeile nach `}`;
  - die öffnende `{` am Ende der Zeile;
  - jeder Rumpf von `if`, `else`, `for`, `while` und `do` steht in `{ … }`, auch wenn er nur eine Anweisung hat;
    Ausnahme: `else if`;
  - höchstens 120 Zeichen je Zeile.

  Beispiel: `if(count == 0) {` … `}`, darunter auf eigener Zeile `else {`. Gegenbeispiel: `if (count == 0) return;`.
- Namen: Typen und Enumeratoren in `PascalCase`, Funktionen, Variablen und Mitglieder in `camelCase`, Konstanten in
  `UPPER_CASE`.
  Je Hauptklasse ein Paar `PascalCase.h` / `PascalCase.cpp`. Beispiel: Klasse `TokenReader` in `TokenReader.h`.
  Gegenbeispiel: `token_reader.h`.
- Daten als einfache `struct` mit `const`-Mitgliedern, wo möglich; Implementierungen als `final`-Klassen.
- Knotenarten von AST und Tokens als `enum class`; ein `switch` darüber hat keinen `default`-Fall, und der Build
  setzt `-Werror=switch`, damit ein vergessener Fall ein Übersetzungsfehler ist.
- Fehler im i++-Programm werden als Meldungen gesammelt (`DiagnosticReporter`), nicht als Ausnahme geworfen. Ein
  Fehler des Compilers selbst endet mit `llvm::report_fatal_error`; der Treiber setzt dafür mit
  `llvm::install_fatal_error_handler` einen Handler, der die Meldung schreibt und den Prozess selbst mit `exit(3)`
  beendet (Abschnitt 6.10); kehrte er zurück, endete LLVM den Prozess mit 1.
- Meldungen auf Englisch mit dem Präfix der Stufe, z.B. `"[Lexer] : " + message`. Die Präfixe:
  - `[Lexer]`, `[Preprocessor]`, `[Parser]`, `[Analyzer]`;
  - `[IRGen]`, `[Passes]`, `[Codegen]`, `[Linker]`;
  - `[Driver]` für den Treiber.
- Jeder neue Typ der obersten Ebene im Hauptcode bekommt einen englischen Doku-Kommentar (`///`): ein Satz zum Zweck,
  danach ein Abschnitt **Sources** mit den Quellen (z.B. Spec-Abschnitt, Test-README, Entwurf,
  LLVM-Dokumentation, Formatbeschreibung), auf denen er beruht. Das gilt auch für die Typen unter `tests/` (z.B. das
  Testgerüst). Verschachtelte Typen bekommen einen kurzen englischen Kommentar ohne den Abschnitt *Sources*.
- **Sprache** (Entscheidung des Besitzers, L4 Punkt 4): Alle Kommentare in `.cpp`- und `.h`-Dateien unter `src/` und
  `tests/` sind englisch. Englisch sind auch: Meldungen, Namen im Code, Kommentare in `.ipp`-Dateien, Kommentare in
  `.cmake`-Dateien und `CMakeLists.txt` und Commit-Nachrichten. Ein einzelner GoogleTest-Test braucht keinen
  Kommentar; sein Name sagt, was er prüft (Abschnitt 9.1, Regel 10). Beispiel:
  `/// Reads the current stage from tests/current-stage.txt.` Gegenbeispiel: `/// Liest die aktuelle Etappe.`
- Die Regeln dieses Abschnitts prüft `clang-tidy`, soweit Abschnitt 9.1, *Prüfung*, es nennt; jeden anderen Punkt dieses
  Abschnitts prüft der Prüfer jeder Aufgabe.

### 9.1 Clean Code

**Herkunft:** Die Regeln 1 bis 12 hat der Besitzer am 16.12.2026 für die Java-Version gewählt, mit den Zahlenwerten
und den zwei Ausnahmen von Regel 2 (Verteiler und längere Funktion nach Absprache); Regel 11 ist sein "SRP für
Methoden", Regel 12 sein "OCP" mit "sinnvoll nutzen, nicht stur" (Wortlaut: Fragen-Dokument, Q1). Festlegungen des
Bauenden nach dem Auftrag des Besitzers vom 24.12.2026 ("Nutze Clean code regeln nach sinnvollem ermessen") sind:
- die Übertragung auf C++ (z.B. `struct` statt Record, `const` statt `final`, Regel 9 auch für lokale Variablen);
- die Zählweisen, die Form der Ausnahmen, die Gleitkommawerte `0.0`, `1.0` und `-1.0` in Regel 7 und die Ausnahme
  von Regel 7 für Testcode;
- die Prüfung mit `clang-tidy`. Für Java hatte der Besitzer "Frage 6 B" gewählt, gezeigt als "eine eigene
  automatische Prüfung im Projekt statt Checkstyle" (Q1). Für dieses Repository hat er am 24.12.2026 `clang-tidy`
  mit Skript zugestimmt (Fragen-Dokument, Frage 2 der zweiten Runde).

Die Regeln gelten für jede `.cpp`- und `.h`-Datei unter `src/` und `tests/` dieses Repositorys, außer unter
`tests/clean-code/samples/` (*Prüfung* unten). Für `.cmake`-Dateien und `CMakeLists.txt` gelten nur die Regeln 1, 6
und 8.

1. **Namen sprechend:** Ein Name sagt, wofür die Variable, Funktion oder Klasse steht; ein Leser ohne Kontext
   versteht ihn ohne Kommentar. Ein Name aus einem oder zwei Zeichen ist nur erlaubt für Schleifenzähler (`i`, `j`),
   Template-Parameter (`T`, `U`) und den Parameter eines Lambdas, dessen Rumpf eine Zeile hat. Eine Abkürzung ist nur
   erlaubt, wenn sie in der Spec oder in der Dokumentation von LLVM als Begriff steht, z.B. `AST`, `IR`, `SSA`.
   Beispiel: `tokenStart`. Gegenbeispiel: `ts`, `tknStrt`.
2. **Kurze Funktionen:** höchstens **45 Zeilen** Rumpf. Gezählt werden die Zeilen zwischen der Zeile mit der
   öffnenden `{` des Rumpfs und der Zeile mit seiner schließenden `}`, beide nicht mitgezählt; Leer- und
   Kommentarzeilen zählen mit, ebenso die Zeilen eines Lambdas im Rumpf. Beispiel: `{` auf Zeile 10 und `}` auf
   Zeile 56 ergeben 45 Zeilen und sind erlaubt. Gegenbeispiel: `}` auf Zeile 57 ergibt 46. Ausnahmen:
   - **Verteiler:** eine Funktion, deren Rumpf aus einem `switch` und höchstens einer Anweisung danach besteht (z.B.
     `llvm_unreachable(…)`, damit kein Pfad ohne `return` bleibt). Im `switch` besteht jeder Fall aus einer oder
     mehreren Marken `case …:` und genau einer Anweisung, die kein Block `{ … }` ist. Direkt über der Zeile mit dem
     Namen der Funktion steht `// NOLINTNEXTLINE(readability-function-size): dispatcher`. Beispiel:
     `case TokenKind::Plus: return "+";`. Gegenbeispiel: ein Fall mit zwei Anweisungen.
   - **Freigabe:** eine Funktion, für die der Besitzer eine größere Länge freigegeben hat. Direkt über der Zeile mit
     dem Namen der Funktion steht
     `// NOLINTNEXTLINE(readability-function-size): length approved by the owner on <Datum>: <Grund>` (`<Datum>` im
     Format `TT.MM.JJJJ`, `<Grund>` auf Englisch), und dieselbe Freigabe steht in Arbeitsplan Teil 2.3. Hält der Bauende
     eine längere Funktion für sinnvoll, legt der Controller das dem Besitzer sofort vor; bis zur Antwort arbeitet der
     Bauende an anderen Teilen. Beispiel:
     `// NOLINTNEXTLINE(readability-function-size): length approved by the owner on 05.01.2027: escape sequences`.
     Gegenbeispiel: dasselbe ohne Eintrag in Teil 2.3.
3. **Verschachtelung:** höchstens **3 Ebenen**. Der Rumpf der Funktion ist Ebene 0. Jeder Block `{ … }` darin liegt
   eine Ebene tiefer als der Block, der ihn enthält:
   - der Rumpf eines `if`, `else`, `for`, `while` oder `do`;
   - der Rumpf eines `switch`, `try` oder `catch`;
   - ein Fall-Block `case …: { … }`, der Rumpf eines Lambdas und ein Block ohne Anweisung davor.
   Ein Block auf Ebene 4 ist ein Verstoß; der innere Teil wird eine Hilfsfunktion.
   Beispiel: `for(…) { if(…) { while(…) { … } } }` im Rumpf einer Funktion hat die Ebenen 1, 2 und 3.
   Gegenbeispiel: ein weiteres `if(…) { … }` im Rumpf des `while` liegt auf Ebene 4.
4. **Parameter:** höchstens **4** je Funktion, Konstruktor oder Lambda, sonst eine `struct`. **Kein
   Schalter-Parameter:** Ein Parameter vom Typ `bool` kommt in keiner Bedingung der Funktion vor. Bedingung heißt:
   die Bedingung eines `if`, `while`, `for`, `do … while` oder Bedingungsoperators `?:`, und jeder Operand von
   `&&`, `||` und `!` darin.
   Einen `bool`-Parameter an eine andere Funktion weiterzugeben oder zu speichern ist erlaubt. Beispiel:
   `void emit(const Instruction& instruction, Detail detail)` mit `enum class Detail { Short, Verbose };`.
   Gegenbeispiel: `void emit(const Instruction& instruction, bool verbose)` mit `if(verbose) { … }`.
5. **Eine Aufgabe je Klasse:** Eine Klasse hat genau einen Zweck, den ihr Doku-Kommentar in einem Satz nennt.
   Höchstens **500 Zeilen** je Datei (`.h` und `.cpp` je für sich). Beispiel: "Liest Tokens aus einem Quelltext."
   Gegenbeispiel: "Liest Tokens und prüft die Typen."
6. **Keine Wiederholungen:** Fünf oder mehr aufeinanderfolgende Zeilen, die an zwei Stellen gleich sind, werden
   zusammengeführt. Gleich heißt: nach dem Entfernen von Leerraum am Anfang und Ende jeder Zeile Zeichen für Zeichen
   gleich; leere Zeilen, Zeilen, die nur aus Klammern bestehen, `#include`-Zeilen und Zeilen, die mit `namespace`
   beginnen, werden vor dem Vergleich entfernt und unterbrechen keine Folge. Beispiel: Zwei gleiche
   Fehlerblöcke werden eine Hilfsfunktion. Gegenbeispiel: dieselben fünf Zeilen in zwei Funktionen.
7. **Keine magischen Zahlen:** Eine *Konstante* ist eine Variable mit `constexpr` oder `const` und einem Namen in
   `UPPER_CASE` (Abschnitt 9). Zahl-Literale (ganze Zahlen und Gleitkommazahlen) außer `0`, `1`, `-1`, `0.0`, `1.0`
   und `-1.0` stehen nur als ganzer Startwert einer Konstante, als Element einer Tabelle, die der ganze Startwert
   einer Konstante ist (`{ … }`), oder als Startwert eines Enumerators. `#define` für Zahlen gibt es nicht.
   Zeichen-Literale wie `'0'` sind keine Zahlen. Unter `tests/` gilt diese Regel nicht.
   Beispiel: `constexpr int EXIT_RUNTIME_ERROR = 70;`. Gegenbeispiel: `return 70;`, `const auto bytes = count * 8;`,
   `#define EXIT_RUNTIME_ERROR 70`.
8. **Kommentare** erklären das Warum, nicht das Was. Kein auskommentierter Code. Ein `TODO` nur mit Verweis auf eine
   Frage oder Etappe (`L3`, `M4`). Beispiel: `// The spec counts UTF-16 units here (spec 8.5).` Gegenbeispiel:
   `// increment i`.
9. **Unveränderliche Daten:** Mitglieder und lokale Variablen sind `const`, wo sie nach dem Anlegen nicht mehr
   geändert werden. Beispiel: `const auto tokenCount = tokens.size();`. Gegenbeispiel: `auto tokenCount = …;` ohne
   spätere Änderung.
10. **Tests:** Ein Test prüft genau ein Verhalten, und sein Name sagt welches. Beispiel:
    `unterminatedStringIsLexerError`. Gegenbeispiel: `lexerWorks`.
11. **Eine Aufgabe je Funktion (SRP):** Eine Funktion erledigt genau eine Aufgabe, und ihr Name nennt sie. Lässt
    sich ihr Zweck nur mit "und" beschreiben, wird sie geteilt. Beispiel: `readNumber`. Gegenbeispiel: eine
    Funktion, die "das Token liest und den Fehler meldet".
12. **Offen für Erweiterung (OCP), sinnvoll und nicht stur:** Ein neuer Baustein derselben Art (ein Schritt des
    Analyzers, eine Ausgabeart des Treibers) kommt als neue Klasse hinter eine vorhandene Schnittstelle. Bestehende
    Klassen ändern sich dafür nur an der einen Stelle, die den Baustein anmeldet. **Ausnahme:** Die `enum class` der
    Knotenarten (Abschnitt 9) werden mit vollständigem `switch` verarbeitet; ein neuer Fall ändert dort jeden
    `switch`. Keine Besucher-Klassen nur, um das zu vermeiden. Beispiel: `--emit=asm` als neue Klasse
    `AsmEmitter : Emitter`, angemeldet in einer Liste. Gegenbeispiel: ein neues `if` in jeder Funktion des Treibers.

**Prüfung:**
- **Automatisch:** Der CTest-Test `clean-code` lässt `clang-tidy` aus der Flatpak-Installation von CLion
  (`/app/extra/clion/bin/clang/linux/x64/bin/clang-tidy` in der Sandbox; am 24.12.2026 Version 22.0.0git aus CLion
  2025.3.3) mit der Konfiguration `.clang-tidy` über jede `.cpp`-Datei unter `src/` und `tests/` laufen, mit
  `HeaderFilterRegex` für die `.h`-Dateien unter `src/` und `tests/`. Dazu prüft ein Skript die folgenden Punkte.
  Ein Verstoß lässt den Test fehlschlagen.
  - `readability-function-size` mit `LineThreshold` = 46, `NestingThreshold` = 4 und `ParameterThreshold` = 4 prüft
    Regel 2, 3 und 4 (Anzahl, ohne Lambdas). **Klarstellung:** `clang-tidy` zählt `}`-Zeile minus `{`-Zeile, also
    eine Zeile mehr als Regel 2, und den Rumpf als erste Ebene, also eine Ebene mehr als Regel 3. Die Werte 46 und 4
    ergeben deshalb genau die Grenzen 45 und 3.
  - `readability-magic-numbers` mit `IgnoredIntegerValues` = `1`, `IgnoredFloatingPointValues` = `0.0;1.0`,
    `IgnoreBitFieldsWidths` = `false` und `IgnorePowersOf2IntegerValues` = `false` prüft Regel 7. Für Dateien
    unter `tests/` ruft das Skript `clang-tidy` mit `--checks=-readability-magic-numbers` auf. **Klarstellung:**
    `clang-tidy` nimmt jede Zahl im Startwert einer `const`-Variable aus, auch `const auto bytes = count * 8;`, und
    sieht `#define` nicht; diese Fälle von Regel 7 beurteilt der Prüfer.
  - `readability-braces-around-statements` prüft die Klammerpflicht aus Abschnitt 9.
  - Das Skript prüft Regel 5 (Zeilen je Datei), dass jedes `NOLINTNEXTLINE(readability-function-size)` einen der
    zwei Texte aus Regel 2 trägt, dass jede Freigabe in Arbeitsplan Teil 2.3 steht und dass die
    Zeichenfolge `NOLINT` sonst nirgends vorkommt. Jedes Vorkommen in einer `.cpp`- oder `.h`-Datei unter `src/` und
    `tests/`, das nicht zu einer der zwei Zeilen aus Regel 2 gehört, ist ein Verstoß, auch in einem Wort (`XNOLINT`)
    und in einer Zeichenkette, weil `clang-tidy` die Zeichenfolge auch dort befolgt. Braucht ein Programm diesen Text,
    schreibt man `"NO" "LINT"`.
  - Das Skript meldet jede `.h`-Datei unter `src/` und `tests/`, die keine `.cpp`-Datei direkt oder indirekt
    einbindet, weil `clang-tidy` sie sonst nicht prüft. Für eine `.h`-Datei unter `src/` zählt nur eine `.cpp`-Datei
    unter `src/`, weil Regel 7 unter `tests/` nicht geprüft wird.
  - Beispiele für Verstöße, an denen sich die Prüfung selbst testet, liegen unter `tests/clean-code/samples/` mit
    der Endung `.cpp.sample`; die `.h`-Dateien der Beispiele liegen in `tests/clean-code/samples/include/`. Der
    ganze Ordner `tests/clean-code/samples/` ist vom Lauf über `src/` und `tests/` ausgenommen. Der Selbsttest prüft
    jede Datei `.cpp.sample` mit `-x c++` und der Konfiguration aus dem Wurzelordner (`--config-file=.clang-tidy`),
    also mit Regel 7. Ausnahme: Nennt ihre erste Zeile einen Pfad unter `tests/` (`… as tests/…`), wird sie wie eine
    Datei unter `tests/` geprüft, also ohne Regel 7.
- **Prüfer:** Diese Punkte beurteilt der Prüfer jeder Aufgabe; jeder Verstoß ist ein Fund der Schwere *Important*:
  - die Regeln 1, 6 und 8 bis 12;
  - Regel 4 für Schalter-Parameter und für Lambdas, Regel 5 für den Zweck;
  - Regel 7 für jede Zahl im Startwert einer `const`- oder `constexpr`-Variable, die keine Konstante ist (auch
    `const int width = 8;`), und für `#define`;
  - die Bedingung eines Verteilers (Regel 2);
  - die Regeln 3 und 4 in Funktionen mit `NOLINTNEXTLINE`, weil es dort auch diese Prüfungen abschaltet;
  - jeden Punkt aus Abschnitt 9, den `clang-tidy` nicht prüft (Formatierung, Namen, Doku-Kommentare, Präfixe …).
- Ein Wechsel der Version von CLion ist eine eigene Aufgabe: `clean-code` laufen lassen, Unterschiede eintragen.
- Bei Widerspruch zwischen einer Regel hier und Abschnitt 6 gilt Abschnitt 6.

## 10. Risiken

- **Umfang:** Das Projekt erstreckt sich über viele Sitzungen. Gegenmittel: der Durchstich M3 früh, danach kleine
  Etappen; der Arbeitsplan hält den Stand fest.
- **LLVM `main` ändert seine C++-Schnittstellen:** Der LLVM-Stand ist ein Entwicklungsstand (24.0.0git). Gegenmittel:
  LLVM wird nur mit einer eigenen Aufgabe aktualisiert; danach laufen alle Tests.
- **Spec und Java-Version ändern sich weiter:** Gegenmittel: das festgelegte Submodul (Abschnitt 3).
- **Viele offene Fragen in der Spec** (die Java-Version ist in ihrer Etappe M0). Gegenmittel: Abschnitt 3.1, Punkt 1
  und Abschnitt 4; was von einer offenen Frage abhängt, wird nicht gebaut.
- **LLVM-Optimierungen gegen die Spec:** LLVM nimmt für C und C++ Regeln an, die i++ nicht hat (z.B. Fortschritt von
  Schleifen, Endrekursion). Gegenmittel: Abschnitt 6.5 und 6.6; jeder End-to-End-Test läuft auch mit `-O1`.
- **Linux-Laufzeit:** Pfade von libc und Lader unterscheiden sich zwischen Systemen und der Flatpak-Sandbox.
  Gegenmittel: Option `--sysroot` und eine Festlegung in Aufgabe M3.
- **Ausgabe unter Linux:** Welche Kodierung `print` unter Linux schreibt, legt die Spec im Stand `fe3eea1` nicht
  fest. Das wird vor M5 geprüft (Arbeitsplan Teil 2.8).

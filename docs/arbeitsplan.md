# Arbeitsplan – LLVM-Compiler für i++

Stand: 26.12.2026 · Branch: `ipp-reference` des Repositorys `ippLang/ipp-llvm`

> **Art dieses Dokuments:** Arbeitsdokument im Sinn von Entwurf 3.2. Es legt **kein Sprachverhalten** fest.
> Verbindlich für die Sprache ist allein die Spec, für Ablauf, Architektur und Tests der Entwurf `docs/entwurf.md`
> (*der Entwurf*). Widerspricht dieser Plan dem Entwurf, gilt der Entwurf.
>
> **Schreibweise:** wie im Entwurf (Kopf, *Klarstellung zur Schreibweise*). *Entwurf 5* meint Abschnitt 5 des
> Entwurfs, *Spec 2.3* Abschnitt 2.3 der Spec, *L1* die Frage L1 im Fragen-Dokument `docs/fragen.md`. In Tabellen
> steht `\|` für das Zeichen `|`.

**Ziel:** den LLVM-Compiler nach dem Entwurf in den Etappen M0 bis M12 bauen. Dieser Stand plant M0, M1 und M2 im
Einzelnen. Die Aufgaben einer Etappe `M<n>` ab M1 schreibt der Controller am Ende der Etappe davor als eigenen Abschnitt in
Teil 3 (Etappen-Beschreibung, `AGENTS.md` 3); `<n>` ist ein Platzhalter für die Nummer.

---

## Teil 1 – Stand

| Was | Stand |
|---|---|
| Aktuelle Etappe | M1; fertig sind die Aufgaben M1.1 bis M1.4. Von M1.5 fehlt noch der Pull Request `ipp-m1` → `ipp-reference`; danach kommt M2. Die Nachricht jedes Commits der Etappe M1 nennt am Ende ihrer ersten Zeile die Aufgabe, z.B. `(M1.2)`. |
| Prüfberichte | außerhalb des Repositorys in `/run/media/richard/2TB/CompilerDevelopment/ipp-llvm-reviews/` |
| Datei der aktuellen Etappe | `tests/current-stage.txt` (Inhalt `M1`) |
| Fertige Etappen | M0 (am 25.12.2026 nach `ipp-reference` gemergt, `3b2f421`) |
| Submodul | `fe3eea1` (Branch `ipp-reference` der Java-Version, Commit vom 10.12.2026) |
| Freigabe des Entwurfs | erteilt am 24.12.2026; spätere Änderungen: L4, L5 und L6 (am 24.12.2026 beantwortet), L7 (am 25.12.2026 beantwortet), L9 und L10 (am 26.12.2026 beantwortet) |

---

## Teil 2 – Listen

### 2.1 Offene Fragen (Entwurf 4)

Offene LLVM-spezifische Fragen: keine.

Sprachfragen (Wortlaut im Fragen-Dokument): Der Besitzer hat S1 bis S18 am 25.12.2026 und S19 bis S28 und S33 am
26.12.2026 beantwortet; die übrigen sind offen. Die Antworten gelten vorab (L9). Jede Frage bleibt trotzdem in dieser
Liste, bis die Antwort in der Spec steht und das Submodul diesen Stand hat (Entwurf 3.1, Punkt 1). Die letzte Spalte
nennt bei S1 bis S19, was bis zum Ende von M1 noch nicht gebaut ist, und bei S20 bis S42, wo die Antwort gebraucht wird.
F210 und F211 stehen erst in PR #14 der Java-Version.

| Nr. | Thema | Antwort | Nummer in der Java-Version | was darauf wartet (genaue Fälle: Etappe M1 in Teil 3) |
|---|---|---|---|---|
| S1 | Ist `when` ein Schlüsselwort? | A | F137 Teil 5 | im Lexer nichts; ob `when` ein Name sein darf, prüft der Parser |
| S2 | Zeile eines Fehlers in einem Literal über mehrere Zeilen | B | F210 Teil 1 (nur Textblöcke) | die Zeile dieser Meldungen |
| S3 | Meldungen bei ungültigem UTF-8 | A | keine | Zeile und Anzahl dieser Meldungen |
| S4 | Weitere Fehler nach einem nicht geschlossenen String | A | F211 (nur Zeichen-Literale) | wo der Lexer danach weiterliest |
| S5 | Text hinter dem öffnenden `"""` | A | keine | wo der Lexer danach weiterliest |
| S6 | Unicode-Version für Buchstaben | A | keine | Buchstaben, die erst nach Unicode 15.0 dazukamen |
| S7 | Wie wird der Pfad zwischen `<` und `>` in `import` gelesen? | A | F206 Teil 2 | Pfade mit einem Lexer-Fehler wie `<geometry/3D.ipp>`, mit Leerraum, mit einem Kommentar oder mit einem Zeichen-Literal, String oder Textblock |
| S8 | Darf ein Tab vor einer Direktive stehen? | A | F84 | im Lexer nichts; ob der Tab erlaubt ist, prüft der Präprozessor |
| S9 | Darf ein Textblock oder ein String mit Zeilenfortsetzung in einer Direktive stehen? | A | keine | ein `\` am Zeilenende hinter einem solchen Literal |
| S10 | Was gilt für ein `_` direkt hinter dem Suffix `f`? | A | keine | die Meldung für `1f_a` |
| S11 | Zählt ein falsch geschriebenes Zahl-Literal als erstes Token seiner Zeile? | A | keine | ein `\` am Ende der Zeile `100_ #define X 5 \`; ob eine solche Zeile eine Direktive ist, prüft der Präprozessor |
| S12 | Ist eine Direktive erlaubt, wenn auf ihrer Zeile vorher ein Literal über mehrere Zeilen endet? | A | keine | ein `\` am Ende einer solchen Zeile; ob sie eine Direktive ist, prüft der Präprozessor |
| S13 | Wie viele Fehler gibt ein nicht geschlossenes Literal, das auf einer späteren Zeile noch einen Fehler enthält? | A | keine | die Meldungen für ein solches Literal |
| S14 | Ist `'''` ein leeres Zeichen-Literal und der Anfang eines zweiten oder ein einziges falsches Literal? | A | keine | `'''`, wenn der Rest der Zeile über das Zeilenende hinausgehen kann |
| S15 | Wo endet ein Zeichen-Literal mit einem `\` direkt vor dem Zeilenende? | A | keine | ein solches Zeichen-Literal |
| S16 | Wie viele Fehler gibt ein geschlossenes Literal mit Fehlern auf mehreren Zeilen? | A | keine | die Meldungen für ein solches Literal (Abbruch S2) |
| S17 | Was gilt, wenn in `import <…` auf derselben Zeile kein `>` steht? | A | F206 Teil 2 | ein solcher Pfad |
| S18 | Setzt ein `\` eine Zeile fort, die mit einem unbekannten Direktivennamen wie `#foo` beginnt? | A | keine | ein `\` am Ende einer solchen Zeile |
| S19 | Setzt ein `\` die Direktive fort, wenn es am Ende eines nicht geschlossenen Zeichen-Literals oder Import-Pfads steht? | A (für den Import-Pfad Folgerung des Bauenden) | keine | ein solches `\` (Abbrüche S14, S15 und S17) |
| S20 | Prüft der Compiler hinter einem `#error` weiter? | A | keine | Aufgabe M2.2 |
| S21 | Muss eine Direktive genau ihre Form haben? | A | keine | Aufgaben M2.2 und M2.3 |
| S22 | Was gilt für den Block hinter einem fehlerhaften `#ifdef` oder `#switch-start`? | A | keine | Aufgabe M2.2 |
| S23 | Darf ein Makro-Argument leer sein? | A und A | keine | Aufgabe M2.3 |
| S24 | Prüfen die späteren Stufen weiter, wenn eine frühere einen Fehler findet? | A | keine | Aufgabe M2.4; Treiber (M3) |
| S25 | Wird ein Makro in seinem eigenen Argument ersetzt? | A | keine | Aufgabe M2.3 |
| S26 | Wann werden Makros im Ersatztext ersetzt? | A | keine | Aufgabe M2.3 |
| S27 | Zählt ein Leerzeichen zwischen dem Makro-Namen und `(`? | A | keine | Aufgabe M2.3 |
| S28 | Welche Kommas trennen die Argumente eines Makros? | Teil 1 B, Teil 2 A | keine | Aufgabe M2.3 |
| S29 | Was gilt für ein Makro mit Parametern ohne `(` dahinter? | offen | keine | Aufgabe M2.3 |
| S30 | Was gilt für eine Direktive mitten in einem Makro-Aufruf und für einen Aufruf ohne `)`? | offen | keine | Aufgabe M2.3 |
| S31 | Auf welcher Zeile steht ein Fehler, wenn mehrere Zeilen beteiligt sind? | offen | keine | Aufgaben M2.2 und M2.3 |
| S32 | Welche Namen dürfen Makros und ihre Parameter haben? | offen | keine | Aufgaben M2.2 und M2.3 |
| S33 | Was ergibt ein Makro ohne Ersatztext im Code? | A | keine | Aufgabe M2.3 |
| S34 | Welche Fehler werden in einem weggelassenen Zweig gemeldet? | offen | keine | Aufgaben M2.2 und M2.3; Parser (M3) |
| S35 | Ist `#undef` eines unbekannten Namens ein Fehler? | offen | keine | Aufgabe M2.2 |
| S36 | Werden Makros in `#switch-start` und `#case` ersetzt? | offen | keine | Aufgaben M2.2 und M2.3 |
| S37 | Darf ein Import aus einem Makro kommen? | offen | keine | Aufgabe M2.3; Parser (M3) |
| S38 | Was bedeutet ein Direktivenname in einer fortgesetzten Zeile? | offen | keine | Aufgaben M2.2 und M2.3 |
| S39 | Randformen von `#switch-start` (F220) | offen | F220 | Aufgabe M2.2 |
| S40 | Was bewirkt eine fehlerhafte Direktive, wenn S22 nicht gilt? | offen | keine | Aufgaben M2.2 und M2.3 |
| S41 | Was liest der Parser an der Stelle eines fehlerhaften Makro-Aufrufs? | offen | keine | Aufgabe M2.3; Parser (M3) |
| S42 | Darf ein Argument im Ersatztext eines Makros durch das Einsetzen leer werden? | offen | keine | Aufgabe M2.3 |

Beantwortet am 24.12.2026, L7 und L8 am 25.12.2026, L9 und L10 am 26.12.2026 (Wortlaut im Fragen-Dokument):

| Nr. | Thema | Antwort |
|---|---|---|
| L1 | Einteilung der Fragen und Ablauf bei einer Sprachfrage | A und A (Entwurf 4) |
| L2 | Regeln aus Java-Entwurf 4.1 und der Test-README, die noch nicht in der Spec stehen | A: gelten wie die Spec, bis sie dort stehen |
| L3 | Ein Pull Request je Aufgabe oder je Etappe? | A: je Etappe |
| L4 | Zustimmung zu den Änderungen am Entwurf nach der Freigabe | A außer Punkt 4: Kommentare in C++-Dateien immer englisch |
| L5 | Nachtrag zu L4 und Lücken im Entwurf | A |
| L6 | Beginnt M1, bevor PR #14 der Java-Version gemergt ist? | B: ja; die Regel aus F35 Teil a gilt vorab |
| L7 | Sechs Einzelheiten, die L4 und L5 nicht genannt haben | A (25.12.2026) |
| L8 | Kopien und eigene Python-Skripte der Unteragenten außerhalb des Repositorys | A (25.12.2026): erlaubt (`AGENTS.md` 2.3) |
| L9 | Beginnt M2, bevor PR #14 der Java-Version gemergt ist, und was gilt dann schon? | B (26.12.2026): ja; die Antworten auf Sprachfragen und zwei Regeln aus PR #14 gelten vorab |
| L10 | Python 3 für alle Skripte unter `scripts/` | A (26.12.2026): ja (Entwurf 3, *Abhängigkeiten*) |

### 2.2 Verworfene Prüfer-Funde (`AGENTS.md` 2.2, Punkt 2)

| Fund | Begründung |
|---|---|
| Textprüfung 1 in M1.5 (`m15-textreview1.md`), G9: Der Kopf von `AGENTS.md` nennt den Stand 25.12.2026, obwohl die Datei danach geändert ist. | Der Kopf sagt selbst, dass Abschnitt 4 für diesen Tag gilt und wo der spätere Stand steht. Für diesen Tag stimmt Abschnitt 4. |

### 2.3 Freigegebene längere Funktionen (Entwurf 9.1, Regel 2)

In der Spalte *Funktion* steht die ganze Zeile, die im Quelltext direkt unter dem Freigabe-Kommentar steht, Zeichen für
Zeichen ohne die Leerzeichen am Anfang und Ende, in Backticks; das Zeichen `|` schreibt man dort als `\|`. Beispiel:
`Token Lexer::readEscape(const SourcePosition& start) {`. Gegenbeispiel: nur `readEscape`. Ändert sich diese Zeile, passt
der Controller den Eintrag an; die Freigabe selbst bleibt bestehen. In *Datei* steht der Pfad ab dem Wurzelordner des
Repositorys, z.B. `src/lexer/Lexer.cpp`. *freigegeben am* und *Grund* stehen Zeichen für Zeichen wie im Kommentar; ein
Grund beginnt und endet nicht mit einem Backtick.

| Datei | Funktion | freigegeben am | Grund |
|---|---|---|---|

Noch keine.

### 2.4 Stände des Submoduls (Entwurf 3, *Spec-Stand*)

| Commit | Datum des Commits | übernommen in Aufgabe | Bemerkung |
|---|---|---|---|
| `fe3eea1` | 10.12.2026 | M0.1 | erster Stand |

### 2.5 Fehlende Tests und Test-Abweichungen (Entwurf 3.1, Punkte 2 und 3)

Noch keine eingetragen; die Regeln aus Spec 16 ohne `.ipp`-Datei folgen in M2.5. Am 24.12.2026 geprüft: Alle 274 `.ipp`-Dateien unter `valid/`, `invalid/`, `programs/` und `run/` im
Stand `fe3eea1` haben einen gültigen Kopfkommentar nach der Test-README mit einer Etappe ab M1.

### 2.6 Name Mangling (Entwurf 6.5, 8 Punkt 2)

Wird in M4 und M8 festgelegt.

### 2.7 Eingebaute Hilfsfunktionen des Compilers (Entwurf 6.9)

Wird ab M3 geführt.

### 2.8 Überträge und offene Textfunde (`AGENTS.md` 2.2 und 3)

| Nr. | Thema | fällig |
|---|---|---|
| 1 | Welche Kodierung `print` und `println` unter Linux schreiben, legt die Spec im Stand `fe3eea1` nicht fest (Entwurf 10). Prüfen, ob die Spec es inzwischen regelt; sonst Sprachfrage nach Entwurf 4. | vor M5 |
| 2 | Erledigt am 24.12.2026: Prüfer B am Ende von M0 hat die Änderungen aus den Funden R1 bis R22 gelesen; alle behoben (Bericht `m0-final-B.md`). | – |
| 3 | Was die Regel `DLL_PATH` aus Java-Entwurf 4.1 (Kopie neben das Programm) für eine `.so` unter Linux bedeutet: Sprachfrage nach Entwurf 4. | vor M10 |
| 4 | Erledigt am 24.12.2026: Prüfer B am Ende von M0 hat die Änderungen aus den Funden T1 bis T10 gelesen. Der Rest von T5 steckt in L5, die Reste von T3 und T4 sind behoben (Bericht `m0-final-B.md`). | – |
| 5 | Erledigt am 26.12.2026: jetzt Frage S34 Teil 1 (Teil 2.1). | – |
| 6 | Erledigt am 25.12.2026: jetzt Frage S7, mit A beantwortet (Teil 2.1). | – |
| 7 | Nach dem Merge von PR #14 der Java-Version das Submodul mit einer eigenen Aufgabe auf den neuen Stand setzen (Entwurf 4.1, Punkt 2; L6). Er bringt neue Tokens (`#target`, `#arch`, `#<`, `>#`), Spec 20 und die Markierung `// expect-info`. | am Anfang der ersten Etappe nach dem Merge, früher nur auf Wunsch des Besitzers |
| 8 | Erledigt am 25.12.2026: Runde 4 der Textprüfung in M0.3 hat die Änderungen aus Y1 bis Y6 gelesen; alle behoben (Bericht `m03-textreview4.md`). | – |
| 9 | Steht eine Antwort auf eine Sprachfrage `S<n>` in der Spec auf `origin/ipp-reference` der Java-Version, das Submodul mit einer eigenen Aufgabe auf den neuen Stand setzen (Entwurf 4.1, Punkt 2). Danach die Regel der Spec mit der vorab gebauten vergleichen (Entwurf 4.1, Regel 5) und die Zeile in Teil 2.1 aus der Liste nehmen. Die Aufträge an eine Java-Sitzung liegen bei den Prüfberichten (`java-antworten-s1-s9.md`, für S10 bis S12 `java-antworten-s10-s11.md`, für S13 bis S18 `java-antworten-s13-s14.md` und für S19 bis S28 und S33 `java-antworten-s19-s33.md`). | am Anfang der ersten Etappe danach, früher nur auf Wunsch des Besitzers |
| 10 | Eine Position im Quelltext (`SourcePosition`) besteht aus der Zeile und dem Abstand vom Anfang des Modultexts in Bytes (`offset`). Entwurf 6.2 verlangt für jeden Knoten des AST Datei, Zeile und Spalte; Datei und Spalte fehlen. Der Controller legt fest, woher ein Knoten die Datei bekommt, in welcher Einheit die Spalte zählt (Bytes, Unicode-Zeichen oder UTF-16-Einheiten) und wo sie berechnet wird. | vor M3 |
| 11 | Das installierte LLVM bezeichnet `llvm::report_fatal_error` in `llvm/Support/ErrorHandling.h` als veraltet und nennt als Ersatz `reportFatalInternalError` und `reportFatalUsageError`. Entwurf 6.10 und 9 schreiben `llvm::report_fatal_error` vor. Prüfen, ob beide Funktionen mit dem Handler aus Entwurf 9 denselben Exit-Code ergeben wie `llvm::report_fatal_error`. Wenn ja, dem Besitzer vorschlagen, sie im Entwurf statt `llvm::report_fatal_error` vorzuschreiben; wenn nein, den Übertrag mit Begründung schließen. | vor M3 |
| 12 | Erledigt am 26.12.2026: Der Entwurf nennt Python 3 für alle Skripte unter `scripts/` (L10). | – |
| 13 | Erledigt am 25.12.2026: Die Textprüfung in M1.2 hat die Änderungen aus Runde 3 der Textprüfung in M1.1 gelesen; ihre Funde dazu sind behoben (Bericht `m12-textreview1.md`). | – |
| 14 | Erledigt am 25.12.2026: Die Textprüfung in M1.3 hat die Änderungen aus Runde 3 der Textprüfung in M1.2 gelesen; ihre Funde dazu sind behoben (Bericht `m13-textreview1.md`). | – |
| 15 | Erledigt am 25.12.2026: Die Textprüfung in M1.4 hat die Änderungen aus Runde 3 der Textprüfung in M1.3 gelesen; ihre Funde dazu sind behoben (Bericht `m14-textreview1.md`). | – |
| 16 | In zwei Fällen sieht der Präprozessor an den Tokens nicht, ob ein Token zu einer Direktive gehört: (a) hinter einem falsch geschriebenen Literal über mehrere Zeilen, weil kein Token vermerkt, ob dieses Literal in der Direktive begonnen hat (S9; Beispiel in `m14-fix1.md`), (b) hinter einem `#`, das keinen Direktivennamen beginnt, z.B. in `#foo X 5` (S18): Die Tokens dahinter gehören nur dann zu einer Direktive, wenn vor dem ersten solchen `#` der Zeile nur Leerraum und Kommentare stehen (Folgerung unter S18 im Fragen-Dokument) oder die Zeile schon zu einer Direktive gehört. Festlegen, was ein Token dafür zusätzlich vermerkt, und es mit Einheitentests in den Lexer einbauen. | in M2.1 |
| 17 | Erledigt am 26.12.2026: Prüfer B am Ende von M1 hat die Änderung aus Runde 3 der Textprüfung in M1.4 gelesen; sein Fund dazu ist behoben (Bericht `m1-final-B.md`, Fund 3). | – |
| 18 | In M1 liefert der Lexer den Pfad in `import <…>` als normale Tokens. Nach der Antwort auf S7 ist er Text: Der Präprozessor darf darin nichts ersetzen (`#define std other`, dann `import <std/io.ipp>;`) und keine Direktive erkennen. Ab M2.1 liefert der Lexer ihn deshalb als ein Token. | in M2.1 |
| 19 | Kommen die Tokens von `>>`, `>>=`, `>>>` oder `>>>=` aus einem Makro, bildet Spec 7.5 den Operator nur, wenn alle "from the same replacement of that macro" stammen, und nach Spec 16.4 nennt ein Fehler in ersetzten Tokens die Stelle der Benutzung und die der Definition. Ein Token kennt nur Anfang und Ende im Modultext. Festlegen, wie der Präprozessor die Herkunft eines Tokens festhält. | in M2.2, vor dem Code |
| 20 | Runde 3 der Textprüfung in M1.5 hat noch drei plausible Stellen gemeldet (Bericht `m15-textreview3.md`): S23 (Folgerung), S34 (Block, der nach S22 wegfällt) und S38 A mit S40 Teil 5. Sie und fünf Grenzfälle sind im Fragen-Dokument umformuliert; diese Änderungen hat noch kein Prüfer gelesen. Der nächste Textprüfer liest sie mit. Offen und noch keine Frage ist, ob hinter `#error` ein String mit `u8` stehen darf: Der Controller legt den Fall dem Besitzer mit den offenen Fragen für M2 vor. | bei der nächsten Textprüfung; der Fall `u8` vor M2.2 |

### 2.9 Abgeschaltete Pässe von LLVM (Entwurf 6.6)

Wird in M12 geführt.

---

## Teil 3 – Aufgaben

### Globale Vorgaben (gelten für jede Aufgabe)

- Gearbeitet wird nur im Worktree der Etappe (`AGENTS.md` 2.4), nie im Ordner `ipp-llvm/`.
- C++20, CMake mit den Presets aus `CMakePresets.json`, gebaut und getestet in der Sandbox von CLion (Entwurf 3).
  Keine Abhängigkeit außer denen aus Entwurf 3.
- Code-Stil und Clean Code nach Entwurf 9 und 9.1.
- **Keine Sprachentscheidung durch den Bauenden** (Entwurf 4).
- **Prüfung pro Aufgabe** nach `AGENTS.md` 3; Texte (`.md`) zusätzlich nach `AGENTS.md` 2.2.
- **Prüfbefehl** nach jeder Aufgabe, im Worktree:
  `flatpak run --command=bash com.jetbrains.CLion -c 'cmake --preset debug && cmake --build --preset debug && ctest --preset debug'`.
  Gemeldet wird nach `AGENTS.md` 2.5.

### Aufgabe M0.1: Dokumente (Controller)

- [x] Entwurf, `AGENTS.md`, dieser Arbeitsplan und das Fragen-Dokument geschrieben; Submodul angelegt (`fe3eea1`).
- [x] README: Zweck und Verbindlichkeit, Submodul, Ordner der Worktrees.
- [x] Prüfung der Texte nach `AGENTS.md` 2.2, drei Runden am 24.12.2026 (Funde je Runde, Critical / Important /
      Minor: 2 / 21 / 25, 0 / 4 / 26, 0 / 2 / 20). Alle Funde eingearbeitet; Rest siehe Teil 2.8, Nr. 2.
- [x] Freigabe des Entwurfs am 24.12.2026; Datum im Kopf des Entwurfs.
- [x] Antworten des Besitzers auf L1 bis L3 eingetragen; Entwurf 4.1 (Nebeneinander mit der Java-Version) ergänzt.
- [x] Commit auf `ipp-m0`, Push des Arbeitsbranches.

### Aufgabe M0.2: Testgerüst, Clean-Code-Prüfung, LLVM mit GoogleTest (Implementer)

Beginnt erst nach der Freigabe des Entwurfs. Jeder Punkt unten ist eine Anforderung an diese Aufgabe.

1. **LLVM neu bauen.** `scripts/build-llvm.sh` bekommt `-DLLVM_INSTALL_GTEST=ON`. Der CMake-Cache in `llvm-build/`
   enthält noch den alten Einhängepunkt der SSD (vor dem 24.12.2026 hing sie unter einem anderen Pfad); der
   Implementer löscht `llvm-build/` (`AGENTS.md` 2.3 erlaubt das für diese Aufgabe) und baut und installiert LLVM neu. Erwartet:
   `llvm-install/lib/cmake/llvm/` exportiert die Ziele `llvm_gtest` und `llvm_gtest_main`.
2. **Etappe:** `tests/current-stage.txt` mit `M0`. Gelesen und geprüft nach der Test-README, Abschnitt *The current
   stage*, mit dem Leerraum aus Entwurf 7, Unterschied 2.
3. **Phasen-Tests** nach Entwurf 7:
   - ein Programm `ipp-phase-test <Phase> <Datei>`, das die Etappe der Datei liest (Test-README, *The stage of a
     `.ipp` file*), über das Überspringen entscheidet (Test-README, *Which phase tests run* und *Reasons for skipping
     a test*, mit den Unterschieden aus Entwurf 7, darunter der Reihenfolge aus Unterschied 7) und die Markierungen vergleicht (Test-README, *Markers*);
   - eine Schnittstelle je Stufe (Lexer, Präprozessor, Parser, Analyzer), über die das Programm eine Datei prüfen
     lässt und Meldungen (Zeile, Fehler oder Warnung) zurückbekommt. Eine Stufe, die noch nicht gebaut ist, meldet
     das über diese Schnittstelle (Grund (c) in Entwurf 7). In M0 ist keine Stufe gebaut;
   - CMake legt beim Konfigurieren für jede `.ipp`-Datei unter `valid/` und `invalid/` im Submodul und jede der vier
     Phasen einen CTest-Test an (Name und `SKIP_RETURN_CODE` nach Entwurf 7). Dateien unter `programs/` und `run/`
     bekommen in M0 noch keinen Test (Entwurf 7: ab M7 bzw. M3);
   - `tests/known-deviations.txt` im Format aus Entwurf 7 (anfangs ohne Eintrag), das Überspringen nach Grund (e) und
     der CTest-Test `known-deviations`.
4. **Einheitentests** mit `llvm_gtest`, je GoogleTest-Test ein CTest-Test (Entwurf 7), mit `IPP_REQUIRE_STAGE` nach
   Entwurf 5. Getestet werden Nr. 2 und 3: Etappe lesen, Kopfkommentar, Markierungen, Überspringen, Format von
   `tests/known-deviations.txt`. Zu jeder Regel aus Test-README und Entwurf 7, die das Programm umsetzt, gibt es einen
   Test mit einem Fall, der die Regel einhält, und einen mit einem Fall, der sie verletzt. Die Beispiele und
   Gegenbeispiele der Test-README werden dabei als Testfälle benutzt, wo es sie gibt.
5. **Clean-Code-Prüfung** nach Entwurf 9.1, *Prüfung*: `.clang-tidy`, das Prüfskript unter `scripts/`, der CTest-Test
   `clean-code` und die Beispiele unter `tests/clean-code/samples/`. Für jede automatisch geprüfte Regel zeigt ein
   Selbsttest einen Verstoß, der erkannt wird, und einen erlaubten Fall an der Grenze (z.B. 45 und 46 Zeilen, Ebene 3
   und 4, 4 und 5 Parameter, `1` und `2`, 500 und 501 Zeilen).
6. **`.clang-format`** nach Entwurf 9.
7. **Vorhandener Code:** `src/main.cpp` (Umgebungs-Test) an Entwurf 9 und 9.1 angleichen; `cmake/smoke-test.cmake`
   und `CMakeLists.txt` an die Regeln 1, 6 und 8 aus Entwurf 9.1. `CMakeLists.txt` setzt `CMAKE_CXX_STANDARD` auf
   `20` (vorher `17`). Die README, Abschnitt *Current state*, beschreibt danach den neuen Stand. Das Verhalten bleibt: Die Tests `smoke-linux` und
   `smoke-windows` bestehen. `smoke-windows` wird künftig auch ohne Wine angelegt und dann übersprungen (Entwurf 7).
8. **Build:** `-Wall -Wextra -Werror=switch` für jedes Ziel dieses Repositorys.

**Erwartet nach dem Prüfbefehl:** Kein Test schlägt fehl. `smoke-linux`, `smoke-windows`, `clean-code`,
`known-deviations` und die Einheitentests ohne spätere Etappe laufen und bestehen. Jeder Phasen-Test einer
`.ipp`-Datei wird mit dem Grund `stage M<d> is later than current stage M0` übersprungen (`<d>` ist ein Platzhalter
für die Nummer der Etappe der Datei). Hat eine Datei einen ungültigen Kopfkommentar, ist das eine Test-Abweichung:
Der Implementer meldet sie dem Controller, der sie nach Entwurf 3.1, Punkt 3 einträgt.

### Aufgabe M0.3: Abschluss von M0 (Controller)

- [x] Prüfung am Ende der Etappe durch zwei unabhängige Prüfer am 24.12.2026 (Berichte `m0-final-A.md` und
      `m0-final-B.md`; Critical / Important / Minor: 0 / 1 / 4 und 0 / 4 / 7).
- [x] Korrekturen aus dieser Prüfung und aus L4 Punkt 4 (`5b2ca82`, `3b6a25c`, `9025661`): englische Kommentare, Abbruch
      ohne Testdateien, Meldung nicht eingebundener `.h`-Dateien, Verweis `S<n>` in `tests/known-deviations.txt`;
      Nachprüfung am 24.12.2026 ohne Fund (Bericht `m03-review2.md`).
- [x] Fragen: L4 bis L7 sind beantwortet, S1 bis S9 ebenfalls.
- [x] Etappen-Beschreibung für M1 in diesem Teil.
- [x] Pull Request `ipp-m0` → `ipp-reference` nach `AGENTS.md` 2.4: PR #1, gemergt am 25.12.2026 (`3b2f421`).

### Etappe M1: Lexer

**Ziel (Entwurf 5):** Der Lexer liest jede Datei nach Spec 2. Fertig ist M1, wenn alle Lexer-Phasen-Tests und alle
Einheitentests mit Etappe M1 grün sind. Offene Sprachfragen halten den Abschluss nicht auf, wenn jede, die M1 betrifft,
in Teil 2.1 steht und dem Besitzer vorgelegt ist (Entwurf 3.1, Punkt 1).

**Verbindlich:** Spec 1 und 2 im Stand `fe3eea1`; Entwurf 3.1, 4, 6, 7, 9 und 9.1; die Test-README; `AGENTS.md`.

**Umfang:**
1. `tests/current-stage.txt` bekommt den Inhalt `M1`. Das ist Teil der ersten Aufgabe.
2. Die Bibliothek `ipp::diagnostics` mit `DiagnosticReporter` (Entwurf 6 und 9) entsteht in M1, weil der Lexer sie
   braucht.
3. Der Lexer und seine Tokens. Ein Token kennt Anfang **und** Ende: Spec 7.5 verlangt "no character between them",
   Spec 16.1 "the first token on its line". Ein Token vermerkt außerdem, ob seine Zeile die Direktive der vorigen Zeile
   fortsetzt (`\`, L6), weil der Präprozessor nur Tokens sieht. Ein `\` innerhalb eines Literals zählt dafür nicht; ob die
   Direktive hinter einem Literal über mehrere Zeilen weitergeht (S9), entscheidet später der Präprozessor. Bei einem
   richtig geschriebenen Literal sieht er an der Endposition des Tokens, auf welcher Zeile es endet. Ein falsch
   geschriebenes ergibt kein Token; deshalb vermerkt ein Token auch, ob vor ihm auf seiner Zeile ein falsch geschriebenes
   Literal endet, das auf einer früheren Zeile beginnt. Ob dieses Literal in der Direktive begonnen hat, sagt der Vermerk
   nicht (Teil 2.8, Nr. 16). Der Lexer
   prüft die Form und liefert Art, Text und Position. Den Wert eines Literals berechnet der Parser.
4. Der Lexer wird in `createStageChecks` angemeldet (`tests/harness/StageChecks.cpp`). Der Test
   `StageChecks.noStageIsBuiltInM0` wird dabei ersetzt: ein Test mit `IPP_REQUIRE_STAGE(M1)`, dass der Lexer gebaut
   ist, und einer, dass die anderen drei Stufen es nicht sind.
5. Schlüsselwörter, Operatoren, Satzzeichen und Direktivennamen stehen in Tabellen, damit S1 und PR #14 der Java-Version
   später nur Einträge ändern (`#<` und `>#` aus PR #14 kommen in die Tabelle der Operatoren).
6. Einheitentests mit `IPP_REQUIRE_STAGE(M1)`: je Regel aus Spec 1 und 2 ein Fall, der sie einhält, und einer, der sie
   verletzt (Entwurf 7, *Einheitentests*). Dazu gehört, was keine `.ipp`-Datei prüft: BOM am Dateianfang, die drei
   Formen des Zeilenumbruchs, Token-Arten, Anfang und Ende. Ausgenommen sind die Fälle unter *Offene Fragen* und *Was der
   Lexer nicht meldet*.
7. README, Abschnitt *Current state*, und der Kommentar über `createStageChecks` in `tests/harness/StageChecks.h`
   beschreiben den neuen Stand.

**Aufgaben** (nacheinander, jede nach dem Ablauf aus `AGENTS.md` 3):
- M1.1: Etappe `M1`, `ipp::diagnostics`, die Typen `Token` und `TokenKind` (mit den Token-Arten dieser Aufgabe; die
  übrigen kommen mit M1.2 bis M1.4), Einlesen nach Spec 1 (UTF-8, BOM, Zeilenumbrüche), Leerraum, Kommentare, Namen,
  Schlüsselwörter, der Fehler für ein Zeichen, das zu keinem Token gehört (Spec 2; für `\` und für ein `#`,
  das keinen Direktivennamen beginnt, erst in M1.4).
- M1.2: Zahlen.
- M1.3: Zeichen-Literale, Strings, Textblöcke. Ein falsch geschriebenes Literal ergibt wie bei den Zahlen genau einen Fehler
  und kein Token. Offene Fälle sind ein geschlossenes Literal mit einem Fehler auf einer späteren Zeile (S2, S16) und ein
  nicht geschlossenes mit einem weiteren Fehler auf einer späteren Zeile (S13).
- M1.4: Operatoren und Satzzeichen (Spec 2.9), Direktivennamen und der Fehler für jedes andere `#` (Spec 2.10; der Name
  direkt hinter dem `#` gehört zum Fehler, `#foo` ergibt also kein Token), `\`
  außerhalb von Kommentaren und Literalen (am Ende einer Direktivenzeile die Fortsetzung nach L6, in den Fällen S5, S9, S11,
  S12 und S18 der Abbruch nach *Offene Fragen*, sonst ein Fehler nach Spec 2), der Abbruch für die Pfade aus S7 und S17,
  der Abbruch für `import` und `from` vor und hinter `'''` (S14),
  Anmeldung in `createStageChecks`.
- M1.5: Abschluss mit denselben Schritten wie M0.3.

**Erwartet am Ende von M1:** Die 195 Lexer-Tests bestehen. 576 Phasen-Tests sind wegen der Etappe übersprungen und 9 nach
Grund (b), weil der Lexer in den drei Dateien mit Etappe M1 Fehler meldet. Kein Test schlägt fehl. (Zahlen aus einem Lauf
mit einem Probe-Lexer, Bericht `m0-final-A.md`.)

**Orte der Dokumente:** Entwurf 1, Tabelle *Dokumente*.

**Was der Lexer nicht meldet:** `u8"\uD83D"` und `1e999` sind nach Spec 2 Fehler, aber die Tests
`invalid/parser/u8_lone_surrogate.ipp` und `invalid/parser/float_literal_range.ipp` verlangen sie vom Parser. Meldet der
Lexer sie, schlägt der Lexer-Test dieser Dateien fehl (Entwurf 7, Unterschied 9, g7).

**Offene Fragen:** S1 bis S19 (Teil 2.1), offen im Stand `fe3eea1` der Spec. Der Lexer baut alles, was unter jeder
Option gleich ist. Nur in den folgenden Fällen unterscheiden sich die Optionen; dort endet er mit `llvm::report_fatal_error` und dem Text
`open question S<n>`. Kein Test erwartet dort etwas. S3 prüft der Lexer zuerst, und zwar für die ganze Datei. Danach liest er von
vorn nach hinten und
endet beim ersten Fall, den er erreicht. Treffen auf dasselbe Literal mehrere Fälle zu, nennt der Abbruch den ersten in der
Reihenfolge S5, S4, S15, S2, S13; bei demselben `\` außerhalb von Literalen in der Reihenfolge S5, S11, S12, S18, S9. S14 prüft
der Lexer schon am `''`, also vor jedem Fall, der das Literal ab dem dritten `'` oder den Rest der Zeile betrifft. S7 und
S17 prüft er schon am `<`, also vor jedem Fall im Pfad. "Kein Abbruch" bei einem Fall heißt nur, dass dieser Fall keinen
auslöst.
- S1: kein Abbruch. `when` bekommt eine eigene Token-Art; ob es ein Name sein darf, prüft später der Parser.
- S2: ein Fehler in einem geschlossenen Literal, der auf einer späteren Zeile liegt als der Anfang des Literals. Für ein
  nicht geschlossenes Literal gilt S13.
- S3: eine Datei mit ungültigem UTF-8.
- S4: Nach einem nicht geschlossenen String oder Zeichen-Literal liest der Lexer am Anfang der nächsten Zeile weiter.
  Abbruch nur, wenn auf dieser Zeile wieder ein nicht geschlossenes Literal beginnt. Dasselbe gilt für die Zeile direkt
  hinter einer Zeile, auf der ein Literal mit `'''` beginnt: Auf der Zeile mit `'''` kann je nach Option von S14 ein nicht
  geschlossenes Literal stehen. Der Lexer prüft das nicht. Beginnt auf der nächsten Zeile ein nicht geschlossenes
  Literal, bricht er deshalb auch hinter `''' // it's` ab.
- S5: etwas anderes als Leerzeichen und Tabs hinter dem öffnenden `"""` auf derselben Zeile (auch das schließende `"""`,
  z.B. in `""""""`), wenn auf dieser Zeile kein schließendes `"""` folgt oder wenn hinter dem
  schließenden `"""` auf dieser Zeile ein Literal beginnt, das über das Zeilenende hinausgeht, oder ein Kommentar, der das
  tut, oder am Zeilenende ein `\` steht, das eine Direktive fortsetzen würde. Ein Zeichen-Literal geht hier nie über das
  Zeilenende hinaus; für ein `\` vor dem Zeilenumbruch gilt S15.
- S6: Die Tabelle enthält die Buchstaben von Unicode 15.0. Abbruch bei einem Zeichen außerhalb von Kommentaren und
  Literalen, das in 15.0 nicht zugewiesen ist (Kategorie Cn). Quelle ist `DerivedGeneralCategory.txt` der Unicode
  Character Database 15.0.0; der Controller legt die Datei vor M1.1 außerhalb des Repositorys bereit. Die Tabellen von
  Python und LLVM gehören zu anderen Versionen und sind keine Quelle.
- S7: ein Zeichen `<` (auch als Anfang von `<=`, `<<`, `<<=`, `<<<` oder `<<<=`), vor dem als letztes Token `import` oder
  `from` steht, wenn zwischen ihm und dem nächsten Zeichen `>` auf derselben Zeile Leerraum oder ein Lexer-Fehler nach
  Spec 2 steht (auch ein Fall von S6 oder S10 und `1e999`) oder ein Kommentar, ein Zeichen-Literal, ein String oder ein
  Textblock beginnt. Das nächste `>` zählt auch dann, wenn es selbst in einem Kommentar oder Literal steht.
  In jedem anderen Pfad mit `>` auf derselben Zeile, z.B. `<std.ipp>`, liefert der Lexer vorläufig normale Tokens. Die
  Fehler des Lexers sind dabei unter jeder Option gleich. Steht in einem solchen Pfad der Name eines Makros oder ein
  Direktivenname, wären normale Tokens für den Präprozessor falsch; ab M2.1 liefert der Lexer den Pfad deshalb als ein
  Token (Teil 2.8, Nr. 18).
- S8: kein Abbruch. Eine Zeile gilt für den Lexer auch dann als Direktivenzeile, wenn ein Tab vor dem Direktivennamen
  steht. Ob das erlaubt ist, prüft später der Präprozessor. Dafür vermerkt das Token eines Direktivennamens, ob auf
  seiner Zeile vor ihm ein Tab außerhalb eines Kommentars steht. Ob ein `\` auf einer Folgezeile ein Fehler wäre, wenn
  der Tab nicht erlaubt ist, sagt S8 nicht; der Lexer behandelt es wie in jeder Direktivenzeile.
- S9: `\` am Zeilenende hinter einem Textblock oder einem String mit Zeilenfortsetzung, der hinter einem Direktivennamen in
  dessen Direktive begonnen hat, auch wenn zwischen beiden schon ein anderes solches Literal endet.
- S10: ein `_` direkt hinter dem Suffix `f` eines Zahl-Literals, das bis dahin richtig geschrieben ist (`1f_a`). In
  `1_0f_a` ist schon `1_0` falsch; das ist ein Fehler und kein Abbruch.
- S11: Vor einem Direktivennamen steht auf seiner Zeile kein Token (das Ende eines Literals, das auf einer früheren Zeile
  beginnt, zählt hier nicht) und kein `#`, das keinen Direktivennamen beginnt (dafür gilt S18), aber etwas anderes, das der
  Lexer als Fehler meldet: ein falsch
  geschriebenes Literal, das auf dieser Zeile beginnt, oder ein
  Zeichen, das zu keinem Token gehört. Ob diese Zeile eine Direktive ist, prüft später der Präprozessor; dafür
  vermerkt das Token jedes Direktivennamens, ob auf seiner Zeile vor ihm ein Fehler steht, auch in den Fällen S12 und S18.
  Abbruch bei einem `\` außerhalb von Kommentaren und Literalen, das eine Direktive fortsetzen würde, die mit diesem
  Direktivennamen beginnt: am Ende dieser Zeile oder, wie bei S9, am Ende der Zeile, auf der ein hinter dem
  Direktivennamen begonnenes Literal über mehrere Zeilen endet. Ohne ein solches `\` kein Abbruch.
- S12: Vor einem Direktivennamen steht auf seiner Zeile kein Token außer dem Ende eines Literals, das auf einer früheren
  Zeile beginnt (Textblock oder String mit Zeilenfortsetzung). Ob diese Zeile eine Direktive ist, prüft später der
  Präprozessor; er sieht an der Endposition des Literal-Tokens, dass es auf dieser Zeile endet. Ist das Literal falsch
  geschrieben, gibt es kein Literal-Token; dann vermerkt das Token des Direktivennamens den Fehler wie bei S11. Abbruch bei
  demselben `\` wie bei S11. Ausgenommen sind Zeilen, für die S18 gilt, z.B. die zweite Zeile von `"a \` und
  `b" #foo #define X \`.
- S11, S12 und S18 gelten nicht für eine Zeile, die schon die Direktive der vorigen Zeile fortsetzt. Endet auf einer Zeile ein
  Literal, das auf einer früheren Zeile hinter einem Direktivennamen oder `#` begonnen hat, für den S11, S12 oder S18 gilt,
  dann gilt für die Zeile von S9, S11, S12 und S18 nur dieser Fall. Hat das Literal in einer anderen Direktive begonnen, gilt
  von diesen vieren nur S9. S5 kommt auch hier zuerst. Was auf der
  Zeile hinter dem Literal steht, ändert daran nichts: Die zweite Zeile von `#foo "a \` und `b" € #define X \` ist ein Fall
  von S18, die zweite Zeile von `#define X "a \` und `b" #foo Y \` einer von S9.
- S13: ein nicht geschlossener String oder Textblock, der auf einer späteren Zeile als der seines Anfangs noch einen anderen
  Fehler enthält. Steht der andere Fehler auf der Zeile des Anfangs, kein Abbruch: Dann nennen beide Optionen nur diese
  Zeile.
- S14: `'''`, wenn die Zeile mit einem Zeilenumbruch endet (auch wenn hinter dem Zeilenumbruch nichts mehr steht) und
  hinter `'''` auf dieser Zeile eines davon steht: ein `"""`, ein auf dieser Zeile nicht geschlossenes `/*`, am Zeilenende
  ein `\`, (ab M1.4) `import` oder `from` oder (ab M1.4) ein Zeichen `<`, wenn das letzte Token vor `'''` `import` oder
  `from` ist. In jedem anderen Fall, z.B.
  `chr j = ''';`, kein Abbruch: Der Lexer liest `''` als leeres Zeichen-Literal und das dritte `'` als Anfang eines zweiten;
  die Fehler des Lexers stehen unter beiden Optionen auf derselben Zeile. Welche Tokens er hinter `'''` liefert, hängt von
  der Option ab; das wirkt sich erst in den späteren Stufen aus (Präprozessor M2, Parser M3).
  Der Lexer sucht nur nach diesen Zeichen und bricht deshalb auch in Fällen ab, in denen sich die
  Optionen nicht unterscheiden, z.B. bei `''' // /*`.
- S15: ein `\`, das nicht zu einer Escape-Sequenz wie `\\` gehört, direkt vor dem Zeilenumbruch in einem Zeichen-Literal,
  wenn hinter diesem Zeilenumbruch noch mindestens ein Zeichen steht.
- S16: kein eigener Abbruch. Jeder solche Fall ist auch ein Fall von S2 und endet in M1 mit dessen Abbruch; M2.1 baut die
  Antworten auf S2 und S16 zusammen.
- S17: ein Zeichen `<` wie bei S7, wenn dahinter auf derselben Zeile kein Zeichen `>` steht.
- S18: ein `#`, das keinen Direktivennamen beginnt (z.B. `#foo` oder `# define`), wenn vor ihm auf seiner Zeile kein Token
  steht (das Ende eines Literals, das auf einer früheren Zeile beginnt, zählt hier nicht) und die Zeile nicht schon zu einer
  Direktive gehört; ein Direktivenname hinter ihm ändert daran nichts (`#foo #define X \`). Abbruch bei einem
  `\` außerhalb von Kommentaren und Literalen, das die Zeile fortsetzen würde, wenn sie eine Direktivenzeile wäre: am Ende
  dieser Zeile oder, wie bei S9, am Ende der Zeile, auf der ein hinter dem `#` begonnenes Literal über mehrere Zeilen endet.
  Ohne ein solches `\` kein Abbruch. Nach der Antwort A gehören die Tokens hinter dem ersten solchen `#` der Zeile zu einer Direktive, wenn auf der
  Zeile vor ihm nur Leerraum und Kommentare stehen. Steht dort ein Fehler (`100_ #foo X`) oder das Ende eines Literals,
  gehören sie zu keiner (Folgerung unter S18 im Fragen-Dokument). Beides erkennt der Präprozessor an den Tokens noch nicht
  (Teil 2.8, Nr. 16).

- S19: kein eigener Abbruch. Jeder solche Fall, in dem sich die Optionen im Lexer unterscheiden, ist auch ein Fall von S14,
  S15 oder S17.

Der Besitzer hat S1 bis S18 am 25.12.2026 und S19 am 26.12.2026 beantwortet (Teil 2.1). In M1 gelten die Fälle oben trotzdem.
Nach der Antwort auf L9 (26.12.2026) ersetzt Aufgabe M2.1 die Abbrüche durch die Antworten.

**Vorab gilt** die Regel für `\` am Ende einer Direktivenzeile (L6).

**Übertrag:** In M1 zu beachten sind aus Teil 2.8: aus früheren Etappen Nr. 7 und 9; Nr. 5, 12
und 17 sind in M1.5 erledigt. Ist beim Beginn von M1 PR #14 gemergt oder steht eine
Antwort auf S1 bis S9 in der Spec auf `origin/ipp-reference` der Java-Version, ist die Übernahme die erste Aufgabe, vor
M1.1. Der Controller passt
danach den Stand der Spec, die Testzahlen und die Fälle unter *Offene Fragen* an.

### Etappe M2: Präprozessor

**Ziel (Entwurf 5):** Der Präprozessor verarbeitet die Tokens des Lexers nach Spec 16. Fertig ist M2, wenn alle
Präprozessor-Phasen-Tests und alle Einheitentests mit Etappe bis M2 grün sind. Für offene Sprachfragen gilt dasselbe wie in M1.

**Beginn:** nach dem Merge des Pull Requests von M1, in einer frischen Sitzung (`AGENTS.md` 2.4 und 3). Ist PR #14 der
Java-Version dann gemergt, ist die Übernahme des neuen Submodul-Stands die erste Aufgabe (Teil 2.8, Nr. 7), und der
Controller passt diese Beschreibung an.

**Verbindlich:** Spec 2, 7.5 (nur die Bedingung, woher die Tokens von `>>`, `>>=`, `>>>` und `>>>=` kommen; den Operator
bildet der Parser) und 16 im Stand `fe3eea1`; die Antworten und Regeln, die nach L9
vorab gelten; die Regel aus L6; Entwurf 3.1, 4, 6, 7, 9 und 9.1; die Test-README; `AGENTS.md`.

**Nicht in M2:** `#target`, `#arch`, `#<` und `>#` (PR #14).

**Aufgaben** (nacheinander, jede nach dem Ablauf aus `AGENTS.md` 3):
- M2.1: `tests/current-stage.txt` bekommt den Inhalt `M2`. Der Lexer setzt die Antworten auf S2 bis S7 und S9 bis S19 um; jeder
  Abbruch `open question S<n>` in Etappe M1, *Offene Fragen*, fällt weg. Dazu die Überträge Nr. 16 und 18. Zu jeder Antwort gibt es Einheitentests, für S9 auch
  diesen: In `#define X "\q \`, `b" \` und `z` auf drei Zeilen gehört `z` zur Direktive.
- M2.2: Bibliothek `ipp::preprocessor`; Übertrag Nr. 19; Direktiven am Zeilenanfang und ihre Form (S8, S9, S11, S12, S18,
  S21); der Fehler für eine Direktive mitten in der Zeile (L9, Punkt 2); `#define NAME` und `#undef NAME` ohne Ersetzen;
  `Target` und `Arch`, auch das Verbot, sie zu definieren oder zu entfernen (Spec 16.2), und der Fehler für beide hinter
  `#ifdef` (F35 Teil b) und `#ifndef` (L9, Punkt 1); `#ifdef`, `#ifndef`,
  `#else`, `#endif`; `#switch-start`, `#case`, `#default`, `#switch-end` (F216); der Fehler für `#else`, `#endif`, `#case`,
  `#default` und `#switch-end` ohne passenden offenen Block (L9, Punkt 2); `#error` (S20); fehlerhafte Blöcke (S22).
- M2.3: `#define` mit Ersatztext und Parametern und das Ersetzen von Makros (S21, S23, S25 bis S28, S33).
- M2.4: Anmeldung in `createStageChecks`. Der Präprozessor verarbeitet auch die Tokens einer Datei mit Lexer-Fehlern (S24),
  außer bei ungültigem UTF-8 (S3); das zeigen Einheitentests. Das Testgerüst überspringt die Präprozessor-Tests solcher
  Dateien weiter nach Grund (b). README, Abschnitt *Current state*.
- M2.5: Abschluss mit denselben Schritten wie M0.3. Dazu trägt der Controller die Regeln aus Spec 16 ohne `.ipp`-Datei (Bericht
  `m2-questions.md`, Teil 7) in Teil 2.5 ein und legt sie dem Besitzer vor.

**Offene Fragen:** S29 bis S32 und S34 bis S42 (Teil 2.1). Der Controller legt sie dem Besitzer am Ende von M1 gemeinsam
vor (Entwurf 4); M2.1 braucht keine davon. Bleibt danach eine offen, schreibt er vor der betroffenen Aufgabe hier auf, in
welchen Fällen der Präprozessor mit `llvm::report_fatal_error` und dem Text `open question S<n>` endet. Kein Test erwartet
dort etwas.

**Erwartet am Ende von M2:** 195 Lexer- und 184 Präprozessor-Tests bestehen. 378 Phasen-Tests sind wegen der Etappe
übersprungen und 23 nach Grund (b). Kein Test schlägt fehl. (Zahlen aus dem Bericht `m2-questions.md`, Teil 6.) Die Phasen-Tests
vergleichen nur die Zeilen der Fehler. Ob ein Makro richtig ersetzt wird, prüfen in M2 allein die Einheitentests; der Bericht
nennt in Teil 7 jede Regel aus Spec 16, zu der es keine `.ipp`-Datei gibt.

**Überträge:** aus Teil 2.8 Nr. 7, 9, 16, 18, 19 und 20; dazu Nr. 10 und 11, spätestens in M2.5.

**Orte der Dokumente:** Entwurf 1, Tabelle *Dokumente*.

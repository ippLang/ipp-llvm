# Arbeitsplan – LLVM-Compiler für i++

Stand: 27.12.2026 · Branch: `ipp-reference` des Repositorys `ippLang/ipp-llvm`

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
| Aktuelle Etappe | M2; fertig ist Aufgabe M2.1, in Arbeit ist M2.2. Der Besitzer hat S29 bis S32 und S34 bis S43 am 27.12.2026 beantwortet; für die Fragen, die offen bleiben, gilt Teil 3, Etappe M2, *Offene Fragen*. Die Nachricht jedes Commits einer Etappe ab M1 nennt am Ende ihrer ersten Zeile die Aufgabe, z.B. `(M2.1)`. |
| Prüfberichte | außerhalb des Repositorys in `/run/media/richard/2TB/CompilerDevelopment/ipp-llvm-reviews/` |
| Datei der aktuellen Etappe | `tests/current-stage.txt` (Inhalt `M2`) |
| Fertige Etappen | M0 (am 25.12.2026 nach `ipp-reference` gemergt, `3b2f421`), M1 (am 26.12.2026 gemergt, `3c64f55`) |
| Submodul | `fe3eea1` (Branch `ipp-reference` der Java-Version, Commit vom 10.12.2026) |
| Freigabe des Entwurfs | erteilt am 24.12.2026; spätere Änderungen: L4, L5 und L6 (am 24.12.2026 beantwortet), L7 (am 25.12.2026 beantwortet), L9 und L10 (am 26.12.2026 beantwortet) |

---

## Teil 2 – Listen

### 2.1 Offene Fragen (Entwurf 4)

Offene LLVM-spezifische Fragen: L11 (Gelten die Antworten auf S43 bis S57 vorab?).

Sprachfragen (Wortlaut im Fragen-Dokument): Der Besitzer hat S1 bis S18 am 25.12.2026, S19 bis S28 und S33 am 26.12.2026 und
S29 bis S32 und S34 bis S43 am 27.12.2026 beantwortet; S44 bis S57 und ein Randfall zu S43 Teil 3 sind offen. Die Antworten auf
S1 bis S42 gelten vorab (L9). Jede Frage bleibt trotzdem in
dieser Liste, bis die Antwort in der Spec steht und das Submodul diesen Stand hat (Entwurf 3.1, Punkt 1). Die letzte Spalte
nennt, was auf die Antwort oder auf ihren Einbau noch wartet. Der Lexer setzt die Antworten auf S2 bis S19 seit Aufgabe M2.1
um.
F210, F211, F216 und F220 stehen erst in PR #14 der Java-Version.

| Nr. | Thema | Antwort | Nummer in der Java-Version | was darauf wartet |
|---|---|---|---|---|
| S1 | Ist `when` ein Schlüsselwort? | A | F137 Teil 5 | Parser (M3): ob `when` ein Name sein darf |
| S2 | Zeile eines Fehlers in einem Literal über mehrere Zeilen | B | F210 Teil 1 (nur Textblöcke) | nichts |
| S3 | Meldungen bei ungültigem UTF-8 | A | keine | Aufgabe M2.4 und Treiber (M3): keine spätere Stufe prüft eine solche Datei |
| S4 | Weitere Fehler nach einem nicht geschlossenen String | A | F211 (nur Zeichen-Literale) | nichts |
| S5 | Text hinter dem öffnenden `"""` | A | keine | nichts |
| S6 | Unicode-Version für Buchstaben | A | keine | nichts |
| S7 | Wie wird der Pfad zwischen `<` und `>` in `import` gelesen? | A | F206 Teil 2 | Parser (M3): das Token `ImportPath` |
| S8 | Darf ein Tab vor einer Direktive stehen? | A | F84 | nichts |
| S9 | Darf ein Textblock oder ein String mit Zeilenfortsetzung in einer Direktive stehen? | A | keine | nichts |
| S10 | Was gilt für ein `_` direkt hinter dem Suffix `f`? | A | keine | nichts |
| S11 | Zählt ein falsch geschriebenes Zahl-Literal als erstes Token seiner Zeile? | A | keine | Aufgabe M2.2: der Fehler für die Direktive mitten in der Zeile |
| S12 | Ist eine Direktive erlaubt, wenn auf ihrer Zeile vorher ein Literal über mehrere Zeilen endet? | A | keine | Aufgabe M2.2: der Fehler für die Direktive mitten in der Zeile |
| S13 | Wie viele Fehler gibt ein nicht geschlossenes Literal, das auf einer späteren Zeile noch einen Fehler enthält? | A | keine | nichts |
| S14 | Ist `'''` ein leeres Zeichen-Literal und der Anfang eines zweiten oder ein einziges falsches Literal? | A | keine | nichts |
| S15 | Wo endet ein Zeichen-Literal mit einem `\` direkt vor dem Zeilenende? | A | keine | nichts |
| S16 | Wie viele Fehler gibt ein geschlossenes Literal mit Fehlern auf mehreren Zeilen? | A | keine | nichts |
| S17 | Was gilt, wenn in `import <…` auf derselben Zeile kein `>` steht? | A | F206 Teil 2 | nichts |
| S18 | Setzt ein `\` eine Zeile fort, die mit einem unbekannten Direktivennamen wie `#foo` beginnt? | A | keine | Aufgabe M2.2: Der Präprozessor übergeht die Tokens einer solchen Zeile |
| S19 | Setzt ein `\` die Direktive fort, wenn es am Ende eines nicht geschlossenen Zeichen-Literals oder Import-Pfads steht? | A (für den Import-Pfad Folgerung des Bauenden) | keine | nichts |
| S20 | Prüft der Compiler hinter einem `#error` weiter? | A | keine | Aufgabe M2.2 |
| S21 | Muss eine Direktive genau ihre Form haben? | A | keine | Aufgabe M2.2 |
| S22 | Was gilt für den Block hinter einem fehlerhaften `#ifdef` oder `#switch-start`? | A | keine | Aufgabe M2.2 |
| S23 | Darf ein Makro-Argument leer sein? | A und A | keine | Aufgabe M2.3 |
| S24 | Prüfen die späteren Stufen weiter, wenn eine frühere einen Fehler findet? | A | keine | Aufgabe M2.4; Treiber (M3) |
| S25 | Wird ein Makro in seinem eigenen Argument ersetzt? | A | keine | Aufgabe M2.3 |
| S26 | Wann werden Makros im Ersatztext ersetzt? | A | keine | Aufgabe M2.3 |
| S27 | Zählt ein Leerzeichen zwischen dem Makro-Namen und `(`? | A | keine | Aufgabe M2.2 |
| S28 | Welche Kommas trennen die Argumente eines Makros? | Teil 1 B, Teil 2 A | keine | Aufgabe M2.3 |
| S29 | Was gilt für ein Makro mit Parametern ohne `(` dahinter? | A und A | keine | Aufgabe M2.3 |
| S30 | Was gilt für eine Direktive mitten in einem Makro-Aufruf und für einen Aufruf ohne `)`? | A in allen vier Teilen | keine | Aufgabe M2.3 |
| S31 | Auf welcher Zeile steht ein Fehler, wenn mehrere Zeilen beteiligt sind? | Teil 1 A, Teil 2 bis 4 B | keine | Teil 3: Aufgabe M2.2; die übrigen: Aufgabe M2.3 |
| S32 | Welche Namen dürfen Makros und ihre Parameter haben? | Teil 1 A, Teil 2 A, Teil 3 B | keine | Aufgabe M2.2 |
| S33 | Was ergibt ein Makro ohne Ersatztext im Code? | A | keine | Aufgabe M2.3 |
| S34 | Welche Fehler werden in einem weggelassenen Zweig gemeldet? | Teil 1 A; Teil 2: eine Warnung | keine | Teil 2: Aufgabe M2.2; Teil 1: Parser (M3) |
| S35 | Ist `#undef` eines unbekannten Namens ein Fehler? | A | keine | Aufgabe M2.2 |
| S36 | Werden Makros in `#switch-start` und `#case` ersetzt? | ja; dazu zwei neue Regeln (Fragen-Dokument) | keine; widerspricht PR #14 | `#define win`, `#ifdef win`: Aufgabe M2.2; eigene Makros in `#switch-start` und `#case`: Aufgabe M2.3 |
| S37 | Darf ein Import aus einem Makro kommen? | B, auch `#define P <geometry/3D.ipp>` | keine | Aufgabe M2.3 (auch der Lexer, Teil 2.8, Nr. 26); Parser (M3) |
| S38 | Was bedeutet ein Direktivenname am Anfang einer fortgesetzten Zeile? | B, auch auf derselben Zeile | keine | Aufgabe M2.2 |
| S39 | Randformen von `#switch-start` (F220) | A in allen drei Teilen | F220 | Aufgabe M2.2 |
| S40 | Was bewirkt eine fehlerhafte Direktive, wenn S22 nicht gilt? | Teil 1 A, 2 B, 3 B, 4 A, 6 A; Teil 5: `#undef` wirkt, `#define` nicht; neue Regel `#undef A, B` | keine | Aufgabe M2.2 |
| S41 | Was liest der Parser an der Stelle eines fehlerhaften Makro-Aufrufs? | Teil 1 B; Teil 2 nach der Rückfrage (Fragen-Dokument) | keine | Aufgabe M2.3; Parser (M3) |
| S42 | Darf ein Argument im Ersatztext eines Makros durch das Einsetzen leer werden? | A | keine | Aufgabe M2.3 |
| S43 | Was darf zwischen `import` oder `from` und einem Pfad `<…>` stehen? | A in allen drei Teilen; ein Randfall zu Teil 3 ist offen | F206 Teil 2 | L11; bis dahin Lexer: Abbruch (Etappe M2, *Offene Fragen*) |
| S44 | Setzt die Escape-Sequenz `\\` am Zeilenende eines nicht geschlossenen Literals eine Direktive fort? | offen | keine | Lexer: Abbruch (Etappe M2, *Offene Fragen*) |
| S45 | Gibt es in einem Pfad `<…>` Escape-Sequenzen? | offen | F206 Teil 2 | Lexer: Abbruch (Etappe M2, *Offene Fragen*) |
| S46 | Darf hinter `#error` ein String mit `u8` stehen? | offen | keine | Präprozessor: Abbruch (Etappe M2, *Offene Fragen*) |
| S47 | Ist eine Direktive fehlerhaft, wenn der Lexer in ihr einen Fehler meldet? | offen | keine | Präprozessor: Abbruch (ebenso) |
| S48 | Was gilt für ein `#error` über mehrere Zeilen und für eines mit falscher Form? | offen | keine | Präprozessor: Abbruch (ebenso) |
| S49 | Wirkt ein `#define` oder `#undef`, an dem etwas anderes als die Form falsch ist? | offen | keine | Präprozessor: Abbruch (ebenso) |
| S50 | Was gilt für einen Direktivennamen in einer anderen Direktive, außerhalb des Ersatztexts? | offen (S38 und S40 Teil 6 legen Verschiedenes nahe) | keine | Präprozessor: Abbruch (ebenso) |
| S51 | Was gilt für eine Direktive vor dem ersten `#case`? | offen | F220 Teil 2 | Präprozessor: Abbruch (ebenso) |
| S52 | Welche Namen und Werte sind bei `#switch-start` und `#case` noch erlaubt? | offen | keine | Teil 1 und 3: Präprozessor: Abbruch (ebenso); alle Teile: Aufgabe M2.3 |
| S53 | Was gilt für einen Direktivennamen, der aus einem Makro kommt? | offen | keine | Aufgabe M2.3 |
| S54 | Darf ein Makro wie ein Wert heißen, der nicht zum Ziel gehört? | offen | keine | Präprozessor: Abbruch (ebenso) |
| S55 | Welche Makros zählen in `#case`, wenn ein Zweig desselben Blocks sie ändert? | offen | keine | Präprozessor: Abbruch (ebenso) |
| S56 | Wie weit reicht eine Direktive mitten in der Zeile, in der ein falsch geschriebenes Literal über mehrere Zeilen steht? | offen | keine | Präprozessor: Abbruch (ebenso) |
| S57 | Wie viele Fehler ergibt eine Direktive mit mehreren falschen Stellen? | offen | keine | Präprozessor: Abbruch (ebenso) |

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
| Textprüfung 1 in M1.5 (`m15-textreview1.md`), G9: Der Kopf von `AGENTS.md` nannte in M1.5 den Stand 25.12.2026, obwohl die Datei danach geändert ist. | Der Kopf sagt selbst, dass Abschnitt 4 für diesen Tag gilt und wo der spätere Stand steht. Für diesen Tag stimmt Abschnitt 4. |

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
| 9 | Steht eine Antwort auf eine Sprachfrage `S<n>` in der Spec auf `origin/ipp-reference` der Java-Version, das Submodul mit einer eigenen Aufgabe auf den neuen Stand setzen (Entwurf 4.1, Punkt 2). Danach die Regel der Spec mit der vorab gebauten vergleichen (Entwurf 4.1, Regel 5) und die Zeile in Teil 2.1 aus der Liste nehmen. Die Aufträge an eine Java-Sitzung liegen bei den Prüfberichten (`java-antworten-s1-s9.md`, für S10 bis S12 `java-antworten-s10-s11.md`, für S13 bis S18 `java-antworten-s13-s14.md` und für S19 bis S28 und S33 `java-antworten-s19-s33.md`); für S29 bis S32 und S34 bis S43 fehlt er noch. Er muss sagen, dass die zwei neuen Regeln bei S36 dem Text von PR #14 widersprechen und die Regel `#undef A, B` (S40) dort fehlt. | am Anfang der ersten Etappe danach, früher nur auf Wunsch des Besitzers |
| 10 | Eine Position im Quelltext (`SourcePosition`) besteht aus der Zeile und dem Abstand vom Anfang des Modultexts in Bytes (`offset`). Entwurf 6.2 verlangt für jeden Knoten des AST Datei, Zeile und Spalte; Datei und Spalte fehlen. Der Controller legt fest, woher ein Knoten die Datei bekommt, in welcher Einheit die Spalte zählt (Bytes, Unicode-Zeichen oder UTF-16-Einheiten) und wo sie berechnet wird. | vor M3 |
| 11 | Das installierte LLVM bezeichnet `llvm::report_fatal_error` in `llvm/Support/ErrorHandling.h` als veraltet und nennt als Ersatz `reportFatalInternalError` und `reportFatalUsageError`. Entwurf 6.10 und 9 schreiben `llvm::report_fatal_error` vor. Prüfen, ob beide Funktionen mit dem Handler aus Entwurf 9 denselben Exit-Code ergeben wie `llvm::report_fatal_error`. Wenn ja, dem Besitzer vorschlagen, sie im Entwurf statt `llvm::report_fatal_error` vorzuschreiben; wenn nein, den Übertrag mit Begründung schließen. | vor M3 |
| 12 | Erledigt am 26.12.2026: Der Entwurf nennt Python 3 für alle Skripte unter `scripts/` (L10). | – |
| 13 | Erledigt am 25.12.2026: Die Textprüfung in M1.2 hat die Änderungen aus Runde 3 der Textprüfung in M1.1 gelesen; ihre Funde dazu sind behoben (Bericht `m12-textreview1.md`). | – |
| 14 | Erledigt am 25.12.2026: Die Textprüfung in M1.3 hat die Änderungen aus Runde 3 der Textprüfung in M1.2 gelesen; ihre Funde dazu sind behoben (Bericht `m13-textreview1.md`). | – |
| 15 | Erledigt am 25.12.2026: Die Textprüfung in M1.4 hat die Änderungen aus Runde 3 der Textprüfung in M1.3 gelesen; ihre Funde dazu sind behoben (Bericht `m14-textreview1.md`). | – |
| 16 | Erledigt am 26.12.2026 in M2.1: Der Lexer entscheidet, wo eine Direktive beginnt und was zu ihr gehört (S9, S11, S12, S18, S19), und jedes Token vermerkt es (`DirectivePart` in `src/lexer/Token.h`). | – |
| 17 | Erledigt am 26.12.2026: Prüfer B am Ende von M1 hat die Änderung aus Runde 3 der Textprüfung in M1.4 gelesen; sein Fund dazu ist behoben (Bericht `m1-final-B.md`, Fund 3). | – |
| 18 | Erledigt am 26.12.2026 in M2.1: Der Lexer liefert den Pfad in `import <…>` als ein Token (`ImportPath`). | – |
| 19 | Kommen die Tokens von `>>`, `>>=`, `>>>` oder `>>>=` aus einem Makro, bildet Spec 7.5 den Operator nur, wenn alle "from the same replacement of that macro" stammen, und nach Spec 16.4 nennt ein Fehler in ersetzten Tokens die Stelle der Benutzung und die der Definition. Ein Token kennt nur Anfang und Ende im Modultext. **Festgelegt am 27.12.2026:** Der Präprozessor gibt ab M2.3 zu jedem Token an, aus welcher Ersetzung es stammt, oder dass es im Modultext steht. Jede Ersetzung ist ein eigener Eintrag mit dem Namen des Makros, der Zeile der äußersten Benutzung im Modultext (dort steht der Fehler, S31 Teil 1 A) und der Zeile der Definition. Ein Token in einem Argument behält die Herkunft, die es dort hat, wo es geschrieben ist (Spec 7.5; S31 Teil 2 B). M2.2 ersetzt nichts und gibt die Tokens des Lexers unverändert weiter. | Bau in M2.3 |
| 20 | Erledigt am 26.12.2026: Die Textprüfung in M2.1 hat die Änderungen aus Runde 3 der Textprüfung in M1.5 gelesen (Bericht `m21-textreview1.md`). Ob hinter `#error` ein String mit `u8` stehen darf, ist jetzt die Frage S46. | – |
| 21 | Nach der Antwort auf S31 Teil 3 (B) steht ein Fehler wegen eines fehlenden Teils auf der letzten Zeile der Direktive. Steht auf dieser Zeile kein Token (z.B. `#ifdef \` und dahinter eine leere Zeile, eine mit nur einem Kommentar oder eine mit nur `100_`), sieht der Präprozessor sie an den Tokens nicht. **Festgelegt am 27.12.2026:** Der Lexer liefert am Ende jeder Direktive, deren Name den Vermerk `DirectivePart::Name` hat, ein eigenes Token ohne Text (`EndOfDirective`) mit der Position dieses Endes. Hinter einer Direktive mitten in der Zeile liefert er keines; wie weit sie reicht, bestimmt der Präprozessor aus den Zeilen der Tokens (Fragen-Dokument, S40, Folgerung zu Teil 6). | in M2.2 |
| 22 | Ein Token vermerkt `continuesDirective` und `hasErrorBefore` nur, damit der Präprozessor den Anfang einer fortgesetzten Zeile erkennt (S38). Nach der Antwort auf S38 und den Optionen von S50 ist gleich, ob ein Direktivenname in einer Direktive am Anfang einer Zeile oder in ihrer Mitte steht. **Festgelegt am 27.12.2026:** `continuesDirective` fällt weg; `hasErrorBefore` wird durch den Vermerk aus Nr. 23 ersetzt. | in M2.2 |
| 23 | Für S47 muss der Präprozessor wissen, ob und wo der Lexer in einer Direktive einen Fehler gemeldet hat, der kein Token ergibt, schon um dort abzubrechen. An den Tokens sieht er das nicht: `#ifdef OFF €` und `#ifdef OFF` ergeben dieselben. **Festgelegt am 27.12.2026:** Jedes Token vermerkt, ob zwischen dem Token davor (oder dem Anfang der Datei) und ihm ein solcher Fehler steht, auch auf einer früheren Zeile; mit `EndOfDirective` (Nr. 21) gilt das auch für das Ende der Direktive. Ein nicht geschlossener Block-Kommentar wird nicht vermerkt (S47). | in M2.2 |
| 24 | Erledigt am 27.12.2026: Der Besitzer hat S40 Teil 5 geteilt beantwortet. `#define F(x 1` definiert nichts, und `#undef A` in `#define X 1 #undef A` gehört nach S38 B zum Ersatztext. | – |
| 25 | Erledigt am 27.12.2026: Die drei Runden der Textprüfung vor M2.2 haben die Änderungen aus Runde 3 der Textprüfung in M2.1 gelesen. | – |
| 26 | Nach der Antwort auf S37 geht `#define P <geometry/3D.ipp>`, wenn der Ersatztext nur aus dem Pfad besteht. Der Lexer liest dort heute normale Tokens und meldet `3D` als Fehler. Vor dem Bau festlegen, wann genau er im Ersatztext ein `ImportPath` liest (z.B. mit einem Kommentar dahinter, mit Leerraum im Pfad oder ohne die Endung `.ipp`), und was der Parser mit einem Pfad aus normalen Tokens macht (`I <c.ipp>` mit `#define I import`). Legen Spec und Antworten es nicht fest, wird es eine Frage nach Entwurf 4. | am Anfang von M2.3 |
| 27 | Runde 3 der Textprüfung vor M2.2 hat noch eine falsche und vier plausible Stellen gemeldet (Bericht `m22-textreview3.md`): S55 Option B; der Abbruch zu S55 ohne `#default`; "höchstens ein Fehler je Direktive" unter S31, jetzt die Frage S57; ein zweites `#define` mit falscher Form, jetzt auch S57; der Abbruch zu S51 bei `#switch-end`. Sie und neun Grenzfälle sind umformuliert; diese Änderungen hat noch kein Prüfer gelesen. | bei der Textprüfung am Ende von M2.2 |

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

Diese ganze Etappen-Beschreibung gibt den Stand am Ende von M1 wieder, auch wo sie im Präsens steht. Was der Lexer seit Aufgabe
M2.1 tut und was ein Token vermerkt, steht unter Etappe M2 und in `src/lexer/Token.h`.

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

Der Besitzer hat S1 bis S18 am 25.12.2026 und S19 am 26.12.2026 beantwortet (Teil 2.1). In M1 galten die Fälle oben trotzdem.
Nach der Antwort auf L9 (26.12.2026) hat Aufgabe M2.1 diese Abbrüche durch die Antworten ersetzt. Ein Teil der Fälle von S7, S14
und S17 hängt an neuen Fragen; dort bricht der Lexer jetzt mit S43, S44 oder S45 ab (Etappe M2, *Offene Fragen*).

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
- M2.1 (fertig, 26.12.2026): `tests/current-stage.txt` bekommt den Inhalt `M2`. Der Lexer setzt die Antworten auf S2 bis S19
  um; jeder Abbruch `open question S<n>` in Etappe M1, *Offene Fragen*, fällt weg (neue Abbrüche: S43 bis S45, unten). Dazu die
  Überträge Nr. 16 und 18. Zu jeder Antwort gibt es Einheitentests, für S9 auch
  diesen: In `#define X "\q \`, `b" \` und `z` auf drei Zeilen gehört `z` zur Direktive.
- M2.2: Bibliothek `ipp::preprocessor`, die alle Direktiven verarbeitet und kein Makro ersetzt:
  - Lexer: `EndOfDirective` und der Vermerk über einen Fehler vor einem Token (Teil 2.8, Nr. 21 bis 23).
  - Wo eine Direktive beginnt und was zu ihr gehört (S8, S9, S11, S12, S18, S19), liest der Präprozessor am Vermerk
    `directivePart` jedes Tokens (Doku-Kommentar von `DirectivePart` in `src/lexer/Token.h`).
  - Die Form jeder Direktive (S21, S27, S32, S38), auch die Parameterliste und der Ersatztext eines `#define`; die Zeile eines
    Fehlers (S31 Teil 3).
  - `#define`, `#undef` (auch mit mehreren Namen, S40), `#ifdef`, `#ifndef`, `#else`, `#endif` (S35, S40).
  - `Target`, `Arch` und ihre Werte: das Verbot, sie zu definieren oder zu entfernen (Spec 16.2, S36), und der Fehler für `Target`
    und `Arch` hinter `#ifdef` (F35 Teil b) und `#ifndef` (L9, Punkt 1). Ihre Werte sind hinter `#ifdef` und `#ifndef` erlaubt;
    definiert sind genau die Werte, die zum Ziel passen, z.B. `win` und `x86_64` oder `linux`, `unix` und `x86_64` (S36).
  - `#switch-start` mit `Target` und `Arch`, `#case`, `#default`, `#switch-end` (F216, S39, S40). Steht `#default` vor einem `#case`,
    schaut der Präprozessor voraus, ob dahinter noch eines passt (S39, Folgerung).
  - `#error` (S20), fehlerhafte Blöcke (S22), Direktiven ohne passenden offenen Block und mitten in der Zeile (L9, Punkt 2; S40
    Teil 6), Warnungen in weggelassenen Zweigen (S34 Teil 2).
- M2.3: das Ersetzen von Makros (S23, S25, S26, S28 bis S31, S33, S41, S42) mit der Herkunft der Tokens (Teil 2.8, Nr. 19); eigene
  Makros in `#switch-start` und `#case` und der Vergleich von Zahlen (S36); Importe aus Makros (S37; Teil 2.8, Nr. 26). Vorher
  schreibt der Controller die Abbrüche für S49, S52 und S53 unter *Offene Fragen* auf.
- M2.4: Anmeldung in `createStageChecks`. Der Präprozessor verarbeitet auch die Tokens einer Datei mit Lexer-Fehlern (S24),
  außer bei ungültigem UTF-8 (S3); das zeigen Einheitentests. Das Testgerüst überspringt die Präprozessor-Tests solcher
  Dateien weiter nach Grund (b). README, Abschnitt *Current state*.
- M2.5: Abschluss mit denselben Schritten wie M0.3. Dazu trägt der Controller die Regeln aus Spec 16 ohne `.ipp`-Datei (Bericht
  `m2-questions.md`, Teil 7) in Teil 2.5 ein und legt sie dem Besitzer vor.

**Offene Fragen:** S44 bis S48 und L11 in der Fassung für S43 bis S48 liegen dem Besitzer vor (Entwurf 4); S49 bis S57, die erweiterte
Fassung von L11 und den Randfall zu S43 Teil 3 legt ihm der
Controller mit dem Bericht über M2.2 vor. S43 ist beantwortet, gilt aber noch nicht vorab (L11). In allen Fällen unten endet der
Lexer oder der Präprozessor mit `llvm::report_fatal_error` und dem Text `open question S<n>`. Kein Test erwartet dort etwas.

**Abbrüche des Präprozessors in M2.2.** Begriffe:
- *Direktive* heißt hier nur eine mit Direktivennamen, also nicht `#foo`. Ein Direktivenname, der selbst in einer Direktive steht (auch
  in einer Zeile wie `#foo #endif`), beginnt keine neue Direktive; für ihn gelten S38, S50 und S18.
- Eine Direktive steht *mitten in der Zeile*, wenn vor ihr auf ihrer Zeile etwas anderes als Leerraum und Kommentare steht; wie weit
  sie dann reicht, steht im Fragen-Dokument unter S40 (Folgerung zu Teil 6).
- *Ersatztext* ist alles in einem `#define` hinter dem ersten Token, wenn dieses ein Name oder ein Schlüsselwort ist; steht dort etwas
  anderes oder nichts, hat das `#define` keinen Ersatztext. Steht direkt hinter diesem Token ein `(`, beginnt der Ersatztext erst
  hinter dem nächsten `)`; gibt es keines, hat das `#define` auch keinen.
- *Weggelassen* ist auch alles in einem Block, der nach S22 ganz wegfällt.

Der Präprozessor bricht zum Teil auch dort ab, wo sich die Optionen nicht unterscheiden. S46, S47, S50 bis S52, S54, S56 und S57 gelten
auch in einem weggelassenen Zweig. S48 und S55 gelten nur in einem verwendeten, S49 nur, wenn beide Direktiven in einem verwendeten Zweig
stehen. Treffen mehrere Fälle auf eine Direktive zu, nennt der Abbruch den ersten in der Reihenfolge S51, S47, S56, S50, S46, S48, S52,
S54, S49, S55, S57.
- S46: ein `#error`, hinter dem genau ein Token steht, und das ist ein String oder Textblock mit `u8`.
- S47: eine Direktive am Anfang ihrer Zeile, in der der Lexer außerhalb des Ersatztexts etwas als Fehler gemeldet hat, das kein Token
  ergibt. Ein nicht geschlossener Block-Kommentar zählt nicht.
- S48 Teil 1: ein richtig geschriebenes `#error`, dessen String oder Textblock auf einer anderen Zeile beginnt als der, auf der
  `#error` steht.
- S48 Teil 2: ein `#error` am Anfang seiner Zeile, hinter dem mehrere Tokens stehen, darunter mindestens ein String oder Textblock (mit
  oder ohne `u8`), und ein `#error` mitten in der Zeile, hinter dem mindestens einer steht.
- S49: In drei Fällen ist danach *offen*, ob ein Name definiert ist: der Name eines `#define` mitten in der Zeile, dessen Tokens die
  richtige Form haben; bei einem `#undef` mitten in der Zeile jeder Name vor der ersten Stelle mit falscher Form; bei einem `#undef` am
  Anfang seiner Zeile jeder Name, der hinter einem verbotenen und vor der ersten Stelle mit falscher Form steht. Fehler des Lexers
  zählen für die Form nicht. Ein unter jeder Option verbotener Name (`Target`, `Arch`, ein Wert, der beim Ziel definiert ist, ein
  Schlüsselwort) ist nie offen. Der Abbruch kommt erst, wenn ein `#ifdef` oder `#ifndef` einen offenen Namen abfragt, ein `#define` am
  Anfang seiner Zeile ihn definiert (nicht als Parameter oder im Ersatztext), ein `#switch-start` ihn abfragt oder er in den Klammern eines
  `#case` steht, jeweils auch, wenn die Form dieser Direktive falsch ist. Entfernt ihn ein `#undef` am Anfang einer Zeile, ist er danach
  nicht mehr offen, sondern nicht definiert.
- S50: ein Direktivenname in einer Direktive außerhalb des Ersatztexts.
- S51: eine Direktive hinter `#switch-start`, solange noch kein `#case` oder `#default` dieses Blocks da war, auch wenn keines mehr
  kommt. Ausgenommen sind das erste `#case` oder `#default` selbst und jedes `#switch-end`, auch mit falscher Form oder mitten in der
  Zeile: Es schließt den Block unter jeder Option (S40 Teil 4 und 6).
  Ausgenommen sind auch `#else` und `#endif`: Kein Block kann dort begonnen haben, ohne dass der Präprozessor schon abgebrochen hat, also
  sind diese beiden unter jeder Option falsch (L9, Punkt 2; S39 Teil 3).
- S52 Teil 1: ein `#switch-start`, hinter dem genau ein Token steht, und das ist ein Wert, der beim aktuellen Ziel definiert ist, z.B.
  `win` beim Ziel Windows.
- S52 Teil 3: ein `#case`, in dessen Klammern genau ein `-` und dahinter eine ganze Zahl stehen, wenn hinter dem `#switch-start` des
  Blocks nicht `Target` oder `Arch` steht. Hinter diesen beiden ist es unter jeder Option falsch.
- S54: ein `#define` oder `#undef` am Anfang seiner Zeile, das einen Wert aus der Tabelle in Spec 16.2 definieren oder entfernen will,
  der beim aktuellen Ziel nicht definiert ist; bei `#undef` nur vor dem ersten verbotenen Namen und vor der ersten Stelle mit falscher
  Form. In einem weggelassenen Zweig außerdem ein
  `#switch-start`, hinter dem genau ein solcher Wert steht, und ein `#case` hinter `#switch-start Target`, das einen solchen Wert von
  `Arch` nennt, und umgekehrt, weil ein Makro dieses Namens dort richtig sein könnte (S34 Teil 2).
- S55: ein `#case` oder `#default`, dessen Zweig gilt, wenn man die Makros nimmt, die an seiner Stelle definiert sind, und hinter dem im
  selben Block ein `#case` mit einem Namen steht, den ein `#define` oder `#undef` zwischen beiden definiert oder entfernt, gleich ob es dort
  wirkt.
- S56: eine Direktive mitten in der Zeile, wenn das erste Token hinter ihrer Zeile vermerkt, dass zwischen dem Token davor und ihm ein
  Fehler des Lexers steht (Teil 2.8, Nr. 23).
- S57: eine Direktive am Anfang ihrer Zeile, die eine falsche Stelle hat, wenn die erste auf einer früheren Zeile steht als das Ende der
  Direktive. Bei einem `#define` mit Ersatztext zählt statt des Endes der Direktive das letzte Token vor dem Ersatztext. Ist nur die
  Direktive als Ganze falsch, z.B. ein zweites `#else`, zählt die Zeile ihres Namens als diese Stelle.

**In M2.2 noch nicht gebaut** ist, was ein ersetztes Makro braucht:
- Der Präprozessor endet mit `llvm::report_fatal_error` und einem Text, der M2.3 nennt, wenn in einem verwendeten Zweig hinter
  `#switch-start` ein eigenes, definiertes Makro steht oder in `#case` eines Blocks mit `Target` oder `Arch`. Trifft an derselben
  Direktive auch ein Fall von oben zu, geht dieser vor.
- In einem weggelassenen Zweig prüft er die Werte in `#case`, auch doppelte, nur, wenn hinter `#switch-start` `Target` oder `Arch`
  steht. Den Rest holt M2.3 nach.
- Namen von Makros im Code gibt er unverändert weiter. Eine Direktive in einem Makro-Aufruf (S30) verarbeitet er wie jede andere.

**Abbrüche des Lexers.** *Code-Token* heißt hier: ein Token, das zu keiner Direktive gehört. Eine
Direktive ist auch eine mit falschem Namen wie `#foo` (S18).
- S43: Mit `<` ist hier das Zeichen gemeint, auch als Anfang von `<=`, `<<`, `<<=`, `<<<` oder `<<<=`, aber nicht in einem
  Kommentar, in einem Literal oder in einem Import-Pfad. S43 prüft der Lexer schon an diesem Zeichen, also vor S44 und S45.
- S43 Teil 1 und 3: ein `<` außerhalb von Direktiven, wenn beides gilt: Zwischen dem letzten Code-Token davor und ihm steht eine
  Direktive, und irgendwo davor in der Datei beginnt eine Direktive, vor der als letztes Code-Token `import` oder `from` steht.
  Der Lexer bricht deshalb auch in Fällen ab, in denen sich die Optionen nicht unterscheiden, z.B. in `import <a`, `#define X`
  und `< b` auf drei Zeilen.
- S43 Teil 2: ein `<`, vor dem als letztes Token derselben Direktive `import` oder `from` steht, und ein `<` außerhalb von
  Direktiven, vor dem als letztes Code-Token `import` oder `from` und dazwischen keine Direktive steht: jeweils, wenn zwischen
  beiden etwas steht, das der Lexer als Fehler meldet und das kein Token ergibt. Ausnahme: Steht zwischen beiden ein Pfad ohne
  `>`, gibt es keinen Abbruch, auch wenn dahinter noch ein anderer Fehler steht; das `<` ist dann der Operator (Folgerung unter
  S17).
- S44: eine Zeile, die zu einer Direktive gehört und mit einem nicht geschlossenen Zeichen-Literal, String oder Import-Pfad endet,
  wenn direkt vor dem Zeilenumbruch eine gerade Anzahl von `\` steht, mindestens zwei.
- S45: ein Import-Pfad mit `>` auf seiner Zeile, der ein `\` enthält.

**Erwartet am Ende von M2:** 195 Lexer- und 184 Präprozessor-Tests bestehen. 378 Phasen-Tests sind wegen der Etappe
übersprungen und 23 nach Grund (b). Kein Test schlägt fehl. (Zahlen aus dem Bericht `m2-questions.md`, Teil 6.) Die Phasen-Tests
vergleichen nur die Zeilen der Fehler. Ob ein Makro richtig ersetzt wird, prüfen in M2 allein die Einheitentests; der Bericht
nennt in Teil 7 jede Regel aus Spec 16, zu der es keine `.ipp`-Datei gibt.

**Überträge:** aus Teil 2.8 Nr. 7, 9, 19, 21 bis 23, 26 und 27; dazu Nr. 10 und 11, spätestens in M2.5.

**Orte der Dokumente:** Entwurf 1, Tabelle *Dokumente*.

# Arbeitsplan – LLVM-Compiler für i++

Stand: 24.12.2026 · Branch: `ipp-reference` des Repositorys `ippLang/ipp-llvm`

> **Art dieses Dokuments:** Arbeitsdokument im Sinn von Entwurf 3.2. Es legt **kein Sprachverhalten** fest.
> Verbindlich für die Sprache ist allein die Spec, für Ablauf, Architektur und Tests der Entwurf `docs/entwurf.md`
> (*der Entwurf*). Widerspricht dieser Plan dem Entwurf, gilt der Entwurf.
>
> **Schreibweise:** wie im Entwurf (Kopf, *Klarstellung zur Schreibweise*). *Entwurf 5* meint Abschnitt 5 des
> Entwurfs, *Spec 2.3* Abschnitt 2.3 der Spec, *L1* die Frage L1 im Fragen-Dokument `docs/fragen.md`. In Tabellen
> steht `\|` für das Zeichen `|`.

**Ziel:** den LLVM-Compiler nach dem Entwurf in den Etappen M0 bis M12 bauen. Dieser Stand plant M0 im Einzelnen.
Die Aufgaben einer Etappe `M<n>` ab M1 schreibt der Controller am Ende der Etappe davor als eigenen Abschnitt in
Teil 3 (Etappen-Beschreibung, `AGENTS.md` 3); `<n>` ist ein Platzhalter für die Nummer.

---

## Teil 1 – Stand

| Was | Stand |
|---|---|
| Aktuelle Etappe | M0; Aufgabe M0.2 umgesetzt, in Prüfung |
| Datei der aktuellen Etappe | `tests/current-stage.txt` (Inhalt `M0`) |
| Fertige Etappen | keine |
| Submodul | `fe3eea1` (Branch `ipp-reference` der Java-Version, Commit vom 10.12.2026) |
| Freigabe des Entwurfs | erteilt am 24.12.2026 |

---

## Teil 2 – Listen

### 2.1 Offene Fragen (Entwurf 4)

Keine offene Frage. Beantwortet am 24.12.2026 (jeweils A, Wortlaut im Fragen-Dokument):

| Nr. | Thema | Antwort |
|---|---|---|
| L1 | Einteilung der Fragen und Ablauf bei einer Sprachfrage | A und A (Entwurf 4) |
| L2 | Regeln aus Java-Entwurf 4.1 und der Test-README, die noch nicht in der Spec stehen | A: gelten wie die Spec, bis sie dort stehen |
| L3 | Ein Pull Request je Aufgabe oder je Etappe? | A: je Etappe |

### 2.2 Verworfene Prüfer-Funde (`AGENTS.md` 2.2, Punkt 2)

Noch keine.

### 2.3 Freigegebene längere Funktionen (Entwurf 9.1, Regel 2)

| Datei | Funktion | freigegeben am | Grund |
|---|---|---|---|

Noch keine.

### 2.4 Stände des Submoduls (Entwurf 3, *Spec-Stand*)

| Commit | Datum des Commits | übernommen in Aufgabe | Bemerkung |
|---|---|---|---|
| `fe3eea1` | 10.12.2026 | M0.1 | erster Stand |

### 2.5 Fehlende Tests und Test-Abweichungen (Entwurf 3.1, Punkte 2 und 3)

Noch keine. Am 24.12.2026 geprüft: Alle 274 `.ipp`-Dateien unter `valid/`, `invalid/`, `programs/` und `run/` im
Stand `fe3eea1` haben einen gültigen Kopfkommentar nach der Test-README mit einer Etappe ab M1.

### 2.6 Name Mangling (Entwurf 6.5, 8 Punkt 2)

Wird in M4 und M8 festgelegt.

### 2.7 Eingebaute Hilfsfunktionen des Compilers (Entwurf 6.9)

Wird ab M3 geführt.

### 2.8 Überträge und offene Textfunde (`AGENTS.md` 2.2 und 3)

| Nr. | Thema | fällig |
|---|---|---|
| 1 | Welche Kodierung `print` und `println` unter Linux schreiben, legt die Spec im Stand `fe3eea1` nicht fest (Entwurf 10). Prüfen, ob die Spec es inzwischen regelt; sonst Sprachfrage nach Entwurf 4. | vor M5 |
| 2 | Die Änderungen nach Runde 3 der Textprüfung (Funde R1 bis R22) hat kein Prüfer mehr gelesen (`AGENTS.md` 2.2, Punkt 3). Dem Besitzer am 24.12.2026 vorgelegt; er hat den Entwurf freigegeben. Die Prüfung am Ende von M0 (M0.3) liest sie mit. | M0.3 |
| 3 | Was die Regel `DLL_PATH` aus Java-Entwurf 4.1 (Kopie neben das Programm) für eine `.so` unter Linux bedeutet: Sprachfrage nach Entwurf 4. | vor M10 |
| 4 | Nach der Freigabe vom Bauenden festgelegte Änderungen am Entwurf (Liste im Kopf des Entwurfs) dem Besitzer vorlegen. | M0.3 |

### 2.9 Abgeschaltete Pässe von LLVM (Entwurf 6.6)

Wird in M12 geführt.

---

## Teil 3 – Aufgaben

### Globale Vorgaben (gelten für jede Aufgabe)

- Gearbeitet wird nur im Worktree der Etappe (`AGENTS.md` 2.4), nie im Checkout von `main`.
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
   `20` (heute `17`). Die README, Abschnitt *Current state*, beschreibt danach den neuen Stand. Das Verhalten bleibt: Die Tests `smoke-linux` und
   `smoke-windows` bestehen. `smoke-windows` wird künftig auch ohne Wine angelegt und dann übersprungen (Entwurf 7).
8. **Build:** `-Wall -Wextra -Werror=switch` für jedes Ziel dieses Repositorys.

**Erwartet nach dem Prüfbefehl:** Kein Test schlägt fehl. `smoke-linux`, `smoke-windows`, `clean-code`,
`known-deviations` und die Einheitentests ohne spätere Etappe laufen und bestehen. Jeder Phasen-Test einer
`.ipp`-Datei wird mit dem Grund `stage M<d> is later than current stage M0` übersprungen (`<d>` ist ein Platzhalter
für die Nummer der Etappe der Datei). Hat eine Datei einen ungültigen Kopfkommentar, ist das eine Test-Abweichung:
Der Implementer meldet sie dem Controller, der sie nach Entwurf 3.1, Punkt 3 einträgt.

### Aufgabe M0.3: Abschluss von M0 (Controller)

- [ ] Prüfung am Ende der Etappe durch mindestens zwei unabhängige Prüfer (Entwurf 3.1, Punkt 4).
- [ ] Offene Fragen der Etappe dem Besitzer vorlegen (Entwurf 4).
- [ ] Etappen-Beschreibung für M1 in Teil 3 schreiben; Teil 1 nachführen.
- [ ] Pull Request `ipp-m0` → `ipp-reference` nach `AGENTS.md` 2.4.

---

## Pause (24.12.2026, angeordnet vom Besitzer)

**Stand:** Branch `ipp-m0`, Commit dieses Abschnitts. Prüfbefehl vom Controller frisch nachgeprüft:
143 ausgeführt / 781 übersprungen / 0 fehlgeschlagen, 0 Compiler-Warnungen (`LC_ALL=C`, `grep '\[-W'`).

**Erledigt:**
- M0.1 vollständig.
- M0.2 umgesetzt (Commits `2e024dd`, `a395189`, `7a5583d`, `9024aea`) und Korrekturrunde 1 nach der ersten
  Code-Prüfung (`4480ac2`): Warnungen, Regel 11, deutsche Kommentare, Unterschied 9 (g1 bis g6), `NOLINT` nur in
  Kommentaren, fehlende Tests, Aufteilung der Testdateien.
- LLVM neu gebaut mit GoogleTest (ein Versuch, 948 s).
- Texte nach der Freigabe geändert (Liste im Kopf des Entwurfs); Textprüfung Runde 1 eingearbeitet.

**Offen, in dieser Reihenfolge:**
1. Textprüfung Runde 2 ist gelaufen (geprüft `9024aea..5e9ea45`): F1 bis F13 aus Runde 1 bis auf F5 behoben;
   neu 2 Important, 6 Minor, noch nicht eingearbeitet. Die zwei wichtigen:
   - N1: Was die drei zusätzlichen Phasen-Tests einer `invalid/`-Datei prüfen, steht nicht im Entwurf; nach einer
     Lesart schlagen ab M1 die Lexer-Tests der 9 Dateien unter `invalid/analyzer/` mit `// expect-warning` fehl.
     Vorschlag des Prüfers: Regel g7 in Entwurf 7, Unterschied 9.
   - N2: Offen ist, ob die Änderungen nach der Freigabe sofort gelten oder erst nach Zustimmung des Besitzers.

   Danach Runde 3 (`AGENTS.md` 2.2). Alle Prüfberichte liegen außerhalb des Repositorys in
   `/run/media/richard/2TB/CompilerDevelopment/ipp-llvm-reviews/` (`m02-textreview2.md` usw.).
2. Code-Prüfung Runde 2 durch einen neuen Prüfer über `9024aea..4480ac2`, mit Negativprüfungen in einer Kopie
   (die Korrekturrunde hat sie nicht wiederholt).
3. Offene Lesart: Das Testgerüst erfasst `.ipp`-Dateien auch in Unterordnern von `valid/` und `invalid/<Phase>/`;
   das Java-Testgerüst nicht (`Files.list`). Im Stand `fe3eea1` ist keine Datei betroffen. In Unterschied 9
   aufnehmen oder dem Besitzer vorlegen.
4. Aufgabe M0.3 (Prüfung am Ende der Etappe, Vorlage an den Besitzer mit Teil 2.8 Nr. 2 und 4, Etappen-Beschreibung
   M1, Pull Request).

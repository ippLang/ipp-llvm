# AGENTS.md – LLVM-Compiler für i++

> **Art dieses Dokuments:** Arbeitsdokument im Sinn von Entwurf 3.2 (`docs/entwurf.md`). Einstieg für jede
> KI-Sitzung (und jeden Menschen), die an diesem Repository arbeitet. Es legt **kein Sprachverhalten** fest. Es fasst
> die Arbeitsregeln zusammen.
>
> **Vorrang:** Widerspricht dieses Dokument der Spec, gilt für die Sprache die Spec. Widerspricht es dem Entwurf,
> gilt für Ablauf, Architektur und Tests der Entwurf; für die Aufgaben gilt der Arbeitsplan.
>
> **Stand:** 26.12.2026. Abschnitt 4 *Projektstand* gilt für diesen Tag. Was danach nach `ipp-reference` gemergt wurde,
> zeigt `git log` von `origin/ipp-reference`; den Stand der laufenden Etappe `M<n>` zeigen auf ihrem Arbeitsbranch
> `ipp-m<n>` Arbeitsplan Teil 1 und `git log`.
>
> **Begriffe** (*Besitzer*, *Bauender*, *LLVM-Compiler*, *Java-Version*, *Submodul*, *Ziel*, *Stufe*, *Etappe*,
> *Spec-Abweichung*, *Test-Abweichung*, *B1* … *L1* … *S1* …) wie im Kopf des Entwurfs. Dazu:
> - *Controller*: die Hauptsitzung einer Etappe. Sie plant, schreibt Texte, startet Unteragenten, führt Git-Befehle
>   mit Wirkung nach außen aus und spricht mit dem Besitzer.
> - *Implementer*: ein Unteragent, der Code schreibt.
> - *Prüfer*: ein neu gestarteter, nur lesender Unteragent, der eine Aufgabe oder einen Text prüft.
>
> Alle Angaben in spitzen Klammern, etwa `<Nummer>` oder `<Branch>`, sind Platzhalter.

---

## 1. Worum es geht

Dieses Repository baut einen **Compiler für die Sprache i++ mit LLVM** in C++20 (Programm `ippc`). Er übersetzt für
Windows x86-64 und Linux x86-64. Mit der Java-Version (`ippLang/CompilerInfrastructure`) teilt er nur die Spec und
die `.ipp`-Testdateien; beide liegen im Submodul `external/CompilerInfrastructure/`. Die Dokumente und ihre Pfade
stehen in Entwurf 1, Tabelle *Dokumente*.

**Vor jeder Arbeit liest du:**
- den Kopf des Entwurfs und die Entwurf-Abschnitte 1 bis 5 und 7;
- Entwurf 9 und 9.1, wenn deine Aufgabe Code schreibt oder prüft;
- den Kopf und Teil 3, *Globale Vorgaben*, des Arbeitsplans;
- die Test-README im Submodul (`external/CompilerInfrastructure/src/test/resources/ipp/README.md`);
- den Abschnitt der Spec, den deine Aufgabe betrifft.

**Einrichten:** README, Abschnitte *Folder layout* und *LLVM build*. Geklont wird der Branch `ipp-reference`
(`git clone -b ipp-reference …`), weil `main` das Submodul nicht enthält; danach holt `git submodule update --init` das
Submodul.

---

## 2. Regeln (gelten für dich und jeden Unteragenten)

### 2.1 Die Spec ist bindend

- Es gibt **keine Spec-Abweichung**, auch keine gekennzeichnete (Entwurf 2, Anti-Ziele; Entwurf 3.1).
- **Der Bauende entscheidet keine Sprachfrage.** Legt die Spec einen Fall nicht eindeutig fest, gilt Entwurf 4:
  Die Frage kommt ins Fragen-Dokument, eine Zeile in Arbeitsplan Teil 2.1, und nichts, was davon abhängt, wird
  gebaut, bis die Antwort in der Spec steht und das Submodul diesen Stand hat. Ausnahmen: die Regeln aus L2 und
  L9 und die Regel aus L6 (`\` am Ende einer Direktivenzeile) nach Entwurf 3.1, Punkt 1.
- Kein Test erwartet etwas für einen offenen Fall.
- Frei wählen darf der Bauende nur, was Entwurf 8 aufzählt, und jede Einzelheit, die der Entwurf nicht festlegt,
  solange sich nichts von außen Sichtbares ändert.

### 2.2 Jeder Text hat genau eine Lesart

- Es gelten die Schreibregeln aus Entwurf 3.2.
- **Prüfung von Texten** (Festlegung des Bauenden nach dem Vorbild von Java-Entwurf 3.2, *Prüfung*):
  1. Vor jedem Commit, der eine `.md`-Datei dieses Repositorys ändert, liest ein neu gestarteter Prüfer ohne Kontext
     jede geänderte Datei vollständig, dazu den ganzen Entwurf und die Abschnitte der Spec, der Test-README und des
     Java-Entwurfs, auf die die Dateien verweisen. Er bekommt keine Zusammenfassung der Sitzung und keine
     Begründungen des Verfassers. Er meldet jede Stelle, die er auf mehr als eine Weise verstehen kann.
  2. Der Controller prüft jede gemeldete Stelle selbst. Ist die zweite Lesart plausibel, wird die Stelle
     umformuliert. Hängt die Auflösung an einer Entscheidung des Besitzers, wird sie eine Frage nach Entwurf 4. Ist
     sie nicht plausibel, trägt er die Meldung mit Begründung in Arbeitsplan Teil 2.2 ein.
  3. Danach liest ein **neuer** Prüfer dieselben Unterlagen und den Hinweis, welche Stellen geändert wurden. Das
     wiederholt sich, bis eine Runde keine neue plausible Stelle meldet. Meldet Runde 3 noch plausible Stellen, trägt
     der Controller sie in Arbeitsplan Teil 2.8 ein und legt sie dem Besitzer vor; danach darf committet werden.
  4. Für eine Aufgabe, die nur `.md`-Dateien, `.gitmodules` und den Stand des Submoduls ändert (z.B. M0.1), gilt
     allein dieser Ablauf, nicht der aus Abschnitt 3.

### 2.3 Verbote und erlaubte Befehle

- **Nie etwas in einem Browser oder GUI-Programm öffnen** (`xdg-open`, `start`, `open`), auch keine Testberichte.
  Testergebnisse kommen aus der Konsole (`ctest --output-on-failure`).
- **Keine `.html`- oder `.htm`-Hilfsdateien schreiben.**
- **Im Submodul nie eine Datei ändern** und dort nichts committen (Entwurf 3, *Spec-Stand*).
- **Nichts im Repository der Java-Version ändern** und nie in ihrem Checkout arbeiten (Entwurf 4.1).
- Nie `git stash`, `git reset`, `git rebase` oder `--force`.
- Keine neue Abhängigkeit ohne Zustimmung des Besitzers (Entwurf 3, *Abhängigkeiten*).
- Unteragenten (Implementer und Prüfer) führen nur diese Befehle aus:
  - lesende Befehle (z.B. `ls`, `cat`, `grep`, `find`), auf dem Host oder in der Sandbox;
  - in der Sandbox von CLion über `flatpak run --command=bash com.jetbrains.CLion -c '<Befehle>'` (Entwurf 3):
    `cmake`, `ctest`, `ninja` und `scripts/build-llvm.sh`; nie auf dem Host;
  - `python3` mit einem Skript unter `scripts/` dieses Repositorys;
  - die Programme, die der Build erzeugt, und `wine` für erzeugte Windows-Programme;
  - lesende `git`-Befehle; `git add` und `git commit` auf dem eigenen Arbeitsbranch;
  - `rm -rf` nur für Build-Ordner (`build/`, `cmake-build-*/` im Worktree) und für `llvm-build/`, wenn die Aufgabe
    es ausdrücklich verlangt;
  - `clang-tidy` und `clang-format` aus der Sandbox von CLion
    (`/app/extra/clion/bin/clang/linux/x64/bin/clang-tidy`,
    `/app/extra/clion/plugins/clion-radler/DotFiles/linux-x64/clang-format`);
  - Skripte, die sie selbst geschrieben haben, außerhalb des Repositorys (z.B. im temporären Ordner der Sitzung),
    wenn diese nur Befehle dieser Liste und lesende Befehle aufrufen;
  - in einem eigenen Ordner außerhalb des Repositorys (z.B. im temporären Ordner der Sitzung): `mkdir`, `cp`, `tar`,
    `diff` und `python3` mit selbst geschriebenen Skripten (L8; vom Besitzer stammt die Erlaubnis, die Einzelheiten
    dieses Punkts sind Festlegungen des Bauenden). Auch ein solches Python-Skript ruft nur Befehle dieser
    Liste und lesende Befehle auf. Lesen dürfen alle diese Befehle überall; geschrieben wird nur in diesen Ordner.
    Beispiel: eine Kopie von `src/` und `tests/`, in die der Prüfer absichtlich Fehler einbaut, um zu sehen, ob die
    Tests sie bemerken. Gegenbeispiel: `cp` in den Worktree, nach `ipp-llvm/` oder nach `llvm-install/`.
    **Klarstellung:** Die Liste der Abhängigkeiten in Entwurf 3 nennt nur, was dieses Repository selbst braucht; die
    eigenen Skripte der Unteragenten gehören nicht dazu.

  `git fetch`, `git merge`, `git push`, `git worktree`, `git submodule` mit Wirkung auf das Submodul und Pull
  Requests führt nur der Controller aus.
- **Prüfer** ändern keine Datei des Repositorys und benutzen dieselbe Liste ohne `git add` und `git commit`. Eigene
  Skripte und Kopien (nach den letzten zwei Punkten der Liste) dürfen sie außerhalb des Repositorys anlegen und die
  Skripte ausführen; Build und Tests dürfen sie in einem eigenen Build-Ordner außerhalb des Repositorys laufen lassen.

### 2.4 Branches, Commits, Pull Requests

- **`ipp-reference`** ist der gemeinsame Branch (Entwurf 3, *Branches*). `main` wird nicht geändert.
- **Arbeitsbranch:** Jede Etappe arbeitet auf einem eigenen Branch `ipp-m<n>` (`<n>` ist die Nummer der Etappe), der
  von `origin/ipp-reference` abzweigt, in einem eigenen Worktree neben dem Ordner `ipp-llvm/`:
  `git worktree add ../ipp-llvm-m<n> -b ipp-m<n> origin/ipp-reference`. Danach holt `git submodule update --init` in
  diesem Worktree das Submodul (ohne die Testdateien bricht das Konfigurieren mit CMake ab), und man wechselt dort
  nicht mehr den Branch.
- **Pull Request** (einer je Etappe, L3, Entwurf 3, *Branches*):
  1. `git fetch`, `git merge origin/ipp-reference`, dann alle Tests (Abschnitt 5). Kein Test darf fehlschlagen.
  2. `git push origin ipp-m<n>`, dann ein Pull Request mit Basis `ipp-reference`, nie `main`. Die Beschreibung nennt
     die Aufgaben, ihre Commits und das Testergebnis in der Meldeform aus Abschnitt 2.5.
  3. Gemergt wird mit Merge-Commit, und zwar durch den Besitzer.
  4. Die nächste Etappe beginnt erst nach diesem Merge.
- **Merge-Konflikte:** Fügen beide Seiten nur Zeilen hinzu, bleiben beide erhalten, die von `origin/ipp-reference`
  zuerst. Ändern beide Seiten dieselbe Stelle, bricht der Controller den Merge mit `git merge --abort` ab und fragt
  den Besitzer.
- **Commits:** Eine Aufgabe ergibt einen Commit oder wenige. Commit-Nachrichten sind englisch und beginnen mit dem
  Bereich:
  - eine Stufe: `Lexer:`, `Preprocessor:`, `Parser:`, `Analyzer:`;
  - eine Stufe: `IRGen:`, `Passes:`, `Codegen:`, `Linker:`;
  - gemeinsame Bibliotheken: `AST:`, `Diagnostics:`;
  - sonst: `Driver:`, `Tests:`, `Docs:`, `Build:`.

  Für jeden Commit gilt:
  - Eine Korrekturrunde heißt `<Bereich>: <Thema>, fix round <k> (review of <alt>..<neu>) (M<n>.<m>)`. `M<n>.<m>` ist
    die Nummer der Aufgabe, z.B. `M1.1`.
  - Jede Nachricht endet mit der Co-Authored-By-Zeile, die die Umgebung für Commits vorgibt.
  - Committet wird mit `git -c user.name=Hermes -c user.email=hermes@localhost commit`.

### 2.5 Tests ehrlich melden

- Ein Ergebnis wird als **"N ausgeführt / M übersprungen / K fehlgeschlagen"** gemeldet, wie Entwurf 7, *Meldeform*,
  es festlegt; nie nur als "grün".
- Starte nie zwei Builds oder Testläufe im selben Build-Ordner gleichzeitig, auch nicht in Unteragenten.
- Was "grün" heißt, legt Entwurf 7 fest.

---

## 3. Arbeitsweise

Grundlage ist die Antwort des Besitzers B4 (Wortlaut im Fragen-Dokument): "wie Java (Implementer + frische Prüfer je
Aufgabe, PR nach ipp-reference, Merge durch dich)". Die Einzelheiten unten sind Festlegungen des Bauenden nach dem
Vorbild der Regeldatei der Java-Version (`external/CompilerInfrastructure/CLAUDE.md` 2.3).

- **Ablauf je Aufgabe:**
  1. Ein Implementer schreibt den Code und die Einheitentests.
  2. Ein Prüfer prüft gegen Spec, Entwurf (besonders 9 und 9.1) und Arbeitsplan. Er baut, führt die Tests aus und
     prüft mindestens drei Vermutungen, indem er Code ausführt, nicht nur liest.
  3. Meldet der Prüfer Funde, folgt eine Korrekturrunde durch denselben Implementer.
  4. Danach prüft ein **neuer** Prüfer nur die Änderungen dieser Runde (`<alt>..<neu>`).

  Die Schritte 3 und 4 wiederholen sich, bis eine Nachprüfung keinen Fund mehr meldet. Meldet die Nachprüfung der
  fünften Korrekturrunde noch einen Fund, fragt der Controller den Besitzer, wie es weitergeht.
- **Schwere der Funde:** *Critical* und *Important* lösen eine Korrekturrunde aus, ebenso *Minor* in Code, Tests oder
  einer festen Regel. Ein *Minor*, der nur den Text einer offenen Frage betrifft, geht als Übertrag in Arbeitsplan
  Teil 2.8.
- Ein Prüfer meldet jeden Fund mit Schwere, `datei:zeile` und einem Vorschlag. Der Vorschlag für eine Lücke der Spec
  heißt immer "neue Frage nach Entwurf 4", nie eine Entscheidung.
- **Unbestätigte Aussagen sind Funde.** Schreibt ein Prüfer "konnte nicht prüfen" oder "nur durch Lesen geprüft" für
  ein Verhalten, das zur Aufgabe gehört, gilt das als offener Fund, bis ein Lauf es zeigt.
- **Prüfung am Ende einer Etappe:** mindestens zwei voneinander unabhängige Prüfer (Entwurf 3.1, Punkt 4).
- **Jede Etappe beginnt in einer frischen Sitzung.** Die Etappen-Beschreibung für Etappe `M<n>` schreibt der
  Controller am Ende von Etappe `M<n−1>` in Arbeitsplan Teil 3: Ziel und Umfang (Entwurf 5), die verbindlichen Regeln,
  die Orte der Dokumente, die offenen Fragen der Etappe und die Überträge aus früheren Etappen.
- **Unteragenten antworten kurz** (höchstens etwa 15 Zeilen) und schreiben Einzelheiten in eine Datei außerhalb des
  Repositorys, z.B. in den temporären Ordner der Sitzung. Der Controller überträgt, was bleiben muss, in den
  Arbeitsplan.
- **Höchstens zwei Unteragenten gleichzeitig**, damit das Nutzungslimit nicht reißt.
- **Pause-Protokoll:** Sagt der Besitzer "Pause", beendet jeder Agent nur seinen laufenden Schritt. Schlägt dann kein
  Test fehl, committet er den Stand, sonst nicht. In beiden Fällen schreibt er auf, was erledigt ist, was offen ist
  und wo es weitergeht. Danach startet er nichts Neues.
- **Fragen an den Besitzer:** Mit dem Besitzer wird **deutsch** gesprochen. Fragen stehen als Text im Chat, und die
  Sitzung wartet auf seine Antwort. Jede Frage ist in sich geschlossen: der betroffene Wortlaut (zitiert), frühere
  Antworten des Besitzers dazu (zitiert, mit Datum), ein Beispiel, die Optionen als beobachtbares Verhalten und eine
  Empfehlung mit Grund. Jede Fragenrunde endet mit einer Übersicht: entschieden / jetzt gefragt / später (und wo es
  festgehalten ist).

---

## 4. Projektstand (26.12.2026)

- **Aktuelle Etappe:** steht in Arbeitsplan Teil 1 und in `tests/current-stage.txt`.
- **Entwurf:** freigegeben am 24.12.2026; den späteren Änderungen hat der Besitzer mit den Antworten auf L4 bis L7, L9
  und L10 zugestimmt (Wortlaut im Fragen-Dokument). Fragen und Antworten stehen in Arbeitsplan Teil 2.1.
- **Java-Version:** Regeln für das Nebeneinander in Entwurf 4.1.
- **Vorhanden auf `ipp-reference`** (Stand `3c64f55`):
  - Etappe M0: die Dokumente, das Submodul, das CMake-Projekt mit Presets, `scripts/build-llvm.sh`, der Umgebungs-Test
    `src/main.cpp`, das Testgerüst und die Clean-Code-Prüfung;
  - Etappe M1: der Lexer (`src/lexer/`) und die Meldungen (`src/diagnostics/`).
- **LLVM:** `llvm-project` Branch `main`, 24.0.0git, mit lld und GoogleTest (`LLVM_INSTALL_GTEST=ON`), Ziel-Backend
  `X86`, `Release` mit Assertions; neu gebaut am 24.12.2026 in Aufgabe M0.2 (948 s, ein Versuch).
- **Submodul:** `external/CompilerInfrastructure` auf `fe3eea1` (Branch `ipp-reference` der Java-Version, Commit vom
  10.12.2026).

---

## 5. Praktisches

- **Bauen und testen** (im Worktree, Ordner `build/debug`, in der Sandbox von CLion):

  ```
  flatpak run --command=bash com.jetbrains.CLion -c 'cmake --preset debug && cmake --build --preset debug && ctest --preset debug'
  ```

  In CLion: Profil `debug`, Run-Konfiguration *All CTest* mit **Run** (nicht Debug) starten.
- **Code-Stil und Clean Code:** Entwurf 9 und 9.1.
- **Testdateien:** Die `.ipp`-Dateien liegen im Submodul und werden hier nie geändert (Abschnitt 2.3). Eigene Tests
  dieses Repositorys liegen unter `tests/`.

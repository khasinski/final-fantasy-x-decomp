# Final Fantasy X — architektura efektów bitewnych

Analiza wersji PAL `SCES_504.90` obejmuje wszystkie 584 overlaye z grupy `0x11` i 99 548 wystąpień funkcji. Po dopasowaniu kodu C najwięcej informacji o pierwotnej organizacji projektu dają **tablice funkcji, deskryptory obiektów i programy zapisane w danych scen**.

Dobrym przykładem są kontenery `09117` i `09201`. W całym rozpoznanym przedziale kodu `[0x01B00828, 0x01B0A51C)` mają identyczne bajty, w tym 64 funkcje. Różnią się danymi kamery i już pierwszymi instrukcjami programu Opus pod adresem `0x01B0FC00`. Żeby zrozumieć różnice między tymi scenami, warto zacząć od porównania ich programów.

## Najważniejsze odkrycie — system obiektowy Ego

W 116 overlayach zachowały się **2323 deskryptory z 75 różnymi nazwami typów**. Wszystkie 4414 wskaźników metod trafiają w początki funkcji rozpoznane przez narzędzia projektu. Dla każdej nazwy liczba metod i nazwa powiązanego typu są spójne między kontenerami.

[EgoClass](overlays/shared/ego/ego.h) opisuje 16-bajtową nazwę, liczbę metod pod `+0x10`, wskaźnik `base` pod `+0x14` i tablicę metod od `+0x18` na EE. Typy zachowują szerokość wskaźników platformy. [EgoNode](overlays/shared/ego/node/node.h) i `EgoListItm` mają na początku wskaźnik `klass`. Przy wywołaniu metody o sygnaturze decyduje rodzina obiektu.

[Tabela klas, metod i funkcji C](docs/ego-methods.tsv) zawiera 247 powiązań dla wszystkich 4414 wskaźników. Kolumna `images` wskazuje obrazy korzystające z danej implementacji. Adres w `reference_address` dotyczy obrazu z `reference_image`. Nazwy klas pochodzą z danych gry, a nazwy metod opisują zaobserwowane zachowanie. `EgoBs` nie ma metod.

- W `09047` [inicjalizator grupy](overlays/shared/ego/character/targets_init.c) zapisuje adres `0x01B025B0`, czyli deskryptor `EgoTgts`. Jego metoda `visit` to `methods[1]` pod offsetem `+0x1C`. Ta metoda [przechodzi listę dzieci od końca](overlays/shared/ego/node/node_visit.c).
- W tym samym kontenerze [konstruktor zadania](overlays/shared/ego/task/task_init.c) zapisuje adres `0x01B02790`, czyli `EgoTask`. [Pętla zadań](overlays/shared/ego/task/task_queue.c) wywołuje `run`, czyli `methods[2]` pod offsetem `+0x20`. [Implementacja](overlays/shared/ego/task/task.c) sprawdza flagi zadania i wywołuje jego funkcję.
- W `09115` druga metoda `EgoAncBld` prowadzi do [emitera sprite’ów](overlays/group11/09115_aerospark/sprite_emitter_update.c). Każdy z pięciu obrazów z tą klasą ma inną implementację wizyty. W `09433` [emiter](overlays/group11/09433_ring_appearance/attachment_visit.c) odczytuje pozycję stawu postaci.

### Hipoteza o hierarchii typów

Pole nazwane roboczo `base` zwykle wskazuje kolejny nazwany deskryptor. Jeśli interpretować je jako odsyłacz do typu bazowego, otrzymujemy między innymi poniższe łańcuchy. Strzałka prowadzi od typu wyspecjalizowanego do prawdopodobnego typu bazowego.

- `EgoChr` → `EgoCtrl` → `EgoNode` → `EgoBs2`
- `EgoCamMat` → `EgoStdMat` → `EgoMat` → `EgoCtrl`
- `EgoAncBld` → `EgoRing` → `EgoTbl` → `EgoCtrl`
- `EgoTask` → `EgoTaskItm` → `EgoListItm` → `EgoBs2`

`EgoBs` ma pusty odsyłacz. W każdej kopii `EgoBs2` pole wskazuje na zerowe słowo pod własnym offsetem `+0x1C`. Nie ma podstaw do dopisania tam relacji z `EgoBs`. Z samych rekordów nie wynika też, czy Square używało C++, makr w C, czy generatora kodu.

## Wspólny cykl życia efektu

[MsEffectFileNumber i MsEffectRead](src/game/battle/ms_effect.c) rozróżniają numer logiczny efektu, numer pliku na płycie oraz klucz aktywnej instancji. Efekty postaci i zdarzeń korzystają z tego samego adresu ładowania `0x01B00000`. To również [górna granica zwykłej sterty](src/game/main/mem.c).

Dla efektu postaci typu 2 kod startowy działa w stanie 4. `MsEffectReady` przełącza stan na 5, `MsEffectTerminate` oczekuje stanu 5 i ustawia 6, a `MsEffectFree` wywołuje `release`. Zdarzenia typu `0x80` mają osobny stan. W obu przypadkach [MsEffectProcess](src/game/battle/ms_effect.c) najpierw uruchamia rezydentny Opus, a następnie aktywne efekty.

[Główna pętla gry](src/game/main/sg_main.c) wywołuje dwie fazy z [nagłówka overlayu](include/ffx/effect_overlay.h). Faza 0 (`beforeCamera`, `+0x0C`) poprzedza obsługę kamery. Faza 1 (`drawPass`, `+0x10`) przypada na przebieg rysowania przed `op_ot_draw`. Nazwy faz powinny opisywać moment wywołania. Przykładowo [09114](overlays/group11/09114_ixion_summon/ixion_summon_wait_motion.c) aktualizuje scenę w fazie 0, a w fazie 1 pozostawia pustą funkcję.

## Sześć profili overlayów

Podział łączy obserwacje o sposobie wykonania, układzie nagłówka i pakowaniu zasobów. Pokazuje, które kontenery warto badać razem. Oryginalny podział na biblioteki, katalogi i zespoły Square pozostaje nieznany.

### 226 — zadania i podmiana funkcji w nagłówku

Początkowo `+0x0C` wskazuje tę samą pustą funkcję co `+0x08`. Po sprawdzeniu gotowości zasobów i ruchu funkcja z `+0x10` zapisuje do nagłówka dwa nowe adresy. We wszystkich 226 obrazach faza 0 uruchamia grupę 1, a faza 1 kolejno grupy 0 i 2. Wszystkie prowadzą do [wspólnej pętli zadań](overlays/shared/task/effect_run_tasks.c).

Widać to w [09053](overlays/shared/battle/cast_motion_wait.c) i [09062](overlays/shared/battle/effect_wait_ready.c). Graf wywołań zbudowany wyłącznie z początkowych adresów pomija właściwy przebieg sceny.

**80 z tych 226 overlayów ma dodatkowy interpreter z 53 operacjami.** We wszystkich tablicach funkcje mają takie same przesunięcia względem pierwszej. W [09206](overlays/shared/script/script_control.c) tablica zaczyna się pod `0x01B00FB0`, a w [09478](overlays/group11/09478_zanmato/script_flow.c) pod `0x01B01110`. Granice plików C przecinają tę samą rodzinę operacji w różnych miejscach.

Operacja 0 czeka, 5 wywołuje podprogram, 6 wraca, 8 czeka na funkcję zwrotną, 12 kończy wykonanie, a [24 ustawia głębię ekranu](overlays/shared/script/effect_script_camera.c). [Podstawowa pętla interpretera](overlays/shared/script/script_interpreter.c) występuje 70 razy. [Pozostałe 10 kopii](overlays/families/wakka_shots/shot_script.c) najpierw sprawdza `Sg_GetCurExecFrames`.

### 131 — rozszerzenia Opus

[Rezydent](src/game/op/op_effect.c) tworzy pulę 0. [Overlay](overlays/shared/script/opus/script_start.inc.c) używa puli 1 o pojemności 512 i pobiera program z pozycji 0 tabeli 1 OEF2. Dokładnie te 131 obrazów ma niepustą tabelę 1.

[OpusCallbacks](include/ffx/types_op.h) rozszerza wspólny nagłówek o rozmiarze `0x40`. [Interpreter](src/game/op/opus.c) używa bitu 8 instrukcji do wyboru tablicy poleceń pod `+0x7C`. [Pętla rysowania](src/game/op/opp_anim.c) używa bitu 7 selektora do wyboru tablicy pod `+0x78`.

We wszystkich 131 obrazach pod `+0x58` jest wskaźnik funkcji. W [09065](overlays/shared/script/opus/runtime.c) usuwa ona odwołania do zasobów z tabeli 8 OEF2. Pod `+0x64` zwykle znajduje się adres ośmiobajtowej funkcji. W `09168` i `09169` prowadzi on do [wiązania danych cząstek](overlays/group11/09168_dispel/bind_particle_callbacks.c).

Porównanie uporządkowanych sekwencji `hash_res` daje osiem grup. Największa obejmuje 117 obrazów. Normalizacja maskuje adresy wewnętrzne, więc może ukryć zmianę celu wywołania. Dla pary `09117` i `09201` identyczność kodu potwierdza dodatkowo bezpośrednie porównanie bajtów.

### 116 — obiekty Ego

Te obrazy zawierają opisane wyżej nazwane deskryptory. W opcjonalnej części nagłówka pola od `+0x20` do `+0x38` są puste, a `+0x3C` zawiera adres funkcji. Najlepszym punktem wejścia do rekonstrukcji jest `09047`, gdzie można prześledzić zarówno węzły sceny, jak i zadania.

W `09047` mamy 17 deskryptorów i 32 wpisy metod. [Obie fazy](overlays/shared/ego/effect_tick.c) korzystają ze stanu pod `0x01B00044`. Funkcja `beforeCamera` pod `0x01B030C8` sprawdza gotowość zasobów i ruchu. Od stanu 4 funkcja `drawPass` pod `0x01B031A8` uruchamia kolejkę zadań, odwiedza transformację i dwa korzenie sceny. Zgłasza koniec efektu, kiedy kolejka jest pusta, a drugi korzeń nie ma dzieci.

### 50 — dwa dodatkowe wpisy

W opcjonalnej części nagłówka obsadzone są tylko `+0x20` i `+0x3C`. W 38 obrazach zachowały się oba napisy `tt_scene_init` i `tt_scene_close`. Wszystkie 38 mają pusty wskaźnik kamery ATEL. Pozostałe 12 łączy z nimi układ nagłówka. Ich pochodzenie wymaga dalszej analizy.

### 40 — klienci RCEF

[09237](overlays/group11/09237_malboro_bad_breath/target_hit.c) tworzy zadania za pośrednictwem [rezydentnego schedulera RCEF](src/game/rc/rcefMain.c). We wszystkich 40 obrazach `+0x04` prowadzi do `rcefMainFini`, `+0x08` i `+0x0C` ustawiają środowisko, a `+0x10` wywołuje `rcefMainProcRunAfter`. Rezydent kończy efekt po wykonaniu wszystkich zadań.

### 21 — osobna konfiguracja PPP

Każdy obraz zawiera oddzielny blok [HeapCfg](include/ffx/particle_slot.h) zaczynający się od `0x31` lub `0x32`. Offset części wynosi `0x20 + 16 * partCount`, a tabela 8 we wszystkich katalogach OEF2 jest pusta. [09227](overlays/group11/09227_worm_swallow/effect_init.c) przekazuje `0x01D01550` bezpośrednio do `_pppInitData` i osobno ładuje OEF2 spod `0x01D15500`.

## Granice zasobów i wyjątek 09252

W 584 obrazach wykryto **645 katalogów OEF2**. Jeden katalog ma 531 obrazów, dwa ma 49 obrazów, a po cztery mają cztery obrazy. Narzędzie rozpoznaje prefiks zasobu, sprawdza układ [katalogu](include/ffx/oef2.h) i granice [nagłówka relokacji](src/game/op/op_oef2.c).

Pole `+0x1C` w 532 obrazach wskazuje pakiet kamery ATEL, a w 51 jest puste. W jedynym pozostałym obrazie, `09252`, wskazuje bezpośrednio katalog OEF2 pod adresem `0x01B0CD80`. Program Opus zaczyna się pod `0x01B0D310`. Ustalenie, czy ten obraz trafia do [MsAtelCamRegist](src/game/battle/ms_atel.c), wymaga śledzenia wykonania gry.

W `09237` kamera znajduje się za OEF2, a w `09047` przed nim. Użycie `+0x1C` jako uniwersalnej granicy początku zasobów pomija część bloków.

## Proponowana kolejność rekonstrukcji

1. **Ego.** Wszystkie 116 obrazów korzysta ze wspólnego opisu deskryptora. Węzły i zadania mają osobne sygnatury metod. Asercje układu obowiązują na EE.
2. **Interfejs overlayów.** Rozdzielić wspólny nagłówek od rozszerzeń. Dodać do grafu wywołań adresy funkcji instalowane po starcie.
3. **Opus.** Porównać programy `09117` i `09201`. Na tej parze sprawdzić, które różnice scen da się wyjaśnić samymi danymi.
4. **Interpreter 53 operacji.** Opisać argumenty każdej operacji i zbudować deasembler. Sprawdzić go na obu wariantach pętli.
5. **Format kontenera.** Odtworzyć pakowanie kamer ATEL, katalogów OEF2 i bloków PPP. Przed przenoszeniem plików C sprawdzić, czy odtworzone tablice i dane również dają oryginalne bajty.

## Jak odtworzyć analizę

Po [wyodrębnieniu kontenerów](overlays/README.md) uruchom w katalogu głównym projektu poniższe polecenia.

```sh
python3 -P tools/overlay_map.py
python3 -P tools/overlay_architecture.py
python3 -P tools/overlay_architecture.py --container 9047
python3 -P tools/overlay_architecture.py --all > build/overlay-map/architecture.json
```

[Indekser](tools/overlay_architecture.py) odczytuje obrazy z płyty, granice funkcji z lokalnej mapy oraz bieżące manifesty weryfikatora. Podaje adresy EE i pasujące pliki C. Podział na funkcje i porównania po normalizacji podlegają [ograniczeniom mapy](tools/overlay_map.py). Wnioski opierają się na analizie statycznej. [Angielski raport techniczny](docs/OVERLAY_ARCHITECTURE.md) zawiera dodatkowe szczegóły weryfikacji.

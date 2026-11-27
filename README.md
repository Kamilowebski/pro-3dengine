# Silnik 3D Z

Projekt w C++ do laboratorium 7 z grafiki komputerowej. FreeGLUT otwiera okno, obsługuje zdarzenia i dostarcza gotowe bryły. GLM oblicza macierz rzutowania, a OpenGL rysuje scenę.

## Uruchomienie w CLionie na Windows

Ścieżki poniżej zakładają instalację MSYS2 w `C:/msys64`. Jeśli brakuje kompilatora lub bibliotek, uruchom poniższą komendę w terminalu **MSYS2 UCRT64**.

```sh
pacman -S --needed mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-freeglut mingw-w64-ucrt-x86_64-glm
```

1. Otwórz folder projektu w CLionie przez **File → Open**. CLion wczyta `CMakeLists.txt`.
2. W **Settings → Build, Execution, Deployment → Toolchains** dodaj toolchain **MinGW** i ustaw **Toolset** na `C:/msys64/ucrt64`. W **C++ Compiler** powinien pojawić się `C:/msys64/ucrt64/bin/g++.exe`. Możesz użyć CMake i Ninja wbudowanych w CLiona. [Instrukcja JetBrains dla Windows](https://www.jetbrains.com/help/clion/quick-tutorial-on-configuring-clion-on-windows.html)
3. W **Settings → Build, Execution, Deployment → CMake** wybierz ten toolchain w profilu **Debug**. W polu **CMake options** wpisz `-DCMAKE_PREFIX_PATH=C:/msys64/ucrt64` i zatwierdź. [Profile CMake w CLionie](https://www.jetbrains.com/help/clion/cmake-profile.html)
4. Na górnym pasku wybierz konfigurację `engine_z` i kliknij **Run ▶**. Jeśli Windows zgłosi brak biblioteki DLL, w **Run → Edit Configurations → engine_z → Environment variables** ustaw `Path=C:\msys64\ucrt64\bin;$Path$`. [Konfiguracje uruchomieniowe w CLionie](https://www.jetbrains.com/help/clion/run-debug-configuration.html#environment-variables)

### Uruchomienie z terminala

W terminalu **MSYS2 UCRT64**, w folderze projektu, użyj tych poleceń.

```sh
pacman -S --needed mingw-w64-ucrt-x86_64-cmake mingw-w64-ucrt-x86_64-ninja
cmake -S . -B build -G Ninja
cmake --build build
./build/engine_z.exe
```

## Sterowanie

| Klawisz lub gest | Działanie |
| --- | --- |
| `P` | Rzut perspektywiczny, aktywny po uruchomieniu |
| `O` | Rzut ortogonalny |
| `1`, `2`, `3` | Ustawienie tempa animacji na 30, 60 lub 120 FPS |
| Przeciągnięcie lewym przyciskiem myszy | Obrót widoku |
| `R` | Przywrócenie początkowego widoku |
| `F` | Przełączenie pełnego ekranu |
| `Esc` | Zamknięcie programu |

## Jak działa kod

- [`Engine.hpp`](src/Engine.hpp) zawiera `EngineConfig`. Przed uruchomieniem można ustawić rozmiar i tryb okna, rzut, kolor tła, tempo animacji, obsługę wejścia, podwójne buforowanie i test głębokości. Pole `depthBuffer` steruje użyciem bufora Z, którego przydział zależy od formatu okna wybranego przez sterownik.
- [`Engine.cpp`](src/Engine.cpp) tworzy okno i rejestruje funkcje zwrotne. FreeGLUT wywołuje je po naciśnięciu klawisza, ruchu myszy, zmianie rozmiaru okna albo upływie czasu. Wskaźnik `active_` pozwala funkcjom zwrotnym odwołać się do działającego obiektu `Engine`.
- `tick()` mierzy czas od poprzedniej aktualizacji, wywołuje `update()`, zgłasza odrysowanie i ustawia kolejny timer. Demo obraca bryły o 35° na sekundę, więc zmiana limitu FPS zmienia płynność, a prędkość obrotu jest liczona w stopniach na sekundę.
- `display()` czyści bufory, oblicza w GLM macierz rzutu z aktualnymi proporcjami okna i wywołuje `draw()`. Bufor Z przechowuje głębokość fragmentów, dzięki czemu OpenGL może odrzucić fragmenty zasłonięte przez bliższą geometrię. Przy podwójnym buforowaniu gotową klatkę pokazuje `glutSwapBuffers()`.
- [`Primitives.cpp`](src/Primitives.cpp) udostępnia sześcian, kulę i czajnik w wersji pełnej lub siatkowej. [`main.cpp`](src/main.cpp) definiuje `Demo : public Engine` i ustala pozycje, kolory i obroty brył. `glPushMatrix()` i `glPopMatrix()` ograniczają transformacje każdej bryły do niej samej.
- `Esc` wywołuje `glutLeaveMainLoop()`. Zamknięcie okna krzyżykiem również kończy pętlę FreeGLUT. Program wraca wtedy do `main()`, a lokalny obiekt `Demo` jest niszczony.

## Pokaz na obronie

1. Uruchom demo. Porównaj dwa żółte sześciany. Mają ten sam rozmiar w scenie i różnią się współrzędną Z. W perspektywie bliższy wydaje się większy. Naciśnij `O`, żeby pokazać oba w tej samej skali, i `P`, żeby wrócić do perspektywy.
2. Naciśnij `1`, a potem `3`. Pokaż zmianę ustawionego FPS na pasku tytułu. Wyjaśnij, że kąt obrotu zależy od czasu między aktualizacjami.
3. Przeciągnij scenę myszą, przywróć widok przez `R`, zmień rozmiar okna i przełącz pełny ekran klawiszem `F`. Na koniec zamknij program przez `Esc`.

## Źródła

- [OpenGL Programming Guide, rozdział 3 o transformacjach i rzutowaniu](https://pages.unipb.pt/~ellobo/cg/RedBook/chapter03.html)
- [OpenGL Tutorial, macierze modelu, widoku i rzutu](https://www.opengl-tutorial.org/beginners-tutorials/tutorial-3-matrices/)
- [GLM, funkcje rzutowania](https://glm.g-truc.net/0.9.9/api/a00243.html)
- [FreeGLUT, funkcje zwrotne, timer i gotowe bryły](https://github.com/freeglut/freeglut/blob/master/doc/api.md)
- [MSYS2, pakiet FreeGLUT dla UCRT64](https://packages.msys2.org/packages/mingw-w64-ucrt-x86_64-freeglut)

# Dokumentacja techniczna laboratorium 8

Silnik 3D Z pokazuje, jak OpenGL składa figury z kolejnych wierzchołków i jak wykorzystuje indeksy do rysowania brył. Demo uruchamia się od razu w galerii laboratorium 8. Wcześniejszą scenę można otworzyć jako niezależny projekt z wydania laboratorium 7. [Uruchomienie w CLionie](../README.md#uruchomienie-w-clionie-na-windows)

## Rysowanie prymitywów

`Vertex3D` przechowuje położenie `x, y, z` i kolor `r, g, b`. `Primitive3D::draw()` rejestruje położenia i kolory przez `glVertexPointer()` i `glColorPointer()`. Odstęp równy `sizeof(Vertex3D)` pozwala obu wskaźnikom czytać właściwe dane z kolejnych rekordów tej samej tablicy. Wywołanie `glDrawArrays(tryb, 0, liczbaWierzchołków)` odczytuje wierzchołki po kolei. [Implementacja](../src/Geometry.cpp)

| Tryb | Widoczny efekt |
| --- | --- |
| `GL_POINTS` | Każdy wierzchołek tworzy osobny punkt |
| `GL_LINES` | Każda para wierzchołków tworzy osobny odcinek |
| `GL_LINE_STRIP` | Kolejne odcinki łączą się w otwartą linię łamaną |
| `GL_LINE_LOOP` | Dodatkowy odcinek łączy ostatni wierzchołek z pierwszym |
| `GL_TRIANGLES` | Każda trójka wierzchołków tworzy niezależny trójkąt |
| `GL_TRIANGLE_STRIP` | Po pierwszym trójkącie każdy dodatkowy wierzchołek tworzy trójkąt z dwoma poprzednimi |
| `GL_TRIANGLE_FAN` | Wszystkie trójkąty mają wspólny pierwszy wierzchołek |
| `GL_QUADS` | Każda czwórka wierzchołków tworzy czworokąt |

Przykłady galerii są zapisane w `Lab8Scene.cpp`. Po rysowaniu przywracany jest poprzedni stan tablic wierzchołków. Projekt używa OpenGL 2.1, które udostępnia funkcje tablic klienckich i tryb `GL_QUADS`. [Galeria](../src/Lab8Scene.cpp) · [Specyfikacja OpenGL 2.1](https://registry.khronos.org/OpenGL/specs/gl/glspec21.pdf)

## Sześcian indeksowany

`IndexedCube` ma osiem geometrycznych narożników. W tablicy do renderowania są 24 rekordy, po cztery dla każdej ściany. Narożnik wspólny dla trzech ścian ma osobny rekord na każdej z nich, ponieważ ściany mają różne kolory i różne normalne. Normalna jest jednostkowym wektorem skierowanym na zewnątrz, prostopadłym do ściany. [Dane sześcianu](../src/Geometry.cpp)

Każda ściana to dwa trójkąty o lokalnych indeksach `0, 1, 2` oraz `0, 2, 3`. Łącznie jest 12 trójkątów i 36 indeksów. `glDrawElements()` pobiera z tablic cztery rekordy przypisane do ściany zgodnie z ich użyciem przez oba trójkąty. Wierzchołki trójkąta biegną przeciwnie do ruchu wskazówek zegara, gdy patrzymy od zewnątrz (CCW).

## Litera Z

`LetterZ` trzy razy rysuje ten sam indeksowany sześcian. Skaluje go do prostopadłościanu, a następnie ustawia dwa poziome ramiona i przekątną obróconą o 45°. Stos macierzy pozwala zastosować transformację osobno do każdego ramienia.

## Weryfikacja i pokaz

W CLionie zbuduj projekt, a następnie uruchom `geometry_test` albo wykonaj poniższe polecenie w terminalu MSYS2 UCRT64. Podaj katalog kompilacji używany w swoim profilu.

```sh
ctest --test-dir cmake-build-debug --output-on-failure
```

Test `geometria_lab8` odczytuje piksele z bufora OpenGL i sprawdza rysunek we wszystkich dziesięciu polach galerii. Sprawdza też kolory wszystkich sześciu ścian przy włączonym odrzucaniu tylnych ścian i oświetleniu testowym, co weryfikuje kolejność wierzchołków i kierunek normalnych. Na końcu sprawdza stan tablic i kod błędu OpenGL. [Kod testu](../tests/GeometryTest.cpp)

Podczas pokazu porównaj `GL_LINES`, `GL_LINE_STRIP` i `GL_LINE_LOOP`. Następnie wskaż wspólną przekątną obu trójkątów na schemacie indeksów ściany w kodzie. Na zakończenie obróć galerię myszą i pokaż trzy ramiona litery Z oraz zmianę rzutu klawiszami `P` i `O`.

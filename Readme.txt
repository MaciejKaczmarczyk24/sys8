============================================================================
Autor: Maciej Kaczmarczyk                                   25.05.2026
============================================================================

* Zawartosc:
============

Biezacy katalog zawiera rozwiazanie Cwiczenia 8 - Architektura Klient-Serwer
z uzyciem kolejek komunikatow standardu POSIX.

Sklada sie on z nastepujacych plikow:

1. server.c  - kod zrodlowy serwera (demona). Tworzy on wlasna kolejke do 
               odbierania zadan, odczytuje dzialania matematyczne 
               od klientow, wykonuje je i przesyla wynik do kolejki 
               konkretnego klienta.
2. client.c  - kod zrodlowy klienta. Tworzy on wlasna kolejke odbiorcza, 
               ktorej nazwa oparta jest na jego numerze PID[cite: 508]. Wczytuje z 
               klawiatury dzialanie, wysyla je do serwera i czeka na odpowiedz.
3. msg_q.c   - wlasny modul "opakowujacy" standardowe funkcje POSIX 
   msg_q.h     (np. mq_open, mq_send) zapewniajacy rygorystyczna obsluge 
               bledow (makro CheckError) i zwracajacy 0 w przypadku porazki.
4. common.h  - wspolny plik naglowkowy zawierajacy zdefiniowana nazwe glownej 
               kolejki serwera oraz ograniczenia buforow.
5. Makefile  - skrypt ulatwiajacy kompilacje oparta na zmiennych oraz 
               automatyczne uruchamianie procesow w terminalach xterm.

* Kompilacja i uruchomienie:
============================

Kolejki komunikatow standardu POSIX wymagaja linkowania z flaga -lrt. 
Proces ten jest w pelni zautomatyzowany.

Aby skompilowac oba programy, wpisz w terminalu:
  make

Aby skompilowac kod i automatycznie uruchomic serwer oraz dwoch klientow 
w niezaleznych oknach xterm[cite: 519], wpisz:
  make run

Aby usunac wygenerowane pliki wykonywalne i obiektowe, wpisz:
  make clean

* Klasyczne uruchomienie (reczne):
==================================

Jezeli wolisz uruchomic programy recznie w standardowych oknach terminala:

1. Najpierw uruchom serwer (bedzie dzialal w nieskonczonej petli):
   ./serwer

2. Otworz nowa karte/okno terminala i uruchom pierwszego klienta:
   ./klient

Klient dziala w petli az do momentu podania znaku konca pliku EOF 
(sekwencja klawiszy [Ctrl+D]). 
Serwer mozna bezpiecznie wylaczyc kombinacja [Ctrl+C] (SIGINT) - przechwyci 
on ten sygnal i samodzielnie posprzata swoja kolejke.
============================================================================
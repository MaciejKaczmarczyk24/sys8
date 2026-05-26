# --- KONFIGURACJA KOMPILATORA ---
CC = gcc
CFLAGS = -Wall -std=gnu99 -pedantic
LDFLAGS = -lrt

# --- NAZWY PLIKÓW WYKONYWALNYCH ---
SERVER_BIN = serwer
CLIENT_BIN = klient

# --- PLIKI ŹRÓDŁOWE I NAGŁÓWKOWE ---
WRAPPER_SRC = msg_q.c
SERVER_SRC = server.c
CLIENT_SRC = client.c
HEADERS = common.h msg_q.h

# --- PLIKI OBIEKTOWE ---
WRAPPER_OBJ = $(WRAPPER_SRC:.c=.o)
SERVER_OBJ = $(SERVER_SRC:.c=.o)
CLIENT_OBJ = $(CLIENT_SRC:.c=.o)

.PHONY: all clean run

all: $(SERVER_BIN) $(CLIENT_BIN)

# Reguła kompilacji wrappera
$(WRAPPER_OBJ): $(WRAPPER_SRC) $(HEADERS)
	$(CC) $(CFLAGS) -c $< -o $@

# Reguła kompilacji serwera
$(SERVER_BIN): $(SERVER_OBJ) $(WRAPPER_OBJ)
	$(CC) $(CFLAGS) $^ -o $@ $(LDFLAGS)

# Reguła kompilacji klienta
$(CLIENT_BIN): $(CLIENT_OBJ) $(WRAPPER_OBJ)
	$(CC) $(CFLAGS) $^ -o $@ $(LDFLAGS)

# Reguły do tworzenia plików .o z plików .c
%.o: %.c $(HEADERS)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(SERVER_BIN) $(CLIENT_BIN) *.o

# Uruchomienie z użyciem xterm
run: all
	@echo "Uruchamianie serwera i klientow w osobnych oknach xterm..."
	xterm -hold -title "SERWER" -bg darkred -fg white -e ./$(SERVER_BIN) &
	sleep 1 # Czekamy sekunde, by serwer na pewno zdazyl utworzyc kolejke
	xterm -hold -title "KLIENT 1" -bg darkgreen -fg white -e ./$(CLIENT_BIN) &
	xterm -hold -title "KLIENT 2" -bg darkgreen -fg white -e ./$(CLIENT_BIN) &
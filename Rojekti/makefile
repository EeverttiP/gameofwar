CC = gcc
CFLAGS = -Wall -std=c99 -pedantic
TARGET = game

# Source ja objekti tiedostot
SRC = GameOfLife.c grafiikka.c logiikka.c
OBJ = $(SRC:.c=.o)

# Rakennun
all: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJ) -lncursesw

# Compilee jokaisen tiedoston erikseen
%.o: %.c
	$(CC) $(CFLAGS) -c $<

# Compilee assemblyyn
asm:
	$(CC) $(CFLAGS) -S $(SRC)

# Puhdistus
clean:
	del /Q GameOfLife.o 2>nul
	del /Q grafiikka.o 2>nul
	del /Q logiikka.o 2>nul
	del /Q $(TARGET) 2>nul
	del /Q *.s 2>nul

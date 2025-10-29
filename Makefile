# Makefile para compilar el juego con Raylib

# Nombre del ejecutable
TARGET = raylib_game

# Directorios
SRC_DIR = src
INCLUDE_DIR = include
BUILD_DIR = build

# Archivos fuente
SOURCES = $(wildcard $(SRC_DIR)/*.c)
OBJECTS = $(SOURCES:$(SRC_DIR)/%.c=$(BUILD_DIR)/%.o)

# Compilador y flags
CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -I$(INCLUDE_DIR)
LDFLAGS = -lraylib -lm

# Flags específicos por plataforma
ifeq ($(OS),Windows_NT)
    LDFLAGS += -lopengl32 -lgdi32 -lwinmm
    TARGET := $(TARGET).exe
else
    UNAME_S := $(shell uname -s)
    ifeq ($(UNAME_S),Linux)
        LDFLAGS += -lpthread -ldl -lrt
    endif
    ifeq ($(UNAME_S),Darwin)
        LDFLAGS += -framework IOKit -framework Cocoa -framework OpenGL
    endif
endif

# Regla principal
all: $(BUILD_DIR) $(TARGET)

# Crear directorio de build
$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

# Compilar ejecutable
$(TARGET): $(OBJECTS)
	$(CC) $(OBJECTS) -o $@ $(LDFLAGS)
	@echo "Build complete: $(TARGET)"

# Compilar archivos objeto
$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c
	$(CC) $(CFLAGS) -c $< -o $@

# Ejecutar el juego
run: $(TARGET)
	./$(TARGET)

# Limpiar archivos compilados
clean:
	rm -rf $(BUILD_DIR) $(TARGET)

# Limpiar y recompilar
rebuild: clean all

# Información de debug
info:
	@echo "Sources: $(SOURCES)"
	@echo "Objects: $(OBJECTS)"
	@echo "Target: $(TARGET)"
	@echo "Compiler: $(CC)"
	@echo "CFlags: $(CFLAGS)"
	@echo "LDFlags: $(LDFLAGS)"

.PHONY: all run clean rebuild info

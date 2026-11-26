# ============================================================
# Compilation du projet LO21
#
# Prérequis :
#   - GCC (compilateur C)
#   - GNU Make (mingw32-make sous Windows)
#
# Commandes :
#   mingw32-make
#       Compile le projet et crée genetic_simulation.exe.
#
#   mingw32-make clean
#       Supprime les fichiers compilés et le dossier build.
#
#   mingw32-make run
#       Compile si nécessaire puis lance le programme.
#
#   mingw32-make run ARGS="--size 100 --seed 123"
#       Lance le programme avec des paramètres personnalisés.
#
# Organisation :
#   Les fichiers .c sont compilés séparément en fichiers .o
#   dans le dossier build/, puis assemblés en un exécutable.
#   Les fichiers .d permettent de détecter les changements
#   dans les fichiers d'en-tête (.h).
#
#   Sous Windows, utiliser mingw32-make dans PowerShell.
#   Sous Linux/macOS, utiliser make.
# ============================================================

CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -Werror -Wpedantic -O2 -Iinclude
LDLIBS = -lm

SRC_DIR = src
BUILD_DIR = build
TARGET = genetic_simulation

SRCS = $(wildcard $(SRC_DIR)/*.c) $(wildcard $(SRC_DIR)/utils/*.c)
OBJS = $(patsubst $(SRC_DIR)/%.c,$(BUILD_DIR)/%.o,$(SRCS))
DEPS = $(OBJS:.o=.d)

ifeq ($(OS),Windows_NT)
    MKDIR = if not exist "$(subst /,\,$(dir $@))" mkdir "$(subst /,\,$(dir $@))"
    RM = cmd /C rmdir /S /Q
    EXE = .exe
else
    MKDIR = mkdir -p $(dir $@)
    RM = rm -rf
    EXE =
endif

all: $(TARGET)$(EXE)

$(TARGET)$(EXE): $(OBJS)
	$(CC) -o $@ $^ $(LDLIBS)

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c
	$(MKDIR)
	$(CC) $(CFLAGS) -MMD -MP -c $< -o $@

run: all
	./$(TARGET)$(EXE) $(ARGS)

clean:
ifeq ($(OS),Windows_NT)
	-$(RM) "$(BUILD_DIR)"
	-del /Q "$(TARGET).exe" 2>NUL
else
	$(RM) $(BUILD_DIR) $(TARGET)
endif

-include $(DEPS)

.PHONY: all run clean

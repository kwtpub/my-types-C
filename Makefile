CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -I./src
SRC_DIR = src
BUILD_DIR = bin
TARGET = $(BUILD_DIR)/main

# Исходные файлы
SOURCES = $(SRC_DIR)/main.c \
          $(SRC_DIR)/types/bigFixedInt/bigFixedInt.c \
          $(SRC_DIR)/types/bigFixedInt/untils/bigFixedInt_untils.c \
          $(SRC_DIR)/types/bigInt/bigInt.c \
          $(SRC_DIR)/types/bigInt/utils/bigInt_utils.c

OBJECTS = $(SOURCES:$(SRC_DIR)/%.c=$(BUILD_DIR)/%.o)

# Основная цель
all: $(BUILD_DIR) $(TARGET)

# Создание директории для сборки
$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)
	mkdir -p $(BUILD_DIR)/types/bigFixedInt
	mkdir -p $(BUILD_DIR)/types/bigFixedInt/untils
	mkdir -p $(BUILD_DIR)/types/bigInt
	mkdir -p $(BUILD_DIR)/types/bigInt/utils

# Линковка
$(TARGET): $(OBJECTS)
	$(CC) $(CFLAGS) -o $@ $^

# Компиляция объектных файлов
$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c
	mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

# Запуск программы
run: $(TARGET)
	./$(TARGET)

# Очистка
clean:
	rm -rf $(BUILD_DIR)

# Пересборка
rebuild: clean all

.PHONY: all run clean rebuild 

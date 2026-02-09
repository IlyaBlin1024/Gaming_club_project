# ---------- Настройки ----------
BUILD_DIR   := build
SRC_DIR     := src
INCLUDE_DIR := include
TEST_DIR    := tests
GTEST_VER   := 1.17.0
GTEST_URL   := https://github.com/google/googletest/releases/download/v$(GTEST_VER)/googletest-$(GTEST_VER).tar.gz
GTEST_DIR   := $(TEST_DIR)/gtest/googletest-$(GTEST_VER)

CXX         := g++
CXXFLAGS    := -std=c++17 -Wall -Wextra -Werror -O2

MAIN_SRCS   := $(SRC_DIR)/main.cpp $(SRC_DIR)/club.cpp
MAIN_EXE    := $(BUILD_DIR)/club$(EXE_SUFFIX)

# ---------- Определение ОС ----------
ifeq ($(OS),Windows_NT)
    EXE_SUFFIX := .exe
    RM_CMD     := del /Q 2>nul || exit 0
    MKDIR_CMD  := mkdir
else
    EXE_SUFFIX :=
    RM_CMD     := rm -f
    MKDIR_CMD  := mkdir -p
endif

# ============================================================
# ОСНОВНАЯ ПРОГРАММА
# ============================================================

all: $(MAIN_EXE)

$(BUILD_DIR):
	$(MKDIR_CMD) $(BUILD_DIR)

$(MAIN_EXE): $(MAIN_SRCS) | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) -I$(INCLUDE_DIR) $(MAIN_SRCS) -o $@
	@echo "✅ Собрано: $@"

run: $(MAIN_EXE)
	@echo "Запуск программы на примере..."
	@$(MAIN_EXE) examples/valid.txt

# ============================================================
# ТЕСТЫ
# ============================================================

install-gtest:
	@echo "📥 Скачивание Google Test v$(GTEST_VER)..."
	@echo "   Ссылка: $(GTEST_URL)"
	$(MKDIR_CMD) $(TEST_DIR)/gtest
ifeq ($(OS),Windows_NT)
	cd $(TEST_DIR)\gtest && curl -L -o googletest.tar.gz $(GTEST_URL)
	cd $(TEST_DIR)\gtest && tar -xzf googletest.tar.gz
else
	cd $(TEST_DIR)/gtest && wget -q $(GTEST_URL) -O googletest.tar.gz
	cd $(TEST_DIR)/gtest && tar -xzf googletest.tar.gz
endif
	@echo "✅ Google Test установлен в $(GTEST_DIR)"

test: install-gtest
	@echo "🧪 Сборка и запуск тестов..."
	$(CXX) $(CXXFLAGS) -I$(INCLUDE_DIR) \
		-I$(GTEST_DIR)/googletest/include \
		-I$(GTEST_DIR)/googlemock/include \
		-I$(GTEST_DIR)/googletest \
		-I$(GTEST_DIR)/googlemock \
		tests/unit/AllTests.cpp \
		tests/unit/TestTime.cpp \
		tests/unit/TestParsing.cpp \
		tests/unit/TestLogic.cpp \
		tests/integration/TestIntegration.cpp \
		src/club.cpp \
		$(GTEST_DIR)/googletest/src/gtest-all.cc \
		$(GTEST_DIR)/googlemock/src/gmock-all.cc \
		-o $(BUILD_DIR)/run_tests$(EXE_SUFFIX)
	@echo ""
	@echo "=== Результаты тестов ==="
	@$(BUILD_DIR)/run_tests$(EXE_SUFFIX) || true

# ============================================================
# УБОРКА
# ============================================================

clean:
	@echo "🧹 Очистка скомпилированных файлов..."
	-$(RM_CMD) $(MAIN_EXE) 2>nul || true
	-$(RM_CMD) $(BUILD_DIR)/run_tests$(EXE_SUFFIX) 2>nul || true
ifeq ($(OS),Windows_NT)
	-if exist $(BUILD_DIR) rmdir /S /Q $(BUILD_DIR) 2>nul
else
	-$(RM_CMD) -rf $(BUILD_DIR) 2>/dev/null || true
endif

clean-all: clean
	@echo "🗑️ Полная очистка (включая Google Test)..."
ifeq ($(OS),Windows_NT)
	-if exist $(TEST_DIR)\gtest rmdir /S /Q $(TEST_DIR)\gtest 2>nul
else
	-$(RM_CMD) -rf $(TEST_DIR)/gtest 2>/dev/null || true
endif

# ============================================================
# ПОМОЩЬ
# ============================================================

help:
	@echo "Использование:"
	@echo "  make          - собрать основную программу (без зависимостей)"
	@echo "  make run      - запустить программу на примере из examples/"
	@echo "  make test     - собрать и запустить тесты (автоустановка Google Test v1.17.0)"
	@echo "  make clean    - удалить скомпилированные файлы"
	@echo "  make clean-all - полная очистка (включая локальный Google Test)"
	@echo "  make help     - эта справка"
	@echo ""
	@echo "💡 Основная программа НЕ требует установки библиотек!"
	@echo "   Прямая ссылка на Google Test:"
	@echo "   $(GTEST_URL)"

.PHONY: all run install-gtest test clean clean-all help
# 🎨 Texture Generator — Процедурный генератор текстур на C++

Визуальное приложение на C++/SFML для генерации процедурных текстур в реальном времени.

![C++](https://img.shields.io/badge/C++-17-blue)
![SFML](https://img.shields.io/badge/SFML-2.5+-green)
![License](https://img.shields.io/badge/license-MIT-yellow)

## ✨ Возможности

### 8 типов процедурных текстур:

| # | Тип | Описание |
|---|-----|----------|
| 1 | **Perlin Noise** | Классический шум Перлина с октавами |
| 2 | **Checkerboard** | Шахматный паттерн |
| 3 | **Gradient** | Радиальный градиент |
| 4 | **Waves** | Синусоидальные волны |
| 5 | **Marble** | Имитация мрамора |
| 6 | **Wood** | Текстура дерева (кольца) |
| 7 | **Voronoi** | Диаграмма Вороного |
| 8 | **Turbulence** | Турбулентный шум |

### Настройки:
- **Scale** — масштаб текстуры (1-32)
- **Octaves** — количество октав шума (1-10)
- **Persistence** — затухание октав (0.1-1.0)
- **Seed** — сид генератора (0-999)

### Управление:
| Клавиша | Действие |
|---------|----------|
| `1-8` | Выбор типа текстуры |
| `←/→` | Предыдущая/Следующая текстура |
| `R` | Случайный seed |
| `S` | Сохранить в PNG |
| `Space` | Перегенерировать |
| `Esc` | Выход |

---

## 📦 Зависимости

- **C++17** совместимый компилятор (GCC, Clang, MSVC)
- **CMake** 3.16+
- **SFML** 2.5+

---

## 🔧 Сборка

### Linux (Ubuntu/Debian)

```bash
# Установка зависимостей
sudo apt update
sudo apt install build-essential cmake libsfml-dev

# Сборка
cd texture_generator
mkdir build && cd build
cmake ..
make -j$(nproc)

# Запуск
./TextureGenerator
```

### Linux (Fedora)

```bash
sudo dnf install gcc-c++ cmake SFML-devel
cd texture_generator
mkdir build && cd build
cmake ..
make -j$(nproc)
./TextureGenerator
```

### macOS (Homebrew)

```bash
# Установка зависимостей
brew install cmake sfml

# Сборка
cd texture_generator
mkdir build && cd build
cmake ..
make -j$(sysctl -n hw.ncpu)

# Запуск
./TextureGenerator
```

### Windows (Visual Studio)

```powershell
# 1. Установите SFML: скачайте с https://www.sfml-dev.org/download.php
#    Распакуйте в C:\SFML

# 2. Сборка через CMake
cd texture_generator
mkdir build
cd build
cmake .. -DSFML_DIR="C:/SFML/lib/cmake/SFML"
cmake --build . --config Release

# 3. Скопируйте DLL из C:\SFML\bin в папку build\Release
# 4. Запустите build\Release\TextureGenerator.exe
```

### Windows (MSYS2/MinGW)

```bash
pacman -S mingw-w64-x86_64-cmake mingw-w64-x86_64-sfml mingw-w64-x86_64-gcc
cd texture_generator
mkdir build && cd build
cmake .. -G "MinGW Makefiles"
mingw32-make
./TextureGenerator.exe
```

---

## 📁 Структура проекта

```
texture_generator/
├── CMakeLists.txt          # Конфигурация сборки
├── README.md               # Документация
└── src/
    ├── main.cpp            # Точка входа, окно, UI логика
    ├── TextureGenerator.h  # Заголовочный файл генератора
    ├── TextureGenerator.cpp# Реализация генерации текстур
    ├── PerlinNoise.h       # Заголовочный файл шума Перлина
    ├── PerlinNoise.cpp     # Реализация шума Перлина
    ├── UI.h                # UI компоненты (кнопки, ползунки)
    └── UI.cpp              # Реализация UI
```

---

## 🎯 Алгоритмы

### Шум Перлина
Классическая реализация 2D шума Перлина с поддержкой октав (fBm — fractal Brownian motion). Используется как основа для мрамора, турбулентности и дерева.

### Диаграмма Вороного
Разбиение пространства на ячейки по ближайшим случайным точкам. Значение пикселя зависит от расстояния до границ ячеек.

### Мрамор
Комбинация синусоидальной функции и шума Перлина для создания естественных мраморных прожилков.

### Текстура дерева
Кольцевой паттерн на основе расстояния от центра с шумовыми искажениями.

---

## 🖼️ Сохранение текстур

Нажмите `S` для сохранения текущей текстуры в формате PNG. Файл будет сохранён в текущей директории с именем:
```
texture_<тип>_<seed>.png
```

---

## 📝 Лицензия

MIT License — используйте свободно.

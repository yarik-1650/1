import { useState } from 'react'
import './index.css'

function App() {
  const [activeTab, setActiveTab] = useState('overview')

  const textureTypes = [
    { id: 1, name: 'Perlin Noise', desc: 'Классический фрактальный шум с октавами', icon: '🌫️' },
    { id: 2, name: 'Checkerboard', desc: 'Шахматный паттерн с настраиваемым размером', icon: '♟️' },
    { id: 3, name: 'Gradient', desc: 'Радиальный градиент от центра', icon: '🔵' },
    { id: 4, name: 'Waves', desc: 'Интерференция синусоидальных волн', icon: '🌊' },
    { id: 5, name: 'Marble', desc: 'Имитация натурального мрамора', icon: '🪨' },
    { id: 6, name: 'Wood', desc: 'Годичные кольца древесины', icon: '🪵' },
    { id: 7, name: 'Voronoi', desc: 'Диаграмма Вороного', icon: '🔷' },
    { id: 8, name: 'Turbulence', desc: 'Турбулентный фрактальный шум', icon: '🌀' },
  ]

  const controls = [
    { key: '1-8', action: 'Выбор типа текстуры' },
    { key: '← / →', action: 'Пред./След. текстура' },
    { key: 'R', action: 'Случайный seed' },
    { key: 'S', action: 'Сохранить PNG' },
    { key: 'Space', action: 'Перегенерировать' },
    { key: 'Esc', action: 'Выход' },
  ]

  return (
    <div className="app">
      {/* Header */}
      <header className="header">
        <div className="header-content">
          <div className="logo">
            <span className="logo-icon">🎨</span>
            <div>
              <h1>Texture Generator</h1>
              <p className="subtitle">Процедурный генератор текстур на C++ / SFML</p>
            </div>
          </div>
          <div className="badges">
            <span className="badge badge-cpp">C++17</span>
            <span className="badge badge-sfml">SFML 2.5+</span>
            <span className="badge badge-cmake">CMake</span>
          </div>
        </div>
      </header>

      {/* Navigation */}
      <nav className="nav">
        {['overview', 'textures', 'controls', 'build', 'code'].map(tab => (
          <button
            key={tab}
            className={`nav-btn ${activeTab === tab ? 'active' : ''}`}
            onClick={() => setActiveTab(tab)}
          >
            {tab === 'overview' && '📋 Обзор'}
            {tab === 'textures' && '🖼️ Текстуры'}
            {tab === 'controls' && '🎮 Управление'}
            {tab === 'build' && '🔧 Сборка'}
            {tab === 'code' && '💻 Код'}
          </button>
        ))}
      </nav>

      {/* Content */}
      <main className="content">
        {activeTab === 'overview' && (
          <section className="section">
            <div className="card hero-card">
              <h2>🚀 Возможности</h2>
              <div className="features-grid">
                <div className="feature">
                  <span className="feature-icon">⚡</span>
                  <h3>Реальное время</h3>
                  <p>Генерация текстур 512×512 за миллисекунды</p>
                </div>
                <div className="feature">
                  <span className="feature-icon">🎛️</span>
                  <h3>Интерактивные параметры</h3>
                  <p>Ползунки для настройки масштаба, октав, персистентности и сида</p>
                </div>
                <div className="feature">
                  <span className="feature-icon">💾</span>
                  <h3>Экспорт в PNG</h3>
                  <p>Сохранение сгенерированных текстур одной кнопкой</p>
                </div>
                <div className="feature">
                  <span className="feature-icon">🎲</span>
                  <h3>8 алгоритмов</h3>
                  <p>Perlin Noise, Voronoi, Marble, Wood, Waves и другие</p>
                </div>
                <div className="feature">
                  <span className="feature-icon">🖥️</span>
                  <h3>Визуальный интерфейс</h3>
                  <p>Окно SFML с кнопками, ползунками и предпросмотром</p>
                </div>
                <div className="feature">
                  <span className="feature-icon">📐</span>
                  <h3>Кроссплатформенность</h3>
                  <p>Работает на Linux, macOS и Windows</p>
                </div>
              </div>
            </div>

            <div className="card">
              <h2>📁 Структура проекта</h2>
              <pre className="code-block">
{`texture_generator/
├── CMakeLists.txt          # Конфигурация сборки
├── README.md               # Документация
└── src/
    ├── main.cpp            # Точка входа, окно, UI
    ├── TextureGenerator.h  # Интерфейс генератора
    ├── TextureGenerator.cpp# Генерация текстур
    ├── PerlinNoise.h       # Шум Перлина (заголовок)
    ├── PerlinNoise.cpp     # Шум Перлина (реализация)
    ├── UI.h                # UI компоненты
    └── UI.cpp              # Реализация UI`}
              </pre>
            </div>
          </section>
        )}

        {activeTab === 'textures' && (
          <section className="section">
            <div className="card">
              <h2>🖼️ Типы процедурных текстур</h2>
              <div className="texture-grid">
                {textureTypes.map(tex => (
                  <div key={tex.id} className="texture-card">
                    <div className="texture-icon">{tex.icon}</div>
                    <div className="texture-info">
                      <span className="texture-num">{tex.id}</span>
                      <h3>{tex.name}</h3>
                      <p>{tex.desc}</p>
                    </div>
                  </div>
                ))}
              </div>
            </div>

            <div className="card">
              <h2>🧮 Настраиваемые параметры</h2>
              <div className="params-list">
                <div className="param-item">
                  <div className="param-header">
                    <strong>Scale</strong>
                    <span className="param-range">1 — 32</span>
                  </div>
                  <p>Масштаб паттерна текстуры. Больше значение = мельче детали.</p>
                </div>
                <div className="param-item">
                  <div className="param-header">
                    <strong>Octaves</strong>
                    <span className="param-range">1 — 10</span>
                  </div>
                  <p>Количество октав шума. Больше октав = больше детализации.</p>
                </div>
                <div className="param-item">
                  <div className="param-header">
                    <strong>Persistence</strong>
                    <span className="param-range">0.1 — 1.0</span>
                  </div>
                  <p>Затухание амплитуды между октавами. Меньше значение = мягче текстура.</p>
                </div>
                <div className="param-item">
                  <div className="param-header">
                    <strong>Seed</strong>
                    <span className="param-range">0 — 999</span>
                  </div>
                  <p>Сид генератора случайных чисел. Разный seed = уникальный результат.</p>
                </div>
              </div>
            </div>
          </section>
        )}

        {activeTab === 'controls' && (
          <section className="section">
            <div className="card">
              <h2>🎮 Управление</h2>
              <div className="controls-grid">
                {controls.map(ctrl => (
                  <div key={ctrl.key} className="control-item">
                    <kbd className="key">{ctrl.key}</kbd>
                    <span className="control-action">{ctrl.action}</span>
                  </div>
                ))}
              </div>
            </div>

            <div className="card">
              <h2>💡 Подсказки</h2>
              <ul className="tips-list">
                <li>Используйте <kbd>R</kbd> для быстрой генерации случайных вариантов</li>
                <li>Комбинируйте <strong>Octaves</strong> и <strong>Persistence</strong> для разных эффектов</li>
                <li>Для мрамора попробуйте Scale=4-8, Octaves=4-6</li>
                <li>Voronoi с высоким Scale создаёт мелкие ячейки</li>
                <li>Нажмите <kbd>S</kbd> для сохранения текстуры в PNG</li>
                <li>Все параметры можно менять в реальном времени через ползунки</li>
              </ul>
            </div>
          </section>
        )}

        {activeTab === 'build' && (
          <section className="section">
            <div className="card">
              <h2>📦 Зависимости</h2>
              <ul className="deps-list">
                <li><strong>C++17</strong> — GCC, Clang или MSVC</li>
                <li><strong>CMake</strong> 3.16+</li>
                <li><strong>SFML</strong> 2.5+ (graphics, window, system)</li>
              </ul>
            </div>

            <div className="card">
              <h2>🐧 Linux (Ubuntu/Debian)</h2>
              <pre className="code-block">
{`# Установка зависимостей
sudo apt update
sudo apt install build-essential cmake libsfml-dev

# Сборка
cd texture_generator
mkdir build && cd build
cmake ..
make -j$(nproc)

# Запуск
./TextureGenerator`}
              </pre>
            </div>

            <div className="card">
              <h2>🍎 macOS (Homebrew)</h2>
              <pre className="code-block">
{`# Установка зависимостей
brew install cmake sfml

# Сборка
cd texture_generator
mkdir build && cd build
cmake ..
make -j$(sysctl -n hw.ncpu)

# Запуск
./TextureGenerator`}
              </pre>
            </div>

            <div className="card">
              <h2>🪟 Windows (Visual Studio)</h2>
              <pre className="code-block">
{`# 1. Скачайте SFML с https://www.sfml-dev.org/download.php
#    Распакуйте в C:\\SFML

# 2. Сборка через CMake
cd texture_generator
mkdir build && cd build
cmake .. -DSFML_DIR="C:/SFML/lib/cmake/SFML"
cmake --build . --config Release

# 3. Скопируйте DLL из C:\\SFML\\bin в build\\Release
# 4. Запустите build\\Release\\TextureGenerator.exe`}
              </pre>
            </div>

            <div className="card">
              <h2>🪟 Windows (MSYS2/MinGW)</h2>
              <pre className="code-block">
{`# Установка
pacman -S mingw-w64-x86_64-cmake mingw-w64-x86_64-sfml \\
         mingw-w64-x86_64-gcc

# Сборка
cd texture_generator
mkdir build && cd build
cmake .. -G "MinGW Makefiles"
mingw32-make

# Запуск
./TextureGenerator.exe`}
              </pre>
            </div>
          </section>
        )}

        {activeTab === 'code' && (
          <section className="section">
            <div className="card">
              <h2>💻 Основной код</h2>
              <p className="code-desc">Ниже показаны ключевые фрагменты кода проекта. Полный код доступен в файлах проекта.</p>
            </div>

            <div className="card">
              <h3>📄 CMakeLists.txt</h3>
              <pre className="code-block">
{`cmake_minimum_required(VERSION 3.16)
project(TextureGenerator VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(SFML 2.5 COMPONENTS graphics window system REQUIRED)

add_executable(TextureGenerator
    src/main.cpp
    src/TextureGenerator.cpp
    src/PerlinNoise.cpp
    src/UI.cpp
)

target_link_libraries(TextureGenerator 
    sfml-graphics sfml-window sfml-system)`}
              </pre>
            </div>

            <div className="card">
              <h3>📄 PerlinNoise.h — Интерфейс шума</h3>
              <pre className="code-block">
{`class PerlinNoise {
public:
    PerlinNoise(unsigned int seed = 0);
    
    // Шум в точке (x, y) → [0, 1]
    double noise(double x, double y) const;
    
    // Октавный шум (fBm)
    double octavedNoise(double x, double y, 
                        int octaves = 6, 
                        double persistence = 0.5) const;
    
    void setSeed(unsigned int seed);

private:
    std::vector<int> p; // Таблица перестановок
    
    void initialize(unsigned int seed);
    double fade(double t) const;
    double lerp(double t, double a, double b) const;
    double grad(int hash, double x, double y) const;
};`}
              </pre>
            </div>

            <div className="card">
              <h3>📄 TextureGenerator — Генерация мрамора</h3>
              <pre className="code-block">
{`sf::Image TextureGenerator::generateMarble(const TextureParams& params) {
    sf::Image image;
    image.create(params.width, params.height);
    
    for (int y = 0; y < params.height; y++) {
        for (int x = 0; x < params.width; x++) {
            double nx = (double)x / params.width * params.scale;
            double ny = (double)y / params.height * params.scale;
            
            // Шум для создания прожилок
            double turb = perlin.octavedNoise(nx, ny, 
                params.octaves, params.persistence);
            
            // Синусоида + шум = мраморный паттерн
            double marble = sin(nx * 4.0 + turb * 10.0);
            double value = (marble + 1.0) / 2.0;
            
            image.setPixel(x, y, 
                valueToColor(value, params.color1, params.color2));
        }
    }
    return image;
}`}
              </pre>
            </div>

            <div className="card">
              <h3>📄 main.cpp — Игровой цикл</h3>
              <pre className="code-block">
{`while (window.isOpen()) {
    sf::Event event;
    while (window.pollEvent(event)) {
        if (event.type == sf::Event::Closed)
            window.close();
        
        ui.handleEvent(event);
        
        // Обработка клавиш...
        if (event.type == sf::Event::KeyPressed) {
            switch (event.key.code) {
                case sf::Keyboard::S:
                    TextureGenerator::saveToFile(
                        currentImage, "texture.png");
                    break;
                case sf::Keyboard::R:
                    params.seed = rand() % 1000;
                    needsRegeneration = true;
                    break;
                // ...
            }
        }
    }
    
    // Генерация при изменении параметров
    if (needsRegeneration) {
        currentImage = generator.generate(currentType, params);
        displayTexture.loadFromImage(currentImage);
        needsRegeneration = false;
    }
    
    // Отрисовка
    window.clear(sf::Color(15, 15, 25));
    window.draw(displaySprite);
    window.draw(panel);
    ui.draw();
    window.display();
}`}
              </pre>
            </div>
          </section>
        )}
      </main>

      {/* Footer */}
      <footer className="footer">
        <p>Texture Generator — C++ / SFML | Процедурная генерация текстур в реальном времени</p>
      </footer>
    </div>
  )
}

export default App

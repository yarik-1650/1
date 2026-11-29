cmake_minimum_required(VERSION 3.16)
project(TextureGenerator VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Поиск SFML
find_package(SFML 2.5 COMPONENTS graphics window system REQUIRED)

# Исполняемый файл
add_executable(TextureGenerator
    src/main.cpp
    src/TextureGenerator.cpp
    src/PerlinNoise.cpp
    src/UI.cpp
)

# Линковка SFML
target_link_libraries(TextureGenerator sfml-graphics sfml-window sfml-system)

# Копирование ресурсов (если есть)
# file(COPY ${CMAKE_SOURCE_DIR}/resources DESTINATION ${CMAKE_BINARY_DIR})

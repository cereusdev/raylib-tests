# Raylib - Aplicación Base de Juego

Una aplicación base completa para desarrollar juegos con la librería Raylib. Este proyecto incluye una estructura básica con game loop, manejo de estados, sistema de partículas, y controles de jugador.

## Características

- Sistema de estados del juego (Logo, Título, Gameplay, Final)
- Jugador controlable con teclas WASD o flechas
- Sistema de partículas interactivo
- Generación de partículas con clicks del mouse
- Sistema de puntuación
- FPS counter
- Grid visual en el fondo
- Colisiones con bordes de pantalla

## Requisitos

- Raylib 5.0 o superior
- CMake 3.11+ (para compilación con CMake)
- GCC o Clang (para compilación con Makefile)

### Instalar Raylib

#### Linux (Ubuntu/Debian)
```bash
sudo apt update
sudo apt install libasound2-dev mesa-common-dev libx11-dev libxrandr-dev libxi-dev xorg-dev libgl1-mesa-dev libglu1-mesa-dev
git clone https://github.com/raysan5/raylib.git
cd raylib/src
make PLATFORM=PLATFORM_DESKTOP
sudo make install
```

#### macOS
```bash
brew install raylib
```

#### Windows
Descarga los binarios desde [raylib releases](https://github.com/raysan5/raylib/releases) o compila desde el código fuente.

## Compilación

### Opción 1: Usando CMake (Recomendado)

```bash
# Crear directorio de build
mkdir build
cd build

# Configurar y compilar
cmake ..
cmake --build .

# Ejecutar
./raylib_game
```

### Opción 2: Usando Makefile

```bash
# Compilar
make

# Ejecutar
make run

# Limpiar
make clean
```

## Estructura del Proyecto

```
raylib-tests/
├── src/
│   └── main.c          # Código fuente principal
├── include/            # Archivos de cabecera (headers)
├── assets/             # Recursos del juego
│   ├── textures/       # Texturas e imágenes
│   └── sounds/         # Sonidos y música
├── CMakeLists.txt      # Configuración de CMake
├── Makefile            # Makefile alternativo
└── README.md           # Este archivo
```

## Controles

- **WASD** o **Flechas**: Mover el jugador
- **Click Izquierdo**: Generar partículas en la posición del mouse
- **ESC**: Salir del juego (desde el gameplay)
- **ENTER**: Iniciar juego / Reiniciar

## Cómo Expandir el Juego

### Añadir Nuevos Estados
Modifica el enum `GameScreen` en `src/main.c` y añade casos en los switch de `UpdateGame()` y `DrawGame()`.

### Añadir Texturas
1. Coloca tus imágenes en `assets/textures/`
2. Carga la textura en `InitGame()`:
```c
Texture2D texture = LoadTexture("assets/textures/miimagen.png");
```
3. Descarga en `UnloadGame()`:
```c
UnloadTexture(texture);
```

### Añadir Sonidos
1. Coloca tus archivos de audio en `assets/sounds/`
2. Inicializa el sistema de audio en `main()`:
```c
InitAudioDevice();
```
3. Carga el sonido en `InitGame()`:
```c
Sound sound = LoadSound("assets/sounds/misonido.wav");
```
4. Reproduce cuando sea necesario:
```c
PlaySound(sound);
```

### Añadir Nuevas Entidades
Crea estructuras similares a `Player` y `Particle`, y añade funciones de actualización y dibujado correspondientes.

## Recursos Útiles

- [Raylib Official Website](https://www.raylib.com/)
- [Raylib Examples](https://www.raylib.com/examples.html)
- [Raylib Cheatsheet](https://www.raylib.com/cheatsheet/cheatsheet.html)
- [Raylib Discord](https://discord.gg/raylib)

## Licencia

Este proyecto es un template base y puede ser usado libremente para cualquier propósito.

## Autor

Creado con Raylib - Una simple y fácil de usar librería para disfrutar de la programación de videojuegos.

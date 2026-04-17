# Angry Birds - OpenGL/GLUT Physics Game

A classic Angry Birds clone built from scratch using C++ and OpenGL/GLUT. This project avoids modern engine abstractions to demonstrate fundamental computer graphics algorithms and physics simulations.

## 🚀 Features
- **Custom Graphics**: Uses manual implementations of Bresenham's Line and Circle drawing algorithms.
- **Physics Engine**: Realistic gravity, collision detection, and structural destruction.
- **Dynamic Levels**: Two unique levels with infinite looping progression.
- **Particle System**: Explosion effects when targets are hit.
- **Cross-Platform**: Compiles on Windows, macOS, and Linux.

## 🛠️ Installation & Setup

### Prerequisites
- C++ Compiler (GCC/Clang)
- OpenGL & GLUT Libraries

### Windows (MinGW)
```bash
g++ angry_birds_glut.cpp -o angry_birds.exe -lfreeglut -lopengl32 -lglu32
./angry_birds.exe
```

### macOS
```bash
g++ -std=c++17 angry_birds_glut.cpp -o angry_birds -framework OpenGL -framework GLUT
./angry_birds
```

### Linux
```bash
g++ angry_birds_glut.cpp -o angry_birds -lGL -lGLU -lglut -lm
./angry_birds
```

## 🎮 Controls
- **Mouse Drag**: Pull back the bird on the slingshot to aim.
- **Mouse Release**: Launch the bird!
- **R Key**: Restart current level.
- **Q / ESC**: Quit game.

## 📚 Technical Implementation
This project was developed for a Graphics Laboratory course. It features:
- **Collision Math**: Circle-Circle, Circle-AABB, and AABB-AABB detection.
- **State Management**: Handling level transitions and win/loss conditions.
- **Mathematical Rendering**: Pixel-perfect shapes without using texture maps.

## 📝 License
This project is for educational purposes. Feel free to use and modify for your own learning!

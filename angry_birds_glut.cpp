/*
 * ============================================================
 *  ANGRY BIRDS - Computer Graphics Project
 *  Using OpenGL / GLUT with:
 *    - Bresenham's Line Drawing Algorithm
 *    - Bresenham's Circle Drawing Algorithm
 * ============================================================
 *  Compile (Linux):
 *    g++ angry_birds_glut.cpp -o angry_birds -lGL -lGLU -lglut -lm
 *
 *  Compile (macOS):
 *    g++ -std=c++17 angry_birds_glut.cpp -o angry_birds -framework OpenGL -framework GLUT
 *
 *  Compile (Windows with MinGW):
 *    g++ angry_birds_glut.cpp -o angry_birds.exe -lfreeglut -lopengl32 -lglu32
 *
 *  Controls:
 *    Mouse Drag  - Aim the slingshot (pull back the bird)
 *    Mouse Release - Launch the bird
 *    R           - Reset / Restart the game
 *    Q / ESC     - Quit
 * ============================================================
 */

#if defined(__APPLE__)
#define GL_SILENCE_DEPRECATION
#include <GLUT/glut.h>
#else
#if __has_include(<GL/freeglut.h>)
#include <GL/freeglut.h>
#else
#include <GL/glut.h>
#endif
#endif
#include <cmath>
#include <cstdlib>
#include <cstdio>
#include <cstring>

// ============================================================
//  WINDOW SETTINGS
// ============================================================
const int WINDOW_WIDTH  = 1200;
const int WINDOW_HEIGHT = 700;

// ============================================================
//  COLOR HELPER
// ============================================================
struct Color {
    float r, g, b;
};

const Color COLOR_RED        = {0.9f, 0.15f, 0.1f};
const Color COLOR_DARK_RED   = {0.6f, 0.1f, 0.05f};
const Color COLOR_YELLOW     = {1.0f, 0.85f, 0.0f};
const Color COLOR_ORANGE     = {1.0f, 0.55f, 0.0f};
const Color COLOR_WHITE      = {1.0f, 1.0f, 1.0f};
const Color COLOR_BLACK      = {0.0f, 0.0f, 0.0f};
const Color COLOR_GREEN      = {0.2f, 0.7f, 0.1f};
const Color COLOR_DARK_GREEN = {0.1f, 0.5f, 0.05f};
const Color COLOR_BROWN      = {0.55f, 0.35f, 0.15f};
const Color COLOR_DARK_BROWN = {0.4f, 0.25f, 0.1f};
const Color COLOR_SKY_TOP    = {0.3f, 0.6f, 1.0f};
const Color COLOR_SKY_BOT    = {0.7f, 0.88f, 1.0f};
const Color COLOR_PIG_GREEN  = {0.35f, 0.75f, 0.2f};
const Color COLOR_PIG_DGREEN = {0.25f, 0.55f, 0.12f};
const Color COLOR_WOOD       = {0.72f, 0.53f, 0.25f};
const Color COLOR_WOOD_DARK  = {0.55f, 0.38f, 0.15f};
const Color COLOR_GRAY       = {0.5f, 0.5f, 0.5f};
const Color COLOR_LIGHT_GRAY = {0.75f, 0.75f, 0.75f};

// ============================================================
//  BRESENHAM'S LINE DRAWING ALGORITHM
// ============================================================
inline void drawPixel(int x, int y) {
    glVertex2i(x, y);
}

void bresenhamLine(int x1, int y1, int x2, int y2) {
    int dx = abs(x2 - x1);
    int dy = abs(y2 - y1);
    int sx = (x1 < x2) ? 1 : -1;
    int sy = (y1 < y2) ? 1 : -1;

    glBegin(GL_POINTS);

    if (dx == 0 && dy == 0) {
        drawPixel(x1, y1);
        glEnd();
        return;
    }

    if (dx >= dy) {
        int p = 2 * dy - dx;
        int x = x1, y = y1;
        for (int i = 0; i <= dx; i++) {
            drawPixel(x, y);
            if (p >= 0) {
                y += sy;
                p -= 2 * dx;
            }
            x += sx;
            p += 2 * dy;
        }
    } else {
        int p = 2 * dx - dy;
        int x = x1, y = y1;
        for (int i = 0; i <= dy; i++) {
            drawPixel(x, y);
            if (p >= 0) {
                x += sx;
                p -= 2 * dy;
            }
            y += sy;
            p += 2 * dx;
        }
    }

    glEnd();
}

// Thick line using Bresenham (draws multiple parallel lines)
void bresenhamThickLine(int x1, int y1, int x2, int y2, int thickness) {
    int half = thickness / 2;
    int dx = abs(x2 - x1);
    int dy = abs(y2 - y1);

    if (dx >= dy) {
        for (int offset = -half; offset <= half; offset++) {
            bresenhamLine(x1, y1 + offset, x2, y2 + offset);
        }
    } else {
        for (int offset = -half; offset <= half; offset++) {
            bresenhamLine(x1 + offset, y1, x2 + offset, y2);
        }
    }
}

// ============================================================
//  BRESENHAM'S CIRCLE DRAWING ALGORITHM
// ============================================================
inline void plotCirclePoints(int cx, int cy, int x, int y) {
    drawPixel(cx + x, cy + y);
    drawPixel(cx - x, cy + y);
    drawPixel(cx + x, cy - y);
    drawPixel(cx - x, cy - y);
    drawPixel(cx + y, cy + x);
    drawPixel(cx - y, cy + x);
    drawPixel(cx + y, cy - x);
    drawPixel(cx - y, cy - x);
}

void bresenhamCircle(int cx, int cy, int radius) {
    int x = 0;
    int y = radius;
    int d = 3 - 2 * radius;

    glBegin(GL_POINTS);
    while (x <= y) {
        plotCirclePoints(cx, cy, x, y);
        if (d < 0) {
            d = d + 4 * x + 6;
        } else {
            d = d + 4 * (x - y) + 10;
            y--;
        }
        x++;
    }
    glEnd();
}

// Filled circle using Bresenham (draws horizontal lines for fill)
inline void drawHorizontalSpan(int xLeft, int xRight, int y) {
    for (int x = xLeft; x <= xRight; x++) {
        drawPixel(x, y);
    }
}

inline void filledCirclePoints(int cx, int cy, int x, int y) {
    drawHorizontalSpan(cx - x, cx + x, cy + y);
    drawHorizontalSpan(cx - x, cx + x, cy - y);
    drawHorizontalSpan(cx - y, cx + y, cy + x);
    drawHorizontalSpan(cx - y, cx + y, cy - x);
}

void bresenhamFilledCircle(int cx, int cy, int radius) {
    int x = 0;
    int y = radius;
    int d = 3 - 2 * radius;

    glBegin(GL_POINTS);
    while (x <= y) {
        filledCirclePoints(cx, cy, x, y);
        if (d < 0) {
            d = d + 4 * x + 6;
        } else {
            d = d + 4 * (x - y) + 10;
            y--;
        }
        x++;
    }
    glEnd();
}

// Thick circle outline using Bresenham
void bresenhamThickCircle(int cx, int cy, int radius, int thickness) {
    for (int r = radius - thickness / 2; r <= radius + thickness / 2; r++) {
        if (r > 0) bresenhamCircle(cx, cy, r);
    }
}

// ============================================================
//  HELPER: Draw filled rectangle using Bresenham lines
// ============================================================
void bresenhamFilledRect(int x1, int y1, int x2, int y2) {
    int startY = (y1 < y2) ? y1 : y2;
    int endY   = (y1 < y2) ? y2 : y1;
    for (int y = startY; y <= endY; y++) {
        bresenhamLine(x1, y, x2, y);
    }
}

// ============================================================
//  HELPER: Draw filled triangle using Bresenham lines
// ============================================================
void bresenhamFilledTriangle(int x1, int y1, int x2, int y2, int x3, int y3) {
    // Simple scanline fill
    int minY = y1, maxY = y1;
    if (y2 < minY) minY = y2; if (y2 > maxY) maxY = y2;
    if (y3 < minY) minY = y3; if (y3 > maxY) maxY = y3;

    for (int y = minY; y <= maxY; y++) {
        float xIntersections[6];
        int count = 0;

        // Edge 1-2
        int eMinY = (y1 < y2) ? y1 : y2;
        int eMaxY = (y1 > y2) ? y1 : y2;
        if (y >= eMinY && y <= eMaxY && y1 != y2) {
            xIntersections[count++] = x1 + (float)(y - y1) * (x2 - x1) / (y2 - y1);
        }
        // Edge 2-3
        eMinY = (y2 < y3) ? y2 : y3;
        eMaxY = (y2 > y3) ? y2 : y3;
        if (y >= eMinY && y <= eMaxY && y2 != y3) {
            xIntersections[count++] = x2 + (float)(y - y2) * (x3 - x2) / (y3 - y2);
        }
        // Edge 3-1
        eMinY = (y3 < y1) ? y3 : y1;
        eMaxY = (y3 > y1) ? y3 : y1;
        if (y >= eMinY && y <= eMaxY && y3 != y1) {
            xIntersections[count++] = x3 + (float)(y - y3) * (x1 - x3) / (y1 - y3);
        }

        if (count >= 2) {
            float minX = xIntersections[0], maxX = xIntersections[0];
            for (int i = 1; i < count; i++) {
                if (xIntersections[i] < minX) minX = xIntersections[i];
                if (xIntersections[i] > maxX) maxX = xIntersections[i];
            }
            bresenhamLine((int)minX, y, (int)maxX, y);
        }
    }
}

// ============================================================
//  GAME STRUCTURES
// ============================================================
struct Vec2 {
    float x, y;
};

// --- Bird ---
struct Bird {
    float x, y;
    float vx, vy;
    float radius;
    bool launched;
    bool active;
    bool stopped;
    int trail_count;
    float trailX[200];
    float trailY[200];
    int trailTimer;
    int hitCooldown;
    int stillFrames;
    float lastX, lastY;
    float flightTime;
};

// --- Pig ---
struct Pig {
    float x, y;
    float radius;
    bool alive;
    float vy;
    bool falling;
};

// --- Block ---
struct Block {
    float x, y;
    float width, height;
    bool alive;
    int type; // 0 = wood, 1 = stone
    float health;
    float vy;
    bool falling;
};

// --- Particle ---
struct Particle {
    float x, y;
    float vx, vy;
    float life;
    Color color;
    bool active;
};

// ============================================================
//  GAME STATE
// ============================================================
const float GRAVITY       = -265.0f;
const float GROUND_Y      = 80.0f;
const float SLING_X       = 180.0f;
const float SLING_Y       = GROUND_Y + 120.0f;
const float LAUNCH_POWER  = 6.4f;
const float AIR_DRAG      = 0.12f;
const float BOUNCE_RESTITUTION = 0.45f;
const float GROUND_FRICTION    = 0.92f;
const float MIN_BLOCK_DAMAGE_SPEED = 35.0f;
const float WOOD_DAMAGE_FACTOR = 0.28f;
const float STONE_DAMAGE_FACTOR = 0.14f;
const int   MAX_BIRDS     = 5;
const int   MAX_PIGS      = 4;
const int   MAX_BLOCKS    = 15;
const int   MAX_PARTICLES = 200;

Bird      birds[MAX_BIRDS];
Pig       pigs[MAX_PIGS];
Block     blocks[MAX_BLOCKS];
Particle  particles[MAX_PARTICLES];
float     blockDriftX[MAX_BLOCKS];
bool      blockStable[MAX_BLOCKS];

int   currentBird   = 0;
int   totalBirds    = 3;
int   totalPigs     = 0;
int   pigsAlive     = 0;
int   score         = 0;
bool  isDragging    = false;
float dragX, dragY;
bool  gameOver      = false;
bool  gameWon       = false;
int   lastTime      = 0;

int   numBlocks     = 0;
int   numPigs       = 0;
int   currentLevel  = 1;
const int TOTAL_LEVELS = 2;
int   levelTransitionFrames = 0;
int   birdStopTimer = 0;

// Stars
struct Star { float x, y; float twinkle; float speed; };
Star stars[30];

// Cloud
struct Cloud { float x, y; float size; float speed; };
Cloud clouds[5];

// ============================================================
//  INITIALIZATION
// ============================================================
void initParticles() {
    for (int i = 0; i < MAX_PARTICLES; i++) {
        particles[i].active = false;
    }
}

void spawnParticle(float x, float y, float vx, float vy, Color c) {
    for (int i = 0; i < MAX_PARTICLES; i++) {
        if (!particles[i].active) {
            particles[i].x = x;
            particles[i].y = y;
            particles[i].vx = vx;
            particles[i].vy = vy;
            particles[i].life = 1.0f;
            particles[i].color = c;
            particles[i].active = true;
            return;
        }
    }
}

void spawnExplosion(float x, float y, Color c, int count) {
    for (int i = 0; i < count; i++) {
        float angle = (float)(rand() % 360) * 3.14159f / 180.0f;
        float speed = 40.0f + (float)(rand() % 120);
        float vx = cos(angle) * speed;
        float vy = sin(angle) * speed;
        spawnParticle(x, y, vx, vy, c);
    }
}

void initBirds() {
    for (int i = 0; i < MAX_BIRDS; i++) {
        birds[i].x = SLING_X - 30 * i;
        birds[i].y = GROUND_Y + 15;
        birds[i].vx = 0; birds[i].vy = 0;
        birds[i].radius = 15;
        birds[i].launched = false;
        birds[i].active = (i < totalBirds);
        birds[i].stopped = false;
        birds[i].trail_count = 0;
        birds[i].trailTimer = 0;
        birds[i].hitCooldown = 0;
        birds[i].stillFrames = 0;
        birds[i].lastX = birds[i].x;
        birds[i].lastY = birds[i].y;
        birds[i].flightTime = 0.0f;
    }
    // Place current bird on slingshot
    birds[0].x = SLING_X;
    birds[0].y = SLING_Y;
}

void initLevel(int level) {
    numPigs = 0;
    numBlocks = 0;
    for (int i = 0; i < MAX_BLOCKS; i++) {
        blockDriftX[i] = 0.0f;
        blockStable[i] = false;
    }
    if (level == 1) {
        // Level 1: Tiered Pillars (Inspired by 3rd Image)
        // Pillar 1: tall stone
        float x1 = 700.0f;
        blocks[numBlocks++] = {x1, GROUND_Y, 20, 140, true, 1, 35, 0, false}; 
        blocks[numBlocks++] = {x1, GROUND_Y + 140, 40, 10, true, 0, 25, 0, false}; 
        pigs[numPigs++] = {x1, GROUND_Y + 140 + 17, 17, true, 0, false};

        // Pillar 2: medium wood
        float x2 = 850.0f;
        blocks[numBlocks++] = {x2, GROUND_Y, 20, 80, true, 0, 28, 0, false}; 
        blocks[numBlocks++] = {x2, GROUND_Y + 80, 40, 10, true, 0, 25, 0, false}; 
        pigs[numPigs++] = {x2, GROUND_Y + 80 + 17, 17, true, 0, false};

        // Pillar 3: very tall stone
        float x3 = 1000.0f;
        blocks[numBlocks++] = {x3, GROUND_Y, 20, 200, true, 1, 35, 0, false}; 
        blocks[numBlocks++] = {x3, GROUND_Y + 200, 40, 10, true, 0, 25, 0, false}; 
        pigs[numPigs++] = {x3, GROUND_Y + 200 + 17, 17, true, 0, false};

        // Pillar 4: short stone
        float x4 = 1130.0f;
        blocks[numBlocks++] = {x4, GROUND_Y, 20, 110, true, 1, 32, 0, false}; 
        blocks[numBlocks++] = {x4, GROUND_Y + 110, 40, 10, true, 0, 25, 0, false}; 
        pigs[numPigs++] = {x4, GROUND_Y + 110 + 17, 17, true, 0, false};
    } else {
        // Level 2: Interactive Stacked Structure (Inspired by 4th Image style)
        float x1 = 750.0f, x2 = 950.0f, x3 = 1150.0f;
        
        // Base Pillars (Stone)
        blocks[numBlocks++] = {x1, GROUND_Y, 20, 90, true, 1, 35, 0, false};
        blocks[numBlocks++] = {x2, GROUND_Y, 20, 90, true, 1, 35, 0, false};
        blocks[numBlocks++] = {x3, GROUND_Y, 20, 90, true, 1, 35, 0, false};

        // First Floor Planks (Stone for maximum stability)
        blocks[numBlocks++] = {850, GROUND_Y + 90, 220, 12, true, 1, 40, 0, false};
        blocks[numBlocks++] = {1050, GROUND_Y + 90, 220, 12, true, 1, 40, 0, false};

        // First Floor Support Walls (Wider Stone pillars)
        blocks[numBlocks++] = {780, GROUND_Y + 102, 20, 60, true, 1, 45, 0, false};
        blocks[numBlocks++] = {900, GROUND_Y + 102, 20, 60, true, 1, 45, 0, false};
        blocks[numBlocks++] = {1000, GROUND_Y + 102, 20, 60, true, 1, 45, 0, false};
        blocks[numBlocks++] = {1120, GROUND_Y + 102, 20, 60, true, 1, 45, 0, false};

        // Second Floor Plank (Reinforced wood)
        blocks[numBlocks++] = {950, GROUND_Y + 162, 380, 15, true, 0, 35, 0, false};

        // Pigs
        pigs[numPigs++] = {850, GROUND_Y + 102 + 17, 17, true, 0, false}; // Room 1
        pigs[numPigs++] = {1050, GROUND_Y + 102 + 17, 17, true, 0, false}; // Room 2
        pigs[numPigs++] = {950, GROUND_Y + 162 + 18, 18, true, 0, false}; // Rooftop Boss
        pigs[numPigs++] = {950, GROUND_Y + 18, 17, true, 0, false};       // Basement Pig
    }

    totalPigs = numPigs;
    pigsAlive = numPigs;
    for (int i = 0; i < numBlocks; i++) {
        blockStable[i] = (blocks[i].y <= GROUND_Y + 1.0f);
    }
}

void initClouds() {
    for (int i = 0; i < 5; i++) {
        clouds[i].x = (float)(rand() % WINDOW_WIDTH);
        clouds[i].y = 450.0f + (float)(rand() % 200);
        clouds[i].size = 30.0f + (float)(rand() % 30);
        clouds[i].speed = 5.0f + (float)(rand() % 15);
    }
}

void initGame() {
    score = 0;
    currentLevel = 1;
    currentBird = 0;
    totalBirds = 4;
    gameOver = false;
    gameWon = false;
    levelTransitionFrames = 0;
    birdStopTimer = 0;
    isDragging = false;
    initParticles();
    initBirds();
    initLevel(currentLevel);
    initClouds();
    lastTime = glutGet(GLUT_ELAPSED_TIME);
}

// ============================================================
//  DRAWING FUNCTIONS (Using Bresenham Algorithms)
// ============================================================

// --- Draw Sky Gradient (using Bresenham lines) ---
void drawSky() {
    for (int y = 0; y < WINDOW_HEIGHT; y++) {
        float t = (float)y / WINDOW_HEIGHT;
        float r = COLOR_SKY_BOT.r + t * (COLOR_SKY_TOP.r - COLOR_SKY_BOT.r);
        float g = COLOR_SKY_BOT.g + t * (COLOR_SKY_TOP.g - COLOR_SKY_BOT.g);
        float b = COLOR_SKY_BOT.b + t * (COLOR_SKY_TOP.b - COLOR_SKY_BOT.b);
        glColor3f(r, g, b);
        bresenhamLine(0, y, WINDOW_WIDTH, y);
    }
}

// --- Draw Ground ---
void drawGround() {
    // Main ground
    glColor3f(COLOR_GREEN.r, COLOR_GREEN.g, COLOR_GREEN.b);
    bresenhamFilledRect(0, 0, WINDOW_WIDTH, (int)GROUND_Y);

    // Grass line on top
    glColor3f(COLOR_DARK_GREEN.r, COLOR_DARK_GREEN.g, COLOR_DARK_GREEN.b);
    bresenhamThickLine(0, (int)GROUND_Y, WINDOW_WIDTH, (int)GROUND_Y, 4);

    // Grass tufts
    glColor3f(0.15f, 0.55f, 0.05f);
    for (int i = 0; i < WINDOW_WIDTH; i += 25) {
        int h = 5 + rand() % 8;
        bresenhamLine(i, (int)GROUND_Y, i - 3, (int)GROUND_Y + h);
        bresenhamLine(i, (int)GROUND_Y, i + 3, (int)GROUND_Y + h);
        bresenhamLine(i, (int)GROUND_Y, i, (int)GROUND_Y + h + 2);
    }

    // Dirt layer
    glColor3f(0.45f, 0.3f, 0.12f);
    bresenhamFilledRect(0, 0, WINDOW_WIDTH, (int)GROUND_Y - 15);
    glColor3f(0.35f, 0.22f, 0.08f);
    bresenhamFilledRect(0, 0, WINDOW_WIDTH, (int)GROUND_Y - 35);
}

// --- Draw Clouds ---
void drawClouds() {
    for (int i = 0; i < 5; i++) {
        int cx = (int)clouds[i].x;
        int cy = (int)clouds[i].y;
        int s  = (int)clouds[i].size;

        glColor3f(1.0f, 1.0f, 1.0f);
        bresenhamFilledCircle(cx, cy, s);
        bresenhamFilledCircle(cx - s, cy - 5, (int)(s * 0.7));
        bresenhamFilledCircle(cx + s, cy - 3, (int)(s * 0.75));
        bresenhamFilledCircle(cx - s/2, cy + 5, (int)(s * 0.6));
        bresenhamFilledCircle(cx + s/2, cy + 3, (int)(s * 0.65));
    }
}

// --- Draw Hills (background) ---
void drawHills() {
    // Far hills
    glColor3f(0.3f, 0.6f, 0.2f);
    for (int x = 0; x < WINDOW_WIDTH; x++) {
        float h = GROUND_Y + 60 + 40 * sin(x * 0.005) + 25 * sin(x * 0.012 + 2);
        bresenhamLine(x, (int)GROUND_Y, x, (int)h);
    }
    // Near hills
    glColor3f(0.25f, 0.55f, 0.15f);
    for (int x = 0; x < WINDOW_WIDTH; x++) {
        float h = GROUND_Y + 30 + 30 * sin(x * 0.008 + 1) + 15 * sin(x * 0.02 + 3);
        bresenhamLine(x, (int)GROUND_Y, x, (int)h);
    }
}

// --- Draw Slingshot ---
void drawSlingshot() {
    int sx = (int)SLING_X;
    int sy = (int)GROUND_Y;

    // Left fork
    glColor3f(COLOR_DARK_BROWN.r, COLOR_DARK_BROWN.g, COLOR_DARK_BROWN.b);
    bresenhamThickLine(sx - 5, sy, sx - 15, sy + 130, 8);
    // Right fork
    bresenhamThickLine(sx + 5, sy, sx + 15, sy + 130, 8);
    // Main trunk
    glColor3f(COLOR_BROWN.r, COLOR_BROWN.g, COLOR_BROWN.b);
    bresenhamThickLine(sx, sy, sx, sy + 100, 12);

    // Fork tips (circles)
    glColor3f(COLOR_DARK_BROWN.r, COLOR_DARK_BROWN.g, COLOR_DARK_BROWN.b);
    bresenhamFilledCircle(sx - 15, sy + 130, 6);
    bresenhamFilledCircle(sx + 15, sy + 130, 6);

    // Base
    glColor3f(COLOR_BROWN.r, COLOR_BROWN.g, COLOR_BROWN.b);
    bresenhamFilledCircle(sx, sy + 5, 10);
}

// --- Draw Slingshot Band ---
void drawSlingshotBand(float birdX, float birdY) {
    int sx = (int)SLING_X;
    int sy = (int)GROUND_Y;

    // Back band (behind bird) - from left fork
    glColor3f(0.3f, 0.15f, 0.05f);
    bresenhamThickLine(sx - 15, sy + 130, (int)birdX, (int)birdY, 3);

    // Front band - from right fork (drawn after bird)
    // We'll draw this in the bird function
}

void drawSlingshotFrontBand(float birdX, float birdY) {
    int sx = (int)SLING_X;
    int sy = (int)GROUND_Y;
    glColor3f(0.3f, 0.15f, 0.05f);
    bresenhamThickLine(sx + 15, sy + 130, (int)birdX, (int)birdY, 3);
}

// --- Draw Angry Bird ---
void drawBird(Bird &b) {
    if (!b.active) return;

    int bx = (int)b.x;
    int by = (int)b.y;
    int r  = (int)b.radius;

    // Body (red filled circle)
    glColor3f(COLOR_RED.r, COLOR_RED.g, COLOR_RED.b);
    bresenhamFilledCircle(bx, by, r);

    // Body outline
    glColor3f(COLOR_DARK_RED.r, COLOR_DARK_RED.g, COLOR_DARK_RED.b);
    bresenhamThickCircle(bx, by, r, 2);

    // Belly (lighter red)
    glColor3f(0.95f, 0.8f, 0.7f);
    bresenhamFilledCircle(bx, by - 4, (int)(r * 0.55));

    // Eyes (white circles)
    glColor3f(1.0f, 1.0f, 1.0f);
    bresenhamFilledCircle(bx - 4, by + 5, 5);
    bresenhamFilledCircle(bx + 4, by + 5, 5);

    // Pupils (black)
    glColor3f(0.0f, 0.0f, 0.0f);
    bresenhamFilledCircle(bx - 2, by + 5, 2);
    bresenhamFilledCircle(bx + 6, by + 5, 2);

    // Angry eyebrows (using Bresenham lines!)
    glColor3f(0.0f, 0.0f, 0.0f);
    bresenhamThickLine(bx - 9, by + 10, bx - 1, by + 13, 2);
    bresenhamThickLine(bx + 1, by + 13, bx + 9, by + 10, 2);

    // Beak (orange triangle)
    glColor3f(COLOR_ORANGE.r, COLOR_ORANGE.g, COLOR_ORANGE.b);
    bresenhamFilledTriangle(bx - 3, by + 2, bx + 3, by + 2, bx, by - 5);
    // Lower beak
    glColor3f(0.9f, 0.4f, 0.0f);
    bresenhamFilledTriangle(bx - 2, by + 1, bx + 2, by + 1, bx, by - 2);

    // Tail feathers
    glColor3f(0.0f, 0.0f, 0.0f);
    bresenhamThickLine(bx - r + 2, by + 3, bx - r - 8, by + 12, 2);
    bresenhamThickLine(bx - r + 2, by, bx - r - 10, by + 5, 2);
    bresenhamThickLine(bx - r + 2, by - 3, bx - r - 8, by - 2, 2);

    // Hair/crest on top
    glColor3f(COLOR_RED.r, COLOR_RED.g, COLOR_RED.b);
    bresenhamThickLine(bx - 2, by + r, bx - 5, by + r + 10, 3);
    bresenhamThickLine(bx + 2, by + r, bx + 3, by + r + 9, 3);
}

// --- Draw Trajectory Trail ---
void drawTrail(Bird &b) {
    if (b.trail_count < 2) return;
    for (int i = 0; i < b.trail_count; i++) {
        float alpha = (float)i / b.trail_count;
        int size = 1 + (int)(alpha * 3);
        glColor3f(1.0f, 1.0f * alpha, 0.0f);
        bresenhamFilledCircle((int)b.trailX[i], (int)b.trailY[i], size);
    }
}

// --- Draw Pig ---
void drawPig(Pig &p) {
    if (!p.alive) return;

    int px = (int)p.x;
    int py = (int)p.y;
    int r  = (int)p.radius;

    // Body (green filled circle)
    glColor3f(COLOR_PIG_GREEN.r, COLOR_PIG_GREEN.g, COLOR_PIG_GREEN.b);
    bresenhamFilledCircle(px, py, r);

    // Outline
    glColor3f(COLOR_PIG_DGREEN.r, COLOR_PIG_DGREEN.g, COLOR_PIG_DGREEN.b);
    bresenhamThickCircle(px, py, r, 2);

    // Snout (circle)
    glColor3f(0.4f, 0.8f, 0.3f);
    bresenhamFilledCircle(px, py - 2, (int)(r * 0.45));
    glColor3f(COLOR_PIG_DGREEN.r, COLOR_PIG_DGREEN.g, COLOR_PIG_DGREEN.b);
    bresenhamCircle(px, py - 2, (int)(r * 0.45));
    // Nostrils
    glColor3f(0.2f, 0.45f, 0.1f);
    bresenhamFilledCircle(px - 3, py - 2, 2);
    bresenhamFilledCircle(px + 3, py - 2, 2);

    // Eyes
    glColor3f(1.0f, 1.0f, 1.0f);
    bresenhamFilledCircle(px - 5, py + 6, 5);
    bresenhamFilledCircle(px + 5, py + 6, 5);
    // Pupils
    glColor3f(0.0f, 0.0f, 0.0f);
    bresenhamFilledCircle(px - 4, py + 6, 2);
    bresenhamFilledCircle(px + 4, py + 6, 2);

    // Ears (small circles on top)
    glColor3f(COLOR_PIG_GREEN.r, COLOR_PIG_GREEN.g, COLOR_PIG_GREEN.b);
    bresenhamFilledCircle(px - r + 4, py + r - 4, 5);
    bresenhamFilledCircle(px + r - 4, py + r - 4, 5);

    // Crown / king's spots (lighter)
    glColor3f(0.5f, 0.85f, 0.35f);
    bresenhamFilledCircle(px - 3, py + r - 5, 3);
    bresenhamFilledCircle(px + 4, py + r - 3, 2);
}

// --- Draw Block ---
void drawBlock(Block &bl) {
    if (!bl.alive) return;

    int x1 = (int)(bl.x - bl.width / 2);
    int y1 = (int)(bl.y);
    int x2 = (int)(bl.x + bl.width / 2);
    int y2 = (int)(bl.y + bl.height);

    if (bl.type == 0) {
        // Wood block
        glColor3f(COLOR_WOOD.r, COLOR_WOOD.g, COLOR_WOOD.b);
        bresenhamFilledRect(x1, y1, x2, y2);

        // Wood grain lines
        glColor3f(COLOR_WOOD_DARK.r, COLOR_WOOD_DARK.g, COLOR_WOOD_DARK.b);
        for (int i = y1 + 5; i < y2; i += 8) {
            bresenhamLine(x1 + 2, i, x2 - 2, i);
        }
        // Outline
        bresenhamLine(x1, y1, x2, y1);
        bresenhamLine(x1, y2, x2, y2);
        bresenhamLine(x1, y1, x1, y2);
        bresenhamLine(x2, y1, x2, y2);

        // Crack marks if damaged
        if (bl.health < 70) {
            glColor3f(0.3f, 0.2f, 0.1f);
            int mx = (x1 + x2) / 2;
            int my = (y1 + y2) / 2;
            bresenhamLine(mx, my, mx + 8, my + 6);
            bresenhamLine(mx, my, mx - 5, my - 8);
        }
    } else {
        // Stone block
        glColor3f(COLOR_GRAY.r, COLOR_GRAY.g, COLOR_GRAY.b);
        bresenhamFilledRect(x1, y1, x2, y2);

        // Stone texture
        glColor3f(COLOR_LIGHT_GRAY.r, COLOR_LIGHT_GRAY.g, COLOR_LIGHT_GRAY.b);
        for (int i = y1 + 3; i < y2 - 3; i += 12) {
            bresenhamLine(x1 + 2, i, x2 - 2, i);
        }
        // Outline
        glColor3f(0.35f, 0.35f, 0.35f);
        bresenhamLine(x1, y1, x2, y1);
        bresenhamLine(x1, y2, x2, y2);
        bresenhamLine(x1, y1, x1, y2);
        bresenhamLine(x2, y1, x2, y2);
    }
}

// --- Draw Particles ---
void drawParticles() {
    for (int i = 0; i < MAX_PARTICLES; i++) {
        if (!particles[i].active) continue;
        float a = particles[i].life;
        glColor3f(particles[i].color.r * a, particles[i].color.g * a, particles[i].color.b * a);
        int size = 1 + (int)(a * 3);
        bresenhamFilledCircle((int)particles[i].x, (int)particles[i].y, size);
    }
}

// --- Draw Aiming Dotted Line ---
void drawAimDots(float fromX, float fromY) {
    float dx = SLING_X - fromX;
    float dy = SLING_Y - fromY;
    float len = sqrt(dx * dx + dy * dy);
    if (len < 10) return;

    float dirX = dx / len * LAUNCH_POWER;
    float dirY = dy / len * LAUNCH_POWER;
    float vx = dirX * len;
    float vy = dirY * len;

    glColor3f(1.0f, 1.0f, 1.0f);
    for (int i = 0; i < 30; i++) {
        float t = i * 0.04f;
        float px = SLING_X + vx * t;
        float py = SLING_Y + vy * t + 0.5f * GRAVITY * t * t;
        if (py < GROUND_Y) break;
        if (i % 2 == 0)
            bresenhamFilledCircle((int)px, (int)py, 2);
    }
}

// --- Draw Score & UI ---
void drawText(float x, float y, const char* text, void* font = GLUT_BITMAP_HELVETICA_18) {
    glRasterPos2f(x, y);
    for (const char* c = text; *c != '\0'; c++) {
        glutBitmapCharacter(font, *c);
    }
}

void drawUI() {
    char buf[100];
    const float halfWindowWidth = WINDOW_WIDTH * 0.5f;
    const float halfWindowHeight = WINDOW_HEIGHT * 0.5f;

    // Simple labels
    std::snprintf(buf, sizeof(buf), "Score: %d", score);
    glColor3f(1.0f, 1.0f, 1.0f);
    drawText(20, WINDOW_HEIGHT - 35, buf, GLUT_BITMAP_HELVETICA_18);

    std::snprintf(buf, sizeof(buf), "Birds Left: %d", totalBirds - currentBird);
    glColor3f(1.0f, 0.9f, 0.0f);
    drawText(20, WINDOW_HEIGHT - 60, buf, GLUT_BITMAP_HELVETICA_18);

    std::snprintf(buf, sizeof(buf), "Pigs Left: %d", pigsAlive);
    glColor3f(0.3f, 0.9f, 0.2f);
    drawText(20, WINDOW_HEIGHT - 85, buf, GLUT_BITMAP_HELVETICA_18);
    std::snprintf(buf, sizeof(buf), "Level: %d", currentLevel);
    glColor3f(0.9f, 0.95f, 1.0f);
    drawText(20, WINDOW_HEIGHT - 110, buf, GLUT_BITMAP_HELVETICA_18);

    // Remaining bird icons
    for (int i = currentBird + 1; i < totalBirds; i++) {
        glColor3f(COLOR_RED.r, COLOR_RED.g, COLOR_RED.b);
        bresenhamFilledCircle(170 + (i - currentBird - 1) * 25, WINDOW_HEIGHT - 53, 8);
        glColor3f(COLOR_DARK_RED.r, COLOR_DARK_RED.g, COLOR_DARK_RED.b);
        bresenhamCircle(170 + (i - currentBird - 1) * 25, WINDOW_HEIGHT - 53, 8);
    }

    // Controls
    glColor3f(0.9f, 0.9f, 0.9f);
    drawText(halfWindowWidth - 90.0f, 20.0f,
             "Drag to shoot | R restart | Q quit", GLUT_BITMAP_HELVETICA_12);

    // Game over / win messages
    if (gameWon) {
        glColor3f(0.0f, 0.0f, 0.0f);
        drawText(halfWindowWidth - 119.0f, halfWindowHeight + 2.0f, "YOU WIN! ALL PIGS DESTROYED!", GLUT_BITMAP_TIMES_ROMAN_24);
        glColor3f(1.0f, 0.85f, 0.0f);
        drawText(halfWindowWidth - 120.0f, halfWindowHeight, "YOU WIN! ALL PIGS DESTROYED!", GLUT_BITMAP_TIMES_ROMAN_24);
        glColor3f(1.0f, 1.0f, 1.0f);
        drawText(halfWindowWidth - 80.0f, halfWindowHeight - 30.0f, "Press R to Play Again", GLUT_BITMAP_HELVETICA_18);
    } else if (gameOver) {
        glColor3f(0.0f, 0.0f, 0.0f);
        drawText(halfWindowWidth - 99.0f, halfWindowHeight + 2.0f, "GAME OVER! NO MORE BIRDS!", GLUT_BITMAP_TIMES_ROMAN_24);
        glColor3f(0.9f, 0.15f, 0.1f);
        drawText(halfWindowWidth - 100.0f, halfWindowHeight, "GAME OVER! NO MORE BIRDS!", GLUT_BITMAP_TIMES_ROMAN_24);
        glColor3f(1.0f, 1.0f, 1.0f);
        drawText(halfWindowWidth - 80.0f, halfWindowHeight - 30.0f, "Press R to Restart", GLUT_BITMAP_HELVETICA_18);
    } else if (levelTransitionFrames > 0) {
        glColor3f(0.0f, 0.0f, 0.0f);
        drawText(halfWindowWidth - 74.0f, halfWindowHeight + 2.0f, "LEVEL CLEARED!", GLUT_BITMAP_TIMES_ROMAN_24);
        glColor3f(1.0f, 0.92f, 0.2f);
        drawText(halfWindowWidth - 75.0f, halfWindowHeight, "LEVEL CLEARED!", GLUT_BITMAP_TIMES_ROMAN_24);
        drawText(halfWindowWidth - 88.0f, halfWindowHeight - 30.0f, "Preparing next level...", GLUT_BITMAP_HELVETICA_18);
    }
}

// --- Draw Title / Logo ---
void drawLogo() {
    const float halfWindowWidth = WINDOW_WIDTH * 0.5f;

    // "ANGRY BIRDS" title
    glColor3f(0.0f, 0.0f, 0.0f);
    drawText(halfWindowWidth - 63.0f, WINDOW_HEIGHT - 32.0f, "ANGRY BIRDS", GLUT_BITMAP_TIMES_ROMAN_24);
    glColor3f(COLOR_RED.r, COLOR_RED.g, COLOR_RED.b);
    drawText(halfWindowWidth - 65.0f, WINDOW_HEIGHT - 30.0f, "ANGRY BIRDS", GLUT_BITMAP_TIMES_ROMAN_24);
}

// ============================================================
//  PHYSICS & COLLISION
// ============================================================
bool circleRectCollision(float cx, float cy, float cr,
                         float rx, float ry, float rw, float rh) {
    float closestX = fmax(rx - rw/2, fmin(cx, rx + rw/2));
    float closestY = fmax(ry, fmin(cy, ry + rh));
    float dx = cx - closestX;
    float dy = cy - closestY;
    return (dx * dx + dy * dy) < (cr * cr);
}

bool circleCircleCollision(float x1, float y1, float r1,
                           float x2, float y2, float r2) {
    float dx = x2 - x1;
    float dy = y2 - y1;
    float dist = dx * dx + dy * dy;
    float rSum = r1 + r2;
    return dist < (rSum * rSum);
}

void checkCollisions(Bird &b) {
    if (!b.launched || b.stopped) return;

    float speed = sqrt(b.vx * b.vx + b.vy * b.vy);

    // Bird vs Blocks
    for (int i = 0; i < numBlocks; i++) {
        if (!blocks[i].alive) continue;
        if (circleRectCollision(b.x, b.y, b.radius,
                                blocks[i].x, blocks[i].y,
                                blocks[i].width, blocks[i].height)) {
            // Resolve overlap first to avoid sticky repeated flips.
            float left = blocks[i].x - blocks[i].width * 0.5f;
            float right = blocks[i].x + blocks[i].width * 0.5f;
            float bottom = blocks[i].y;
            float top = blocks[i].y + blocks[i].height;
            float closestX = fmax(left, fmin(b.x, right));
            float closestY = fmax(bottom, fmin(b.y, top));
            float dx = b.x - closestX;
            float dy = b.y - closestY;
            float distSq = dx * dx + dy * dy;

            float nx = 0.0f, ny = 1.0f;
            float dist = 0.0f;
            if (distSq > 1e-6f) {
                dist = sqrt(distSq);
                nx = dx / dist;
                ny = dy / dist;
            } else {
                // Fallback normal when center is very close to an edge/corner.
                float dLeft = fabs(b.x - left);
                float dRight = fabs(right - b.x);
                float dBottom = fabs(b.y - bottom);
                float dTop = fabs(top - b.y);
                float minD = dLeft;
                nx = -1.0f; ny = 0.0f;
                if (dRight < minD) { minD = dRight; nx = 1.0f; ny = 0.0f; }
                if (dBottom < minD) { minD = dBottom; nx = 0.0f; ny = -1.0f; }
                if (dTop < minD) { nx = 0.0f; ny = 1.0f; }
            }

            float penetration = b.radius - dist;
            if (penetration > 0.0f) {
                b.x += nx * (penetration + 0.8f);
                b.y += ny * (penetration + 0.8f);
            }

            // Easy mode: any touched block breaks immediately.
            if (blocks[i].alive) {
                blocks[i].alive = false;
                score += 700;
                spawnExplosion(blocks[i].x, blocks[i].y + blocks[i].height / 2, COLOR_WOOD, 18);
            }

            // Limit collision response frequency to prevent unnatural backward ping-pong.
            if (b.hitCooldown <= 0) {
                // Keep momentum so the bird can pass through destroyed blocks.
                b.vx *= 0.96f;
                b.vy *= 0.96f;
                b.hitCooldown = 1;
            }
        }
    }

    // Bird vs Pigs
    for (int i = 0; i < numPigs; i++) {
        if (!pigs[i].alive) continue;
        if (circleCircleCollision(b.x, b.y, b.radius,
                                  pigs[i].x, pigs[i].y, pigs[i].radius)) {
            pigs[i].alive = false;
            pigsAlive--;
            score += 5000;
            spawnExplosion(pigs[i].x, pigs[i].y, COLOR_PIG_GREEN, 20);
        }
    }
}

void updatePhysics(float dt) {
    if (levelTransitionFrames > 0) {
        levelTransitionFrames--;
        if (levelTransitionFrames == 0) {
            currentLevel++;
            if (currentLevel > TOTAL_LEVELS) {
                currentLevel = 1;
            }
            currentBird = 0;
            totalBirds = 4;
            birdStopTimer = 0;
            isDragging = false;
            initBirds();
            initLevel(currentLevel);
        }
        return;
    }

    if (currentBird >= totalBirds) {
        if (!gameWon) gameOver = true;
        return;
    }

    // Update current bird
    Bird &b = birds[currentBird];
    if (b.launched && !b.stopped && b.active) {
        b.flightTime += dt;
        // Integrate in substeps for smoother physics/collision.
        int substeps = 3;
        float stepDt = dt / (float)substeps;
        for (int s = 0; s < substeps && !b.stopped; s++) {
            if (b.hitCooldown > 0) b.hitCooldown--;
            b.vx *= (1.0f - AIR_DRAG * stepDt);
            b.vy *= (1.0f - AIR_DRAG * stepDt * 0.2f);
            b.vy += GRAVITY * stepDt;
            b.x += b.vx * stepDt;
            b.y += b.vy * stepDt;

            // Trail
            b.trailTimer++;
            if (b.trailTimer % 3 == 0 && b.trail_count < 200) {
                b.trailX[b.trail_count] = b.x;
                b.trailY[b.trail_count] = b.y;
                b.trail_count++;
            }

            // Ground collision
            if (b.y - b.radius <= GROUND_Y) {
                b.y = GROUND_Y + b.radius;
                if (fabs(b.vy) > 45.0f) {
                    b.vy = -b.vy * 0.22f;
                } else {
                    b.vy = 0;
                }
                b.vx *= GROUND_FRICTION;
                if (fabs(b.vx) < 5.0f && fabs(b.vy) < 5.0f) {
                    b.stopped = true;
                }
            }

            // Out of bounds
            if (b.x > WINDOW_WIDTH + 100 || b.x < -100 || b.y < -100) {
                b.stopped = true;
            }

            checkCollisions(b);
        }

        // Failsafe: if bird is trapped/motionless too long, end this turn.
        float speed = sqrt(b.vx * b.vx + b.vy * b.vy);
        float moveDx = b.x - b.lastX;
        float moveDy = b.y - b.lastY;
        float moveDist = sqrt(moveDx * moveDx + moveDy * moveDy);
        if (speed < 18.0f && moveDist < 1.2f) {
            b.stillFrames++;
        } else {
            b.stillFrames = 0;
        }
        b.lastX = b.x;
        b.lastY = b.y;

        if (b.stillFrames > 75 || b.flightTime > 12.0f) {
            b.stopped = true;
        }
    }

    // Check if bird stopped -> switch to next
    if (b.launched && b.stopped) {
        birdStopTimer++;
        if (birdStopTimer > 60) { // ~1 second delay
            birdStopTimer = 0;
            b.active = false;
            currentBird++;
            if (currentBird < totalBirds) {
                birds[currentBird].x = SLING_X;
                birds[currentBird].y = SLING_Y;
                birds[currentBird].vx = 0.0f;
                birds[currentBird].vy = 0.0f;
                birds[currentBird].launched = false;
                birds[currentBird].stopped = false;
                birds[currentBird].active = true;
                birds[currentBird].trail_count = 0;
                birds[currentBird].trailTimer = 0;
                birds[currentBird].hitCooldown = 0;
                birds[currentBird].stillFrames = 0;
                birds[currentBird].lastX = SLING_X;
                birds[currentBird].lastY = SLING_Y;
                birds[currentBird].flightTime = 0.0f;
            }
        }
    } else {
        birdStopTimer = 0;
    }

    // Pig gravity (pigs fall if support removed)
    for (int i = 0; i < numPigs; i++) {
        if (!pigs[i].alive) continue;
        // Check if there's a block or ground under the pig
        bool supported = false;
        if (pigs[i].y - pigs[i].radius <= GROUND_Y + 2) supported = true;
        for (int j = 0; j < numBlocks; j++) {
            if (!blocks[j].alive) continue;
            float px = pigs[i].x, py = pigs[i].y - pigs[i].radius;
            if (px >= blocks[j].x - blocks[j].width/2 &&
                px <= blocks[j].x + blocks[j].width/2 &&
                py >= blocks[j].y + blocks[j].height - 5 &&
                py <= blocks[j].y + blocks[j].height + 5) {
                supported = true;
                break;
            }
        }
        if (!supported) {
            pigs[i].vy += GRAVITY * dt;
            pigs[i].y += pigs[i].vy * dt;
            if (pigs[i].y - pigs[i].radius <= GROUND_Y) {
                pigs[i].y = GROUND_Y + pigs[i].radius;
                pigs[i].vy = 0;
            }
        }
    }

    // Block gravity (dependency-based support: only blocks with real support stay)
    for (int i = 0; i < numBlocks; i++) {
        if (!blocks[i].alive) continue;
        bool supported = false;
        float supportTop = GROUND_Y;
        if (blocks[i].y <= GROUND_Y + 1.0f) {
            supported = true;
            supportTop = GROUND_Y;
        }
        if (!supported) {
            float bestSupportTop = -1e9f;
            for (int j = 0; j < numBlocks; j++) {
                if (i == j || !blocks[j].alive || !blockStable[j]) continue;
                float topJ = blocks[j].y + blocks[j].height;
                // Only treat blocks below as support, with tight snap tolerance.
                bool nearTop = blocks[i].y >= topJ - 3.0f && blocks[i].y <= topJ + 6.0f;
                bool isBelow = topJ <= blocks[i].y + 6.0f;
                if (nearTop && isBelow && topJ > bestSupportTop) {
                    bestSupportTop = topJ;
                }
            }
            if (bestSupportTop > -1e8f) {
                float leftA = blocks[i].x - blocks[i].width * 0.5f;
                float rightA = blocks[i].x + blocks[i].width * 0.5f;
                float totalSupportOverlap = 0.0f;
                for (int j = 0; j < numBlocks; j++) {
                    if (i == j || !blocks[j].alive || !blockStable[j]) continue;
                    float topJ = blocks[j].y + blocks[j].height;
                    if (fabs(topJ - bestSupportTop) > 4.0f) continue;
                    float leftB = blocks[j].x - blocks[j].width * 0.5f;
                    float rightB = blocks[j].x + blocks[j].width * 0.5f;
                    float overlap = fmin(rightA, rightB) - fmax(leftA, leftB);
                    if (overlap > 0.0f) totalSupportOverlap += overlap;
                }
                float minSupport = fmax(8.0f, blocks[i].width * 0.18f);
                if (totalSupportOverlap >= minSupport) {
                    supported = true;
                }
            }
            if (supported) {
                supportTop = bestSupportTop;
            }
        }
        if (supported) {
            // Keep supported blocks tightly settled on their support plane.
            blocks[i].y = supportTop;
            blocks[i].vy = 0;
            blockDriftX[i] = 0.0f;
            blockStable[i] = true;
        }
        if (!supported) {
            blocks[i].vy += GRAVITY * dt * 0.8f;
            blocks[i].y += blocks[i].vy * dt;
            if (blocks[i].y <= GROUND_Y) {
                blocks[i].y = GROUND_Y;
                blocks[i].vy = 0;
                blockDriftX[i] = 0.0f;
                blockStable[i] = true;
            } else {
                blockStable[i] = false;
            }
        }
    }

    // Update particles
    for (int i = 0; i < MAX_PARTICLES; i++) {
        if (!particles[i].active) continue;
        particles[i].vy += GRAVITY * 0.5f * dt;
        particles[i].x += particles[i].vx * dt;
        particles[i].y += particles[i].vy * dt;
        particles[i].life -= dt * 1.5f;
        if (particles[i].life <= 0) particles[i].active = false;
    }

    // Update clouds
    for (int i = 0; i < 5; i++) {
        clouds[i].x += clouds[i].speed * dt;
        if (clouds[i].x > WINDOW_WIDTH + 100) {
            clouds[i].x = -80;
            clouds[i].y = 450.0f + (float)(rand() % 200);
        }
    }

    // Check win/lose conditions
    if (pigsAlive <= 0 && !gameWon && levelTransitionFrames == 0) {
        score += 5000;
        levelTransitionFrames = 120; // 2 seconds delay before next/loop level
    }
    if (!gameWon && currentBird >= totalBirds) {
        gameOver = true;
    }
}

// ============================================================
//  GLUT CALLBACKS
// ============================================================
void display() {
    glClear(GL_COLOR_BUFFER_BIT);

    drawSky();
    drawClouds();
    drawHills();
    drawGround();
    drawSlingshot();

    // Draw blocks
    for (int i = 0; i < numBlocks; i++) {
        drawBlock(blocks[i]);
    }

    // Draw pigs
    for (int i = 0; i < numPigs; i++) {
        drawPig(pigs[i]);
    }

    // Draw trail
    if (currentBird < totalBirds) {
        drawTrail(birds[currentBird]);
    }

    // Draw slingshot band (back)
    if (currentBird < totalBirds && !birds[currentBird].launched) {
        if (isDragging) {
            drawSlingshotBand(dragX, dragY);
            drawAimDots(dragX, dragY);
        } else {
            drawSlingshotBand(birds[currentBird].x, birds[currentBird].y);
        }
    }

    // Draw birds
    // Waiting birds first
    for (int i = currentBird + 1; i < totalBirds; i++) {
        if (birds[i].active) drawBird(birds[i]);
    }
    // Current / launched birds
    for (int i = 0; i <= currentBird && i < totalBirds; i++) {
        if (birds[i].active) drawBird(birds[i]);
    }

    // Front slingshot band
    if (currentBird < totalBirds && !birds[currentBird].launched) {
        if (isDragging) {
            drawSlingshotFrontBand(dragX, dragY);
        } else {
            drawSlingshotFrontBand(birds[currentBird].x, birds[currentBird].y);
        }
    }

    // Draw particles
    drawParticles();

    // Draw UI
    drawUI();
    drawLogo();

    glutSwapBuffers();
}

void timer(int value) {
    int currentTime = glutGet(GLUT_ELAPSED_TIME);
    float dt = (currentTime - lastTime) / 1000.0f;
    if (dt > 0.05f) dt = 0.05f; // Cap delta time
    lastTime = currentTime;

    if (!gameOver && !gameWon) {
        updatePhysics(dt);
    }

    glutPostRedisplay();
    glutTimerFunc(16, timer, 0); // ~60 FPS
}

void mouse(int button, int state, int x, int y) {
    // Convert to our coordinate system
    float mx = (float)x;
    float my = (float)(WINDOW_HEIGHT - y);

    if (gameOver || gameWon) return;
    if (currentBird >= totalBirds) return;

    Bird &b = birds[currentBird];
    if (b.launched) return;

    if (button == GLUT_LEFT_BUTTON) {
        if (state == GLUT_DOWN) {
            // Check if click is near the bird on slingshot
            float dx = mx - b.x;
            float dy = my - b.y;
            if (sqrt(dx * dx + dy * dy) < 50) {
                isDragging = true;
                dragX = mx;
                dragY = my;
            }
        } else if (state == GLUT_UP && isDragging) {
            isDragging = false;
            // Calculate launch velocity
            float dx = SLING_X - dragX;
            float dy = SLING_Y - dragY;
            float dist = sqrt(dx * dx + dy * dy);

            if (dist > 10) {
                b.vx = dx * LAUNCH_POWER;
                b.vy = dy * LAUNCH_POWER;
                b.launched = true;
                b.stopped = false;
                b.x = SLING_X;
                b.y = SLING_Y;
                b.stillFrames = 0;
                b.lastX = b.x;
                b.lastY = b.y;
                b.flightTime = 0.0f;
                b.hitCooldown = 0;
            }
        }
    }
}

void motion(int x, int y) {
    if (!isDragging) return;

    float mx = (float)x;
    float my = (float)(WINDOW_HEIGHT - y);

    // Limit drag distance
    float dx = mx - SLING_X;
    float dy = my - SLING_Y;
    float dist = sqrt(dx * dx + dy * dy);
    float maxDist = 100.0f;

    if (dist > maxDist) {
        mx = SLING_X + dx / dist * maxDist;
        my = SLING_Y + dy / dist * maxDist;
    }

    // Only allow pulling backward/downward
    if (mx > SLING_X + 20) mx = SLING_X + 20;

    dragX = mx;
    dragY = my;

    // Update bird position to follow drag
    birds[currentBird].x = dragX;
    birds[currentBird].y = dragY;
}

void keyboard(unsigned char key, int x, int y) {
    switch (key) {
        case 'r':
        case 'R':
            initGame();
            break;
        case 'q':
        case 'Q':
        case 27: // ESC
            exit(0);
            break;
    }
}

void reshape(int w, int h) {
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0, WINDOW_WIDTH, 0, WINDOW_HEIGHT);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

// ============================================================
//  MAIN
// ============================================================
int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(WINDOW_WIDTH, WINDOW_HEIGHT);
    glutInitWindowPosition(50, 50);
    glutCreateWindow("Angry Birds - Bresenham Line & Circle Algorithms | Computer Graphics Project");

    glClearColor(0.5f, 0.8f, 1.0f, 1.0f);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0, WINDOW_WIDTH, 0, WINDOW_HEIGHT);
    glMatrixMode(GL_MODELVIEW);
    glPointSize(1.0);

    initGame();

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutMouseFunc(mouse);
    glutMotionFunc(motion);
    glutKeyboardFunc(keyboard);
    glutTimerFunc(16, timer, 0);

    glutMainLoop();
    return 0;
}

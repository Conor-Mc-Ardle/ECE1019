#include "GeoDraw.h"

typedef struct {
    double r;
    double g;
    double b;
} colour;

typedef struct {
    double x;
    double y;
    double velocity_x;
    double velocity_y;
    colour colour;
} particle;

const int CANVAS_WIDTH = 600;
const int CANVAS_HEIGHT = 600;
const double PARTICLE_RADIUS = 10;
const int NUM_PARTICLES = 5;
const double TIME_STEP = 0.02;
const int FRAME_PAUSE_MS =20;

/* Part B*/
void stepParticle(particle *p, double dt) {
    p->x += p->velocity_x * dt;
    p->y += p->velocity_y * dt;
}
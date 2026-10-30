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
    const double minx = PARTICLE_RADIUS;
    const double maxx = CANVAS_WIDTH - PARTICLE_RADIUS;
    const double miny = PARTICLE_RADIUS;
    const double maxy = CANVAS_HEIGHT - PARTICLE_RADIUS;

    p->x += p->velocity_x * dt;
    p->y += p->velocity_y * dt;

    if (p->x < minx) {
        p->x = minx;
        p->velocity_x = -p->velocity_x;
    }
    else if (p->x > maxx) {
        p->x = maxx;
        p->velocity_x = -p->velocity_x;
    }

    if (p-> y < miny) {
        p->y = miny;
        p->velocity_y = -p->velocity_y;
    }
    else if (p->y > maxy) {
        p->y = maxy;
        p->velocity_y = -p->velocity_y;
    }
}

void drawParticles(const particle particles[], int n) {
    for (int i = 0; i < n; i++) {
        gd_setFillColor(particles[i].colour.r,
        particles[i].colour.g, particles[i].colour.b);
        gd_circleFilled(particles[i].x, particles[i].y, PARTICLE_RADIUS);
    }
}

int main() {
    particle particle[2] = {
        {50, 50, 100, 80, {1, 0, 0}},
        {550, 550, -100, -80, {0, 0.5, 1}}
    };

    for (int frame = 0; frame <100; frame++) {
        gd_clear();
        for (int i = 0; i < 2; i++) {
            stepParticle(&particle[i], TIME_STEP);
        }
        drawParticles(particle, 2);
        gd_pause(20);
    }

    gd_save("partices.html");
}
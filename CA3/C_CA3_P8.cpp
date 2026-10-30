#include "GeoDraw.h"
#include <stdlib.h>
#include <time.h>
#include <math.h>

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
const int NUM_PARTICLES = 20;
const double TIME_STEP = 0.02;
const int FRAME_PAUSE_MS =20;
const double MIN_SPEED = 80;
const double MAX_SPEED = 250;
const int NUM_FRAMES = 500;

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

double randomdouble(double min, double max) {
    return min + (max - min) * rand() / RAND_MAX;
}

void initialiseparticles(particle particles[], int n){
    for (int i = 0; i < n; i++) {
        particles[i].x = randomdouble(PARTICLE_RADIUS, CANVAS_WIDTH - PARTICLE_RADIUS);
        particles[i].y = randomdouble(PARTICLE_RADIUS, CANVAS_HEIGHT - PARTICLE_RADIUS);

        double angle = randomdouble(0, 2 * M_PI);
        double speed = randomdouble(MIN_SPEED, MAX_SPEED);
        particles[i].velocity_x = speed * cos(angle);
        particles[i].velocity_y = speed * sin(angle);

        particles[i].colour.r = randomdouble(0.3, 1);
        particles[i].colour.g = randomdouble(0.3, 1);
        particles[i].colour.b = randomdouble(0.3, 1);
    }
}

void stepsimulation(particle particles[], int n, double dt) {
    for (int i = 0; i < n; i++) {
        stepParticle(&particles[i], dt);
    }
}

void checkforcolision(particle particles[], int n) {
    const double mindistance = 2 * PARTICLE_RADIUS;

    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            double dx = particles[j].x - particles[i].x;
            double dy = particles[j].y - particles[i].y;
            double distance = sqrt(dx * dx + dy * dy);

            if (distance < mindistance) {
                particles[i].velocity_x = -particles[i].velocity_x;
                particles[i].velocity_y = -particles[i].velocity_y;
                particles[j].velocity_x = -particles[j].velocity_x;
                particles[j].velocity_y = -particles[j].velocity_y;

                double nx, ny;
                if (distance == 0) {
                    nx = 1;
                    ny = 0; }
                    else {
                        ny = dy / distance;
                        nx = dx / distance;
                }

                double shiftoverlap = (mindistance - distance) / 2;
                particles[i].x = particles[i].x - nx * shiftoverlap;
                particles[i].y = particles[i].y - ny * shiftoverlap;
                particles[j].x = particles[j].x + nx * shiftoverlap;
                particles[j].y = particles[j].y + ny * shiftoverlap;
            }
        }
    }
}

void runparticlechambersimulation() {
    particle particles[NUM_PARTICLES];

    initialiseparticles(particles, NUM_PARTICLES);
    gd_resetCanvasSize(CANVAS_WIDTH, CANVAS_HEIGHT);
    gd_setCanvasColor(BLACK);

    for (int frame = 0; frame < NUM_FRAMES; frame++) {
        gd_clear();
        checkforcolision(particles, NUM_PARTICLES);
        stepsimulation(particles, NUM_PARTICLES, TIME_STEP);
        drawParticles(particles, NUM_PARTICLES);
        gd_pause(FRAME_PAUSE_MS);
    }

    gd_save("particle_chamber_final.html");
}
int main() {
    srand(time(NULL));
    runparticlechambersimulation();
}
#include <graphics.h>
#include <conio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <stdio.h>

const int MAX_RAIN = 1000;
const int MAX_SNOW = 500;
const int MAX_FOG = 200;
const int GROUND_LEVEL = 50;
const int MAX_SNOW_ACCUMULATION = 1000;

struct Particle {
    float x, y;
    float speed;
    float size;
    int alpha;
    float windEffect;
};

struct Environment {
    int timeOfDay;
    int cloudCover;
    int temperature;
};

int MAKE_COLOR(int r, int g, int b) {
    return COLOR(r, g, b);
}

void drawBackground(Environment env) {
    setfillstyle(SOLID_FILL, LIGHTBLUE);
    bar(0, 0, getmaxx(), getmaxy());

    setcolor(MAKE_COLOR(30, 30, 10));
    setfillstyle(SOLID_FILL, MAKE_COLOR(40, 35, 20));
    bar(0, getmaxy() - GROUND_LEVEL, getmaxx(), getmaxy());

    setcolor(MAKE_COLOR(50, 50, 30));
    for (int i = 0; i < 5; i++) {
        int x = rand() % getmaxx();
        int width = 50 + rand() % 100;
        int height = 5 + rand() % 20;
        bar(x, getmaxy() - GROUND_LEVEL - height, x + width, getmaxy() - GROUND_LEVEL);
    }

    if (env.cloudCover > 30) {
        setcolor(MAKE_COLOR(200, 200, 200));
        setfillstyle(SOLID_FILL, MAKE_COLOR(220, 220, 220));
        for (int i = 0; i < env.cloudCover / 5; i++) {
            int x = rand() % getmaxx();
            int y = 20 + rand() % 100;
            int size = 30 + rand() % 70;
            fillellipse(x, y, size, size/2);
            fillellipse(x + size/2, y - size/4, size/2, size/3);
        }
    }
}

void drawRain(Particle rain[], Environment env) {
    static float globalWind = 0.0f;
    static int windChangeCounter = 0;

    windChangeCounter++;
    if (windChangeCounter % 100 == 0) {
        globalWind += (rand() % 100 - 50) / 100.0f;
        globalWind = fmax(-2.0f, fmin(2.0f, globalWind));
    }

    for (int i = 0; i < MAX_RAIN; i++) {
        int brightness = 150 + (rain[i].y / (getmaxy() - GROUND_LEVEL)) * 50;
        if (env.timeOfDay < 6 || env.timeOfDay > 18) brightness /= 2;

        setcolor(MAKE_COLOR(brightness/2, brightness/2, brightness));

        float angle = atan2(10, 1 + rain[i].windEffect + globalWind);
        int endX = rain[i].x + cos(angle) * 15;
        int endY = rain[i].y + sin(angle) * 15;
        line(rain[i].x, rain[i].y, endX, endY);

        rain[i].y += rain[i].speed * 0.5f;
        rain[i].x += (rain[i].windEffect + globalWind) * 0.5f;

        if (rain[i].y > getmaxy() || rain[i].x < 0 || rain[i].x > getmaxx()) {
            rain[i].y = rand() % 100 - 200;
            rain[i].x = rand() % (getmaxx() + 200) - 100;
            rain[i].speed = 8 + rand() % 8 + (env.temperature / 10.0);
            rain[i].windEffect = (rand() % 100 - 50) / 50.0f;
        }
    }
}

void drawSnow(Particle snow[], Environment env) {
    static int snowAccumulation = 0;
    static float accumulatedSnow[MAX_SNOW_ACCUMULATION] = {0};

    for (int i = 0; i < MAX_SNOW; i++) {
        int flakeSize = snow[i].size;
        int brightness = 200 + (rand() % 55);
        if (env.timeOfDay < 6 || env.timeOfDay > 18) brightness -= 50;

        setcolor(WHITE);
        setfillstyle(SOLID_FILL, WHITE);

        if (flakeSize < 2) {
            putpixel(snow[i].x, snow[i].y, WHITE);
        } else {
            fillellipse(snow[i].x, snow[i].y, flakeSize, flakeSize);
        }

        snow[i].y += snow[i].speed * 0.5f;
        snow[i].x += sin(snow[i].y / 20.0) * 0.4;

        if (snow[i].y > getmaxy() - GROUND_LEVEL) {
            snow[i].y = rand() % 100 - 200;
            snow[i].x = rand() % (getmaxx() + 200) - 100;
        }
    }
}

void drawFog(Particle fog[], Environment env) {
    for (int i = 0; i < MAX_FOG; i++) {
        int brightness = 180;
        if (rand() % 100 < fog[i].alpha) {
            int size = fog[i].size;
            for (int r = size; r > 0; r--) {
                setcolor(MAKE_COLOR(brightness, brightness, brightness));
                circle((int)fog[i].x, (int)fog[i].y, r);
            }

            fog[i].x += cos(fog[i].y / 50.0) * 0.2;
            fog[i].y += sin(fog[i].x / 70.0) * 0.1;

            if (fog[i].x < -50) fog[i].x = getmaxx() + 50;
            if (fog[i].x > getmaxx() + 50) fog[i].x = -50;
            if (fog[i].y < -50) fog[i].y = getmaxy() + 50;
            if (fog[i].y > getmaxy() + 50) fog[i].y = -50;
        }
    }
}

void simulateWeather(int choice) {
    cleardevice();
    Environment env = {12, 70, 0};

    Particle rain[MAX_RAIN], snow[MAX_SNOW], fog[MAX_FOG];
    for (int i = 0; i < MAX_RAIN; i++) {
        rain[i] = {(float)(rand() % (getmaxx() + 200) - 100),
                   (float)(rand() % 200 - 300),
                   8 + rand() % 8,
                   0, 0, (rand() % 100 - 50) / 50.0f};
    }
    for (int i = 0; i < MAX_SNOW; i++) {
        snow[i] = {(float)(rand() % (getmaxx() + 200) - 100),
                   (float)(rand() % 200 - 300),
                   1 + rand() % 3,
                   1 + rand() % 4};
    }
    for (int i = 0; i < MAX_FOG; i++) {
        fog[i] = {(float)(rand() % getmaxx()),
                  (float)(rand() % (getmaxy() - GROUND_LEVEL)),
                  0, 10 + rand() % 50, 20 + rand() % 60};
    }

    while (!kbhit()) {
        drawBackground(env);

        switch (choice) {
            case 1: drawRain(rain, env); break;
            case 2: drawSnow(snow, env); break;
            case 3: drawFog(fog, env); break;
        }

        delay(50);
    }
}

int main() {
    int gd = DETECT, gm;
    initgraph(&gd, &gm, (char*)"");
    setbkcolor(LIGHTBLUE);
    cleardevice();

    srand(time(0));
    int choice;

    while (true) {
        cleardevice();
        setcolor(WHITE);
        settextstyle(DEFAULT_FONT, HORIZ_DIR, 2);
        outtextxy(150, 50, (char*)"ULTRA-REALISTIC WEATHER SIMULATOR");
        settextstyle(DEFAULT_FONT, HORIZ_DIR, 1);

        outtextxy(200, 120, (char*)"1. Rain");
        outtextxy(200, 150, (char*)"2. Snow");
        outtextxy(200, 180, (char*)"3. Fog");
        outtextxy(200, 220, (char*)"Press 1-3 to choose, Esc to exit");

        char ch = getch();
        if (ch == 27) break;
        else if (ch >= '1' && ch <= '3') {
            choice = ch - '0';
            simulateWeather(choice);
        }
    }

    closegraph();
    return 0;
}

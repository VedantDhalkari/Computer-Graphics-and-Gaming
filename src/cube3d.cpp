#include <graphics.h>
#include <conio.h>
#include <stdlib.h>
#include <time.h>
#include <dos.h>
#include <math.h>

const int MAX_PARTICLES = 500;  // Increased for better effect
const int MAX_FOG_PARTICLES = 100;

struct Particle {
    int x, y;
    int speed;
    int size;
    int alpha;  // For fog transparency effect simulation
};

// Improved rain with wind effect and splash
void drawRain(Particle rain[]) {
    static int wind = 0;
    static int counter = 0;
    
    // Simulate changing wind direction
    counter++;
    if (counter % 50 == 0) {
        wind = rand() % 5 - 2;  // -2 to 2 wind effect
    }
    
    for (int i = 0; i < MAX_PARTICLES; i++) {
        // Draw rain with slight wind effect
        setcolor(LIGHTBLUE);
        line(rain[i].x, rain[i].y, rain[i].x + wind, rain[i].y + 10);
        
        // Update position with wind
        rain[i].y += rain[i].speed;
        rain[i].x += wind;
        
        // Rain splash when hitting bottom
        if (rain[i].y > getmaxy() - 5) {
            setcolor(LIGHTBLUE);
            circle(rain[i].x, getmaxy(), 2);
        }
        
        // Reset particles that go off screen
        if (rain[i].y > getmaxy() || rain[i].x < 0 || rain[i].x > getmaxx()) {
            rain[i].y = rand() % 50 - 100;  // Start above top of screen
            rain[i].x = rand() % getmaxx();
            rain[i].speed = 5 + rand() % 10;  // Variable speeds
        }
    }
}

// Enhanced snow with accumulation and melting
void drawSnow(Particle snow[]) {
    static int groundSnow = 0;
    
    for (int i = 0; i < MAX_PARTICLES; i++) {
        // Draw snowflake with random size
        setcolor(WHITE);
        setfillstyle(SOLID_FILL, WHITE);
        fillellipse(snow[i].x, snow[i].y, snow[i].size, snow[i].size);
        
        // Snow movement with more natural drifting
        snow[i].y += snow[i].speed;
        snow[i].x += (rand() % 5 - 2) * (snow[i].speed / 2.0);
        
        // Simulate some snow accumulation
        if (snow[i].y > getmaxy() - 5 - groundSnow) {
            if (rand() % 10 < 3 && groundSnow < 50) {  // 30% chance to accumulate
                groundSnow++;
                setcolor(WHITE);
                line(0, getmaxy() - groundSnow, getmaxx(), getmaxy() - groundSnow);
            }
            snow[i].y = rand() % 50 - 100;
            snow[i].x = rand() % getmaxx();
        }
        
        // Reset particles that go off screen
        if (snow[i].x < 0 || snow[i].x > getmaxx()) {
            snow[i].y = rand() % 50 - 100;
            snow[i].x = rand() % getmaxx();
        }
    }
    
    // Slowly melt accumulated snow
    if (groundSnow > 0 && rand() % 100 < 2) {
        groundSnow--;
    }
}

// Improved fog with depth effect
void drawFog(Particle fog[]) {
    for (int i = 0; i < MAX_FOG_PARTICLES; i++) {
        // Simulate transparency by drawing fewer particles
        if (rand() % 100 < fog[i].alpha) {
            setcolor(LIGHTGRAY);
            setfillstyle(SOLID_FILL, LIGHTGRAY);
            
            // Draw different sizes for depth effect
            int size = fog[i].size;
            fillellipse(fog[i].x, fog[i].y, size, size);
            
            // Move fog particles slightly
            fog[i].x += rand() % 3 - 1;
            fog[i].y += rand() % 2 - 1;
            
            // Keep particles within bounds
            if (fog[i].x < 0) fog[i].x = getmaxx();
            if (fog[i].x > getmaxx()) fog[i].x = 0;
            if (fog[i].y < 0) fog[i].y = getmaxy();
            if (fog[i].y > getmaxy()) fog[i].y = 0;
        }
    }
}

void simulateWeather(int choice) {
    cleardevice();
    Particle particles[MAX_PARTICLES];
    Particle fog[MAX_FOG_PARTICLES];
    
    // Initialize particles based on weather type
    for (int i = 0; i < MAX_PARTICLES; i++) {
        particles[i].x = rand() % getmaxx();
        particles[i].y = rand() % getmaxy();
        
        switch (choice) {
            case 1:  // Rain
                particles[i].speed = 5 + rand() % 10;
                break;
            case 2:  // Snow
                particles[i].speed = 1 + rand() % 3;
                particles[i].size = 1 + rand() % 3;
                break;
        }
    }
    
    // Initialize fog particles
    for (int i = 0; i < MAX_FOG_PARTICLES; i++) {
        fog[i].x = rand() % getmaxx();
        fog[i].y = rand() % getmaxy();
        fog[i].alpha = 30 + rand() % 70;  // Random "transparency"
        fog[i].size = 10 + rand() % 40;   // Different sizes for depth
    }
    
    // Add a simple horizon line for reference
    setcolor(WHITE);
    line(0, getmaxy() - 5, getmaxx(), getmaxy() - 5);
    
    while (!kbhit()) {
        cleardevice();
        
        // Redraw horizon line
        setcolor(WHITE);
        line(0, getmaxy() - 5, getmaxx(), getmaxy() - 5);
        
        switch (choice) {
            case 1:
                drawRain(particles);
                outtextxy(10, 10, "Rain Simulation - Press any key to exit");
                break;
            case 2:
                drawSnow(particles);
                outtextxy(10, 10, "Snow Simulation - Press any key to exit");
                break;
            case 3:
                drawFog(fog);
                outtextxy(10, 10, "Fog Simulation - Press any key to exit");
                delay(100);  // Slower fog animation
                break;
        }
        delay(50);  // Balanced frame rate
    }
}

int main() {
    int gd = DETECT, gm;
    initgraph(&gd, &gm, "");
    
    // Set a dark background color for better contrast
    setbkcolor(BLACK);
    cleardevice();
    
    srand(time(0));
    int choice;

    while (true) {
        cleardevice();
        setcolor(WHITE);
        outtextxy(200, 100, "Enhanced Weather Effects Simulation");
        outtextxy(200, 130, "1. Rain with wind and splash effects");
        outtextxy(200, 150, "2. Snow with accumulation");
        outtextxy(200, 170, "3. Volumetric fog");
        outtextxy(200, 200, "Press 1-3 to choose, Esc to exit");

        char ch = getch();
        if (ch == 27) break;  // ESC
        else if (ch >= '1' && ch <= '3') {
            choice = ch - '0';
            simulateWeather(choice);
        }
    }

    closegraph();
    return 0;
}
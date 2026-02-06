#include <graphics.h>
#include <iostream>
#include <vector>
#include <windows.h>

using namespace std;

struct Point {
    int x, y;
};

const int GRID_SIZE = 3;
const int RADIUS = 30;
Point grid[GRID_SIZE][GRID_SIZE];
vector<int> selectedPattern;
vector<int> savedPattern = {1, 5, 9}; // Hardcoded saved pattern

void drawGrid() {
    setcolor(WHITE);
    int id = 1;
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            int x = 150 + j * 100;
            int y = 150 + i * 100;
            grid[i][j] = {x, y};
            circle(x, y, RADIUS);
            outtextxy(x - 5, y - 5, to_string(id).c_str());
            id++;
        }
    }
}

int getGridIdFromClick(int x, int y) {
    int id = 1;
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            int cx = grid[i][j].x;
            int cy = grid[i][j].y;
            if ((x - cx)*(x - cx) + (y - cy)*(y - cy) <= RADIUS*RADIUS) {
                return id;
            }
            id++;
        }
    }
    return -1;
}

void drawLines() {
    for (int i = 1; i < selectedPattern.size(); i++) {
        int id1 = selectedPattern[i-1];
        int id2 = selectedPattern[i];
        Point p1 = grid[(id1 - 1)/3][(id1 - 1)%3];
        Point p2 = grid[(id2 - 1)/3][(id2 - 1)%3];
        line(p1.x, p1.y, p2.x, p2.y);
    }
}

bool checkPattern() {
    return selectedPattern == savedPattern;
}

int main() {
    int gd = DETECT, gm;
    initgraph(&gd, &gm, "");

    outtextxy(200, 50, "Graphical Password Login");
    drawGrid();

    while (true) {
        if (GetAsyncKeyState(VK_LBUTTON)) {
            int x = mousex();
            int y = mousey();
            int id = getGridIdFromClick(x, y);
            if (id != -1 && (selectedPattern.empty() || selectedPattern.back() != id)) {
                selectedPattern.push_back(id);
                Point p = grid[(id - 1)/3][(id - 1)%3];
                setfillstyle(SOLID_FILL, GREEN);
                fillellipse(p.x, p.y, RADIUS - 5, RADIUS - 5);
                drawLines();
                delay(300);
            }
        }

        if (GetAsyncKeyState(VK_RETURN)) {
            if (checkPattern()) {
                outtextxy(200, 500, "Access Granted!");
            } else {
                outtextxy(200, 500, "Access Denied!");
            }
            delay(2000);
            cleardevice();
            selectedPattern.clear();
            outtextxy(200, 50, "Graphical Password Login");
            drawGrid();
        }
    }

    getch();
    closegraph();
    return 0;
}

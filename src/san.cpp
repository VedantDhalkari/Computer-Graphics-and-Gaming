#include <graphics.h>
#include <conio.h>
#include <stdio.h>
#include <math.h>

#define LEFT 1
#define RIGHT 2
#define BOTTOM 4
#define TOP 8

int xmin, ymin, xmax, ymax;

// Region code for a point (x, y)
int computeCode(int x, int y) {
    int code = 0;
    if (x < xmin)
        code |= LEFT;
    else if (x > xmax)
        code |= RIGHT;
    if (y < ymin)
        code |= BOTTOM;
    else if (y > ymax)
        code |= TOP;
    return code;
}

// Cohen-Sutherland Line Clipping Algorithm
void cohenSutherlandClip(int x1, int y1, int x2, int y2) {
    int code1 = computeCode(x1, y1);
    int code2 = computeCode(x2, y2);
    int accept = 0;

    while (1) {
        if ((code1 == 0) && (code2 == 0)) {
            accept = 1;
            break;
        } else if (code1 & code2) {
            break;
        } else {
            int x, y;
            int codeOut = code1 ? code1 : code2;

            if (codeOut & TOP) {
                x = x1 + (x2 - x1) * (ymax - y1) / (y2 - y1);
                y = ymax;
            } else if (codeOut & BOTTOM) {
                x = x1 + (x2 - x1) * (ymin - y1) / (y2 - y1);
                y = ymin;
            } else if (codeOut & RIGHT) {
                y = y1 + (y2 - y1) * (xmax - x1) / (x2 - x1);
                x = xmax;
            } else if (codeOut & LEFT) {
                y = y1 + (y2 - y1) * (xmin - x1) / (x2 - x1);
                x = xmin;
            }

            if (codeOut == code1) {
                x1 = x;
                y1 = y;
                code1 = computeCode(x1, y1);
            } else {
                x2 = x;
                y2 = y;
                code2 = computeCode(x2, y2);
            }
        }
    }

    if (accept) {
        setcolor(YELLOW);
        line(x1, y1, x2, y2);
    }
}

// Mid-Point Subdivision Line Clipping Algorithm (Recursive)
void midpointSubdivisionClip(int x1, int y1, int x2, int y2) {
    if ((x1 >= xmin && x1 <= xmax && y1 >= ymin && y1 <= ymax) &&
        (x2 >= xmin && x2 <= xmax && y2 >= ymin && y2 <= ymax)) {
        setcolor(YELLOW);
        line(x1, y1, x2, y2);
        return;
    }

    // Stop recursion for small segments
    if (abs(x1 - x2) < 2 && abs(y1 - y2) < 2) {
        return;
    }

    int mx = (x1 + x2) / 2;
    int my = (y1 + y2) / 2;

    midpointSubdivisionClip(x1, y1, mx, my);
    midpointSubdivisionClip(mx, my, x2, y2);
}

int main() {
    int gd = DETECT, gm;
    int x1, y1, x2, y2, choice;

    printf("Enter the clipping window coordinates (xmin ymin xmax ymax): ");
    scanf("%d %d %d %d", &xmin, &ymin, &xmax, &ymax);

    printf("Enter the coordinates of the line (x1 y1 x2 y2): ");
    scanf("%d %d %d %d", &x1, &y1, &x2, &y2);

    printf("\nChoose the line clipping algorithm:\n");
    printf("1. Cohen-Sutherland Line Clipping\n");
    printf("2. Mid-Point Subdivision Line Clipping\n");
    printf("Enter your choice (1/2): ");
    scanf("%d", &choice);

    initgraph(&gd, &gm, "C:\\MinGW\\include\\graphics.h");

    setcolor(CYAN);
    rectangle(xmin, ymin, xmax, ymax);

    setcolor(WHITE);
    line(x1, y1, x2, y2);

    delay(1500); // wait before clipping

    if (choice == 1) {
        cohenSutherlandClip(x1, y1, x2, y2);
    } else if (choice == 2) {
        midpointSubdivisionClip(x1, y1, x2, y2);
    } else {
        printf("Invalid choice!\n");
    }

    getch();
    closegraph();
    return 0;
}

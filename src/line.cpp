#include <stdio.h>
#include <graphics.h>
#include <conio.h>
#include <stdlib.h>

void DDA(int x1, int y1, int x2, int y2)
{
    int dx = x2 - x1, dy = y2 - y1, steps;
    float xIncrement, yIncrement, x = x1, y = y1;

    steps = (abs(dx) > abs(dy)) ? abs(dx) : abs(dy);

    xIncrement = dx / (float)steps;
    yIncrement = dy / (float)steps;

    for (int i = 0; i <= steps; i++)
    {
        putpixel((int)x, (int)y, WHITE);
        x += xIncrement;
        y += yIncrement;
        delay(3);
    }
}

int main()
{
    int gd = DETECT, gm;
    initgraph(&gd, &gm, "");

    int x1, y1, x2, y2, gap, count;
    int mouseX, mouseY;
    int clickCount = 0;

    printf("Enter the starting x1, y1 coordinates: ");
    scanf("%d %d", &x1, &y1);
    printf("Enter the ending x2, y2 coordinates: ");
    scanf("%d %d", &x2, &y2);
    printf("Enter the gap between lines: ");
    scanf("%d", &gap);
    printf("Enter the number of lines: ");
    scanf("%d", &count);

    while (clickCount < count)
    {
        while (!ismouseclick(WM_LBUTTONDOWN))
            ;
        getmouseclick(WM_LBUTTONDOWN, mouseX, mouseY);
        DDA(x1, y1 + (clickCount * gap), x2, y2 + (clickCount * gap));
        clickCount++;
    }

    getch();
    closegraph();
    return 0;
}
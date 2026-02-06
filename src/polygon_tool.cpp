/*Create an interactive polygon transformation
tool where undo/redo operations use stacks to
track transformation history.
*/
#ifndef M_PI    
#define M_PI 3.14159265358979323846
#endif

#include <graphics.h>
#include <conio.h>
#include <iostream>
#include <vector>
#include <stack>
#include <cmath>

using namespace std;

struct Point {
    int x, y;
};

struct MyPolygon {
    vector<Point> vertices;
};

stack<MyPolygon> undoStack;
stack<MyPolygon> redoStack;

void drawPolygon(const MyPolygon& poly) {
    int n = poly.vertices.size();
    for (int i = 0; i < n; i++) {
        line(poly.vertices[i].x, poly.vertices[i].y,
             poly.vertices[(i + 1) % n].x, poly.vertices[(i + 1) % n].y);
    }
}

MyPolygon translate(const MyPolygon& poly, int dx, int dy) {
    MyPolygon result = poly;
    for (auto& p : result.vertices) {
        p.x += dx;
        p.y += dy;
    }
    return result;
}

MyPolygon scale(const MyPolygon& poly, float sx, float sy) {
    MyPolygon result = poly;
    for (auto& p : result.vertices) {
        p.x = static_cast<int>(p.x * sx);
        p.y = static_cast<int>(p.y * sy);
    }
    return result;
}

MyPolygon rotate(const MyPolygon& poly, float angle) {
    MyPolygon result = poly;
    float rad = angle * M_PI / 180.0f;
    for (auto& p : result.vertices) {
        int x = p.x;
        int y = p.y;
        p.x = static_cast<int>(x * cos(rad) - y * sin(rad));
        p.y = static_cast<int>(x * sin(rad) + y * cos(rad));
    }
    return result;
}

void showMenu() {
    cout << "\n1. Translate\n2. Scale\n3. Rotate\n4. Undo\n5. Redo\n0. Exit\nChoice: ";
}

void redraw(const MyPolygon& poly) {
    cleardevice();
    drawPolygon(poly);
}

int main() {
    int gd = DETECT, gm;
    initgraph(&gd, &gm, "");

    MyPolygon poly;
    int n;
    cout << "Enter number of vertices: ";
    cin >> n;

    for (int i = 0; i < n; ++i) {
        Point p;
        cout << "Enter x y: ";
        cin >> p.x >> p.y;
        poly.vertices.push_back(p);
    }

    undoStack.push(poly);
    drawPolygon(poly);

    int choice;
    do {
        showMenu();
        cin >> choice;
        switch (choice) {
            case 1: {
                int dx, dy;
                cout << "Enter dx dy: ";
                cin >> dx >> dy;
                poly = translate(poly, dx, dy);
                undoStack.push(poly);
                while (!redoStack.empty()) redoStack.pop();
                break;
            }
            case 2: {
                float sx, sy;
                cout << "Enter sx sy: ";
                cin >> sx >> sy;
                poly = scale(poly, sx, sy);
                undoStack.push(poly);
                while (!redoStack.empty()) redoStack.pop();
                break;
            }
            case 3: {
                float angle;
                cout << "Enter angle (degrees): ";
                cin >> angle;
                poly = rotate(poly, angle);
                undoStack.push(poly);
                while (!redoStack.empty()) redoStack.pop();
                break;
            }
            case 4: {
                if (undoStack.size() > 1) {
                    redoStack.push(undoStack.top());
                    undoStack.pop();
                    poly = undoStack.top();
                } else {
                    cout << "Nothing to undo.\n";
                }
                break;
            }
            case 5: {
                if (!redoStack.empty()) {
                    undoStack.push(redoStack.top());
                    poly = redoStack.top();
                    redoStack.pop();
                } else {
                    cout << "Nothing to redo.\n";
                }
                break;
            }
            case 0:
                break;
            default:
                cout << "Invalid choice.\n";
        }
        redraw(poly);
    } while (choice != 0);

    getch();
    closegraph();
    return 0;
}

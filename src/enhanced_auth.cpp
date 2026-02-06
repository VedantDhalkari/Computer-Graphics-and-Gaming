#include <graphics.h>
#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>
#include <conio.h>

using namespace std;

struct User {
    string username;
    vector<pair<int, int>> pattern;
};

void drawGrid(const vector<pair<int, int>>& selectedPoints = {}) {
    cleardevice();

    setfillstyle(SOLID_FILL, CYAN);
    bar(120, 20, 380, 70);
    setbkcolor(CYAN);
    setcolor(BLACK);
    settextstyle(DEFAULT_FONT, HORIZ_DIR, 3);
    outtextxy(130, 30, const_cast<char*>("GRAPHICAL PASSWORD"));

    setfillstyle(SOLID_FILL, DARKGRAY);
    bar(100, 100, 350, 350);

    setcolor(WHITE);
    for (int i = 0; i < 6; i++) {
        line(100, 100 + i * 50, 350, 100 + i * 50);
        line(100 + i * 50, 100, 100 + i * 50, 350);
    }

    settextstyle(DEFAULT_FONT, HORIZ_DIR, 1);
    setbkcolor(BLACK);
    for (int i = 1; i <= 5; i++) {
        char num[2];
        sprintf(num, "%d", i);
        outtextxy(75, 115 + (i - 1) * 50, num);
        outtextxy(115 + (i - 1) * 50, 75, num);
    }

    setfillstyle(SOLID_FILL, RED);
    for (const auto& point : selectedPoints) {
        int x = 125 + (point.second - 1) * 50;
        int y = 125 + (point.first - 1) * 50;
        fillellipse(x, y, 10, 10);
    }

    setcolor(LIGHTCYAN);
    outtextxy(100, 370, const_cast<char*>("Instructions:"));
    outtextxy(100, 390, const_cast<char*>("1. Click on grid to select points"));
    outtextxy(100, 410, const_cast<char*>("2. Press 'C' to clear, ENTER to confirm (min 3)"));
}

vector<pair<int, int>> getPattern() {
    vector<pair<int, int>> pattern;
    while (true) {
        drawGrid(pattern);
        if (pattern.size() >= 3) {
            setcolor(GREEN);
            outtextxy(100, 450, const_cast<char*>("Press ENTER to confirm or add more points"));
        }

        int x, y;
        while (!ismouseclick(WM_LBUTTONDOWN)) {
            if (kbhit()) {
                char ch = getch();
                if (ch == 13 && pattern.size() >= 3) return pattern;
                if (ch == 'c' || ch == 'C') {
                    pattern.clear();
                    break;
                }
            }
            delay(100);
        }
        getmouseclick(WM_LBUTTONDOWN, x, y);
        if (x >= 100 && x <= 350 && y >= 100 && y <= 350) {
            int col = (x - 100) / 50 + 1;
            int row = (y - 100) / 50 + 1;
            bool exists = false;
            for (const auto& point : pattern) {
                if (point.first == row && point.second == col) {
                    exists = true;
                    break;
                }
            }
            if (!exists) {
                pattern.push_back({row, col});
            }
        }
    }
}

bool registerUser(const User& newUser) {
    ofstream file("passwords.dat", ios::app);
    if (!file) return false;
    file << newUser.username << " ";
    for (const auto& point : newUser.pattern) {
        file << point.first << " " << point.second << " ";
    }
    file << "\n";
    return true;
}

bool authenticate(const User& inputUser) {
    ifstream file("passwords.dat");
    if (!file) return false;
    string line;
    while (getline(file, line)) {
        istringstream iss(line);
        string storedUser;
        iss >> storedUser;
        if (storedUser == inputUser.username) {
            vector<pair<int, int>> storedPattern;
            int row, col;
            while (iss >> row >> col) {
                storedPattern.push_back({row, col});
            }
            return storedPattern == inputUser.pattern;
        }
    }
    return false;
}

void showRegistration() {
    cleardevice();
    setcolor(WHITE);
    settextstyle(DEFAULT_FONT, HORIZ_DIR, 2);
    outtextxy(150, 50, const_cast<char*>("REGISTRATION"));

    char username[50] = {0};
    settextstyle(DEFAULT_FONT, HORIZ_DIR, 1);
    outtextxy(100, 100, const_cast<char*>("Enter username:"));
    rectangle(100, 120, 400, 150);

    int i = 0;
    while (true) {
        if (kbhit()) {
            char ch = getch();
            if (ch == 13) break;
            if (ch == 8 && i > 0) {
                i--;
                username[i] = '\0';
            } else if (i < 49) {
                username[i++] = ch;
                username[i] = '\0';
            }
            setfillstyle(SOLID_FILL, BLACK);
            bar(101, 121, 399, 149);
            outtextxy(105, 125, username);
        }
    }

    User newUser;
    newUser.username = username;
    newUser.pattern = getPattern();

    cleardevice();
    settextstyle(DEFAULT_FONT, HORIZ_DIR, 2);
    if (registerUser(newUser)) {
        setcolor(GREEN);
        outtextxy(150, 200, const_cast<char*>("REGISTRATION SUCCESSFUL!"));
    } else {
        setcolor(RED);
        outtextxy(150, 200, const_cast<char*>("REGISTRATION FAILED!"));
    }
    getch();
}

void showLogin() {
    cleardevice();
    setcolor(WHITE);
    settextstyle(DEFAULT_FONT, HORIZ_DIR, 2);
    outtextxy(150, 50, const_cast<char*>("LOGIN"));

    char username[50] = {0};
    settextstyle(DEFAULT_FONT, HORIZ_DIR, 1);
    outtextxy(100, 100, const_cast<char*>("Enter username:"));
    rectangle(100, 120, 400, 150);

    int i = 0;
    while (true) {
        if (kbhit()) {
            char ch = getch();
            if (ch == 13) break;
            if (ch == 8 && i > 0) {
                i--;
                username[i] = '\0';
            } else if (i < 49) {
                username[i++] = ch;
                username[i] = '\0';
            }
            setfillstyle(SOLID_FILL, BLACK);
            bar(101, 121, 399, 149);
            outtextxy(105, 125, username);
        }
    }

    User inputUser;
    inputUser.username = username;
    inputUser.pattern = getPattern();

    cleardevice();
    settextstyle(DEFAULT_FONT, HORIZ_DIR, 2);
    if (authenticate(inputUser)) {
        setcolor(GREEN);
        outtextxy(150, 200, const_cast<char*>("LOGIN SUCCESSFUL!"));
    } else {
        setcolor(RED);
        outtextxy(150, 200, const_cast<char*>("LOGIN FAILED!"));
    }
    getch();
}

void mainMenu() {
    int gd = DETECT, gm;
    initgraph(&gd, &gm, "");

    while (true) {
        cleardevice();

        setfillstyle(SOLID_FILL, BLUE);
        bar(120, 30, 380, 80);
        setbkcolor(BLUE);
        setcolor(WHITE);
        settextstyle(DEFAULT_FONT, HORIZ_DIR, 3);
        outtextxy(140, 40, const_cast<char*>("MAIN MENU"));

        setfillstyle(SOLID_FILL, LIGHTGREEN);
        bar(150, 110, 350, 150);
        setcolor(BLACK);
        outtextxy(200, 125, const_cast<char*>("1. Register"));

        setfillstyle(SOLID_FILL, LIGHTBLUE);
        bar(150, 180, 350, 220);
        setcolor(BLACK);
        outtextxy(210, 195, const_cast<char*>("2. Login"));

        setfillstyle(SOLID_FILL, LIGHTRED);
        bar(150, 250, 350, 290);
        setcolor(BLACK);
        outtextxy(220, 265, const_cast<char*>("3. Exit"));

        int x, y;
        while (!ismouseclick(WM_LBUTTONDOWN)) {
            delay(100);
        }
        getmouseclick(WM_LBUTTONDOWN, x, y);

        if (x >= 150 && x <= 350) {
            if (y >= 110 && y <= 150) {
                showRegistration();
            } else if (y >= 180 && y <= 220) {
                showLogin();
            } else if (y >= 250 && y <= 290) {
                break;
            }
        }
    }

    closegraph();
}

int main() {
    mainMenu();
    return 0;
}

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
    setcolor(WHITE);
    settextstyle(DEFAULT_FONT, HORIZ_DIR, 2);
    outtextxy(150, 30, const_cast<char*>("GRAPHICAL PASSWORD SYSTEM"));
    
    // Draw grid
    for (int i = 0; i < 6; i++) {
        line(100, 100 + i * 50, 350, 100 + i * 50); // Horizontal lines
        line(100 + i * 50, 100, 100 + i * 50, 350); // Vertical lines
    }
    
    // Draw numbers
    settextstyle(DEFAULT_FONT, HORIZ_DIR, 1);
    for (int i = 1; i <= 5; i++) {
        char num[2];
        sprintf(num, "%d", i);
        outtextxy(75, 115 + (i-1)*50, num); // Row numbers
        outtextxy(115 + (i-1)*50, 75, num); // Column numbers
    }
    
    // Draw selected points
    setfillstyle(SOLID_FILL, RED);
    for (const auto& point : selectedPoints) {
        int x = 125 + (point.second-1)*50;
        int y = 125 + (point.first-1)*50;
        fillellipse(x, y, 15, 15);
    }
    
    setcolor(YELLOW);
    outtextxy(100, 370, const_cast<char*>("Instructions:"));
    outtextxy(100, 390, const_cast<char*>("1. Click on grid points to select"));
    outtextxy(100, 410, const_cast<char*>("2. Press 'C' to clear selection"));
    outtextxy(100, 430, const_cast<char*>("3. Press ENTER when done (min 3 points)"));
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
                if (ch == 13 && pattern.size() >= 3) return pattern; // Enter
                if (ch == 'c' || ch == 'C') {
                    pattern.clear();
                    break;
                }
            }
            delay(100);
        }
        
        getmouseclick(WM_LBUTTONDOWN, x, y);
        
        // Check if click was inside grid
        if (x >= 100 && x <= 350 && y >= 100 && y <= 350) {
            int col = (x - 100) / 50 + 1;
            int row = (y - 100) / 50 + 1;
            
            // Check if point already selected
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
            if (ch == 13) break; // Enter
            if (ch == 8 && i > 0) { // Backspace
                i--;
                username[i] = '\0';
                rectangle(100, 120, 400, 150);
                outtextxy(105, 125, username);
            }
            else if (i < 49) {
                username[i] = ch;
                i++;
                username[i] = '\0';
                outtextxy(105, 125, username);
            }
        }
    }
    
    User newUser;
    newUser.username = username;
    newUser.pattern = getPattern();
    
    if (registerUser(newUser)) {
        cleardevice();
        outtextxy(150, 200, const_cast<char*>("REGISTRATION SUCCESSFUL!"));
        getch();
    } else {
        cleardevice();
        outtextxy(150, 200, const_cast<char*>("REGISTRATION FAILED!"));
        getch();
    }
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
            if (ch == 13) break; // Enter
            if (ch == 8 && i > 0) { // Backspace
                i--;
                username[i] = '\0';
                rectangle(100, 120, 400, 150);
                outtextxy(105, 125, username);
            }
            else if (i < 49) {
                username[i] = ch;
                i++;
                username[i] = '\0';
                outtextxy(105, 125, username);
            }
        }
    }
    
    User inputUser;
    inputUser.username = username;
    inputUser.pattern = getPattern();
    
    if (authenticate(inputUser)) {
        cleardevice();
        setcolor(GREEN);
        outtextxy(150, 200, const_cast<char*>("LOGIN SUCCESSFUL!"));
        getch();
    } else {
        cleardevice();
        setcolor(RED);
        outtextxy(150, 200, const_cast<char*>("LOGIN FAILED!"));
        getch();
    }
}

void mainMenu() {
    int gd = DETECT, gm;
    initgraph(&gd, &gm, "");
    
    while (true) {
        cleardevice();
        setcolor(WHITE);
        settextstyle(DEFAULT_FONT, HORIZ_DIR, 2);
        outtextxy(150, 50, const_cast<char*>("MAIN MENU"));
        
        rectangle(150, 100, 350, 150);
        outtextxy(200, 120, const_cast<char*>("1. Register"));
        
        rectangle(150, 170, 350, 220);
        outtextxy(220, 190, const_cast<char*>("2. Login"));
        
        rectangle(150, 240, 350, 290);
        outtextxy(220, 260, const_cast<char*>("3. Exit"));
        
        int x, y;
        while (!ismouseclick(WM_LBUTTONDOWN)) {
            delay(100);
        }
        getmouseclick(WM_LBUTTONDOWN, x, y);
        
        if (x >= 150 && x <= 350) {
            if (y >= 100 && y <= 150) {
                showRegistration();
            }
            else if (y >= 170 && y <= 220) {
                showLogin();
            }
            else if (y >= 240 && y <= 290) {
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
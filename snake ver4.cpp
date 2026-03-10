#include <graphics.h>
#include <conio.h>
#include <stdio.h>

#define SCREEN_WIDTH 1000
#define SCREEN_HEIGHT 600

#define TILE_SIZE 30
#define ROWS 15
#define COLS 20

// ================= MENU =================
void drawMenu() {
    cleardevice();

    setbkcolor(BLACK);
    cleardevice();

    // Tiêu d? game
    setcolor(GREEN);
    settextstyle(DEFAULT_FONT, HORIZ_DIR, 4);
    outtextxy(SCREEN_WIDTH/2 - 200, 200, "SNAKE VUOT AI");

    // Dòng Press Enter
    settextstyle(DEFAULT_FONT, HORIZ_DIR, 2);
    setcolor(WHITE);
    outtextxy(SCREEN_WIDTH/2 - 150, 300, "Press ENTER to Play");

    // Setting
    outtextxy(SCREEN_WIDTH/2 - 50, 350, "Setting");

    // V? khung trang trí
    setcolor(WHITE);
    rectangle(250, 150, 750, 450);
}

// ================= MAP =================
void drawMap() {
    cleardevice();

    // Map mô ph?ng d?ng Apple Worm (ch? d?a hình kh?i vuông)
    int map[ROWS][COLS] = {
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,1,1,1,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,1,1,1,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,1,1,1,0,0,0,0,0,0,0,0,1,1,1,0,0,0},
        {0,0,0,1,1,1,0,0,0,0,0,0,0,0,1,1,1,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,1,1,1,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2},
        {2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2},
        {2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2},
        {2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2},
        {2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2}
    };

    int startX = 200; 
    int startY = 50;

    for(int i = 0; i < ROWS; i++) {
        for(int j = 0; j < COLS; j++) {

            int x1 = startX + j * TILE_SIZE;
            int y1 = startY + i * TILE_SIZE;
            int x2 = x1 + TILE_SIZE;
            int y2 = y1 + TILE_SIZE;

            if(map[i][j] == 1) {
                setfillstyle(SOLID_FILL, LIGHTGRAY);
                bar(x1, y1, x2, y2);
                rectangle(x1, y1, x2, y2);
            }
            else if(map[i][j] == 2) {
                setfillstyle(SOLID_FILL, GREEN);
                bar(x1, y1, x2, y2);
                rectangle(x1, y1, x2, y2);
            }
        }
    }
}

// ================= MAIN =================
int main() {
    initwindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Snake Vuot Ai");

    drawMenu();

    while(1) {
        if(kbhit()) {
            char ch = getch();
            if(ch == 13) { // ENTER
                drawMap();
                break;
            }
        }
    }

    getch();
    closegraph();
    return 0;
}

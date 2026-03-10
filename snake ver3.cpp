#include <graphics.h>
#include <conio.h>
#include <stdio.h>
#include <math.h>
#define SCREEN_WIDTH 1000
#define SCREEN_HEIGHT 600

#define TILE_SIZE 30
#define ROWS 15
#define COLS 20

void drawMenu() {
    cleardevice();

    setbkcolor(BLACK);
    cleardevice();

    // Title game
    setcolor(GREEN);
    settextstyle(DEFAULT_FONT, HORIZ_DIR, 4);
    outtextxy(SCREEN_WIDTH/2 - 200, 200, "SNAKE VUOT AI");

    // Dòng Press Enter
    settextstyle(DEFAULT_FONT, HORIZ_DIR, 2);
    setcolor(WHITE);
    outtextxy(SCREEN_WIDTH/2 - 150, 300, "Press ENTER to Play");

    // Setting
    outtextxy(SCREEN_WIDTH/2 - 50, 350, "Setting");

    setcolor(WHITE);
    rectangle(250, 150, 750, 450);
}

 void drawFullJungleMap() {

    cleardevice();
	
    // 1. Nen GRADIENT Map
    for(int y = 0; y < SCREEN_HEIGHT; y++) {
        setcolor(GREEN + (y % 3));
        line(0, y, SCREEN_WIDTH, y);
    }

  
    // 2. DÂY LEO 
    setcolor(LIGHTGREEN);
    for(int x = 100; x < SCREEN_WIDTH; x += 200) {
        for(int y = 0; y < 150; y += 10) {
            circle(x + (y % 20), y, 4);
        }
    }

    // 3. Bui cay
    setfillstyle(SOLID_FILL, LIGHTGREEN);
    for(int i = 0; i < SCREEN_WIDTH; i += 120) {
        fillellipse(i, SCREEN_HEIGHT - 40, 50, 25);
        fillellipse(i+30, SCREEN_HEIGHT - 30, 50, 25);
    }


    // 4. VE MAP
    int map[ROWS][COLS] = {
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,1,1,1,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,1,1,1,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,2,2,2,0,0,0,0,0,0,0,0,2,2,2,0,0,0},
        {0,0,0,2,2,2,0,0,0,0,0,0,0,0,2,2,2,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,1,1,1,0,0,0,0,0,1,1,1,0,0,0,0,0,0,0},
        {0,0,1,1,1,0,0,0,0,0,1,1,1,0,0,0,0,0,0,0},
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
                // ÐÁ
                setfillstyle(SOLID_FILL, LIGHTGRAY);
                bar(x1, y1, x2, y2);

                // RÊU TRÊN ÐINH
                setfillstyle(SOLID_FILL, GREEN);
                bar(x1, y1, x2, y1 + 6);

                // VIEN 3D
                setcolor(WHITE);
                line(x1,y1,x2,y1);
                line(x1,y1,x1,y2);

                setcolor(DARKGRAY);
                line(x2,y1,x2,y2);
                line(x1,y2,x2,y2);
            }

            if(map[i][j] == 2) {
                setfillstyle(SOLID_FILL, GREEN);
                bar(x1, y1, x2, y2);
            }
        }
    }
    
    // 5. NÚT SETTING
    int sx = 50, sy = 50;

    setfillstyle(SOLID_FILL, BROWN);
    bar(sx, sy, sx+60, sy+60);
    rectangle(sx, sy, sx+60, sy+60);

    setcolor(WHITE);
    circle(sx+30, sy+30, 12);

    for(int i = 0; i < 360; i += 45) {
        int x = sx+30 + (int)18*cos(i*3.14/180);
        int y = sy+30 + (int)18*sin(i*3.14/180);
        line(sx+30, sy+30, x, y);
    }


    // 6. NÚT RESET
    int rx = 120, ry = 50;

    setfillstyle(SOLID_FILL, BROWN);
    bar(rx, ry, rx+60, ry+60);
    rectangle(rx, ry, rx+60, ry+60);

    setcolor(YELLOW);
    arc(rx+30, ry+30, 45, 315, 15);
    line(rx+40, ry+15, rx+50, ry+10);
    
    // 7. BlackHole
    int hx = startX + 15*TILE_SIZE + TILE_SIZE/2;
    int hy = startY + 8*TILE_SIZE + TILE_SIZE/2;

    setcolor(BLUE);
    circle(hx, hy, 20);
    setfillstyle(SOLID_FILL, BLACK);
    floodfill(hx, hy, BLUE);
}
int main() {
    initwindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Snake Vuot Ai");

    drawMenu();

    while(1) {
        if(kbhit()) {
            char ch = getch();
            if(ch == 13) { // ENTER
                drawFullJungleMap();
                break;
            }
        }
    }

    getch();
    closegraph();
    return 0;
}

// ============================================================
//  SNAKE VUOT AI - Prototype UI (graphics.h / WinBGIm)
//  Compile: g++ main.cpp -o game -lbgi -lgdi32 -lcomdlg32
//           -luuid -loleaut32 -lole32
//  Or use   Code::Blocks + WinBGIm configured project
// ============================================================

#include <graphics.h>
#include <conio.h>
#include <windows.h>
#include <cmath>
#include <cstring>
#include <cstdio>

// ---------------------------------------------
//  SCREEN & GRID CONSTANTS
// ---------------------------------------------
#define SCREEN_WIDTH  1000
#define SCREEN_HEIGHT 600

#define TILE_SIZE 30
#define ROWS      15
#define COLS      20

// Map offsets so the grid is centred on screen
#define MAP_OFFSET_X ((SCREEN_WIDTH  - COLS * TILE_SIZE) / 2)
#define MAP_OFFSET_Y ((SCREEN_HEIGHT - ROWS * TILE_SIZE) / 2 + 20)

// ---------------------------------------------
//  GAME STATE
// ---------------------------------------------
enum GameState {
    MENU,
    GUIDE,
    MAP_SELECT,
    PLAYING,
    SETTING_POPUP
};

GameState currentState  = MENU;
GameState stateBeforePopup = PLAYING; // which state to resume after popup closes
int       selectedLevel = 1;

// ---------------------------------------------
//  TILE MAP  (0=empty, 1=stone, 2=grass-deco)
// ---------------------------------------------
int map[ROWS][COLS] = {
    {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},
    {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
    {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
    {1,0,0,1,1,0,0,0,0,0,0,0,0,1,1,0,0,0,0,1},
    {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
    {1,0,0,0,0,0,1,0,0,0,0,0,1,0,0,0,0,0,0,1},
    {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
    {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
    {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
    {1,0,0,0,1,0,0,0,0,0,0,0,0,0,1,0,0,0,0,1},
    {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
    {1,0,0,0,0,0,1,0,0,0,0,0,1,0,0,0,0,0,0,1},
    {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
    {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
    {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1}
};

// Snake body tiles (col, row)
struct Point { int x, y; };
Point snakeBody[] = {
    {3,7},{4,7},{5,7},{6,7},{7,7}   // head … tail
};
int snakeLen = 5;

// Apple positions (col, row)
Point apples[] = { {10,4}, {15,8}, {7,11} };
int appleCount = 3;

// Black hole position (col, row)
Point blackHole = {16, 5};

// ---------------------------------------------
//  HELPER: draw a filled rounded rectangle
// ---------------------------------------------
void drawRoundRect(int x1, int y1, int x2, int y2, int r, int fillCol, int borderCol)
{
    setfillstyle(SOLID_FILL, fillCol);
    setcolor(borderCol);
    // Filled body
    bar(x1 + r, y1, x2 - r, y2);
    bar(x1, y1 + r, x2, y2 - r);
    // Corners
    fillellipse(x1 + r, y1 + r, r, r);
    fillellipse(x2 - r, y1 + r, r, r);
    fillellipse(x1 + r, y2 - r, r, r);
    fillellipse(x2 - r, y2 - r, r, r);
    // Border (approx)
    rectangle(x1 + r, y1, x2 - r, y2);
    rectangle(x1, y1 + r, x2, y2 - r);
}

// ---------------------------------------------
//  HELPER: centred text
// ---------------------------------------------
void drawCentredText(int cx, int y, const char* txt)
{
    int tw = textwidth((char*)txt);
    outtextxy(cx - tw / 2, y, (char*)txt);
}

// ---------------------------------------------
//  HELPER: is point inside rectangle?
// ---------------------------------------------
bool inRect(int mx, int my, int x1, int y1, int x2, int y2)
{
    return mx >= x1 && mx <= x2 && my >= y1 && my <= y2;
}

// ---------------------------------------------
//  DRAW MENU
// ---------------------------------------------
void drawMenu()
{
    // Dark background
    setbkcolor(BLACK);
    setfillstyle(SOLID_FILL, BLACK);
    bar(0, 0, SCREEN_WIDTH - 1, SCREEN_HEIGHT - 1);

    // -- Decorative dots (stars) ------------------
    setcolor(WHITE);
    srand(42);
    for (int i = 0; i < 120; i++) {
        int sx = rand() % SCREEN_WIDTH;
        int sy = rand() % SCREEN_HEIGHT;
        putpixel(sx, sy, WHITE);
        putpixel(sx + 1, sy, WHITE);
    }

    // -- Title "SNAKE VUOT AI" --------------------
    settextstyle(BOLD_FONT, HORIZ_DIR, 5);
    setcolor(GREEN);
    drawCentredText(SCREEN_WIDTH / 2, 120, "SNAKE VUOT AI");

    // Shadow effect
    setcolor(DARKGRAY);
    settextstyle(BOLD_FONT, HORIZ_DIR, 5);
    drawCentredText(SCREEN_WIDTH / 2 + 3, 123, "SNAKE VUOT AI");
    setcolor(GREEN);
    drawCentredText(SCREEN_WIDTH / 2, 120, "SNAKE VUOT AI");

    // -- Sub-title --------------------------------
    settextstyle(SANS_SERIF_FONT, HORIZ_DIR, 2);
    setcolor(LIGHTCYAN);
    drawCentredText(SCREEN_WIDTH / 2, 200, "~ A Jungle Adventure ~");

    // -- Menu items -------------------------------
    int cx = SCREEN_WIDTH / 2;

    // ENTER to Play
    setfillstyle(SOLID_FILL, DARKGRAY);
    setcolor(YELLOW);
    drawRoundRect(cx - 180, 260, cx + 180, 310, 12, DARKGRAY, YELLOW);
    settextstyle(BOLD_FONT, HORIZ_DIR, 3);
    setcolor(YELLOW);
    drawCentredText(cx, 272, "Press ENTER to Play");

    // Guide button
    setcolor(LIGHTGREEN);
    drawRoundRect(cx - 100, 335, cx + 100, 378, 10, DARKGRAY, LIGHTGREEN);
    settextstyle(BOLD_FONT, HORIZ_DIR, 2);
    setcolor(LIGHTGREEN);
    drawCentredText(cx, 347, "Guide");

    // Setting button
    setcolor(LIGHTBLUE);
    drawRoundRect(cx - 100, 400, cx + 100, 443, 10, DARKGRAY, LIGHTBLUE);
    settextstyle(BOLD_FONT, HORIZ_DIR, 2);
    setcolor(LIGHTBLUE);
    drawCentredText(cx, 412, "Setting");

    // -- Footer -----------------------------------
    settextstyle(DEFAULT_FONT, HORIZ_DIR, 1);
    setcolor(DARKGRAY);
    drawCentredText(SCREEN_WIDTH / 2, SCREEN_HEIGHT - 25, "Use mouse to click | ENTER to start");
}

// ---------------------------------------------
//  DRAW GUIDE
// ---------------------------------------------
void drawGuide()
{
    // Background
    setfillstyle(SOLID_FILL, BLACK);
    bar(0, 0, SCREEN_WIDTH - 1, SCREEN_HEIGHT - 1);

    // Panel
    int px1 = 150, py1 = 60, px2 = 850, py2 = 520;
    setfillstyle(SOLID_FILL, DARKGRAY);
    setcolor(LIGHTGREEN);
    bar(px1, py1, px2, py2);
    rectangle(px1, py1, px2, py2);
    // Inner border
    setcolor(GREEN);
    rectangle(px1 + 4, py1 + 4, px2 - 4, py2 - 4);

    // Title
    settextstyle(BOLD_FONT, HORIZ_DIR, 4);
    setcolor(YELLOW);
    drawCentredText((px1 + px2) / 2, py1 + 20, "HOW TO PLAY");

    // Divider
    setcolor(LIGHTGREEN);
    line(px1 + 20, py1 + 70, px2 - 20, py1 + 70);

    settextstyle(BOLD_FONT, HORIZ_DIR, 2);
    int lx = px1 + 60;
    int ly = py1 + 90;
    int gap = 32;

    setcolor(WHITE);  outtextxy(lx, ly, (char*)"Move snake:");          ly += gap;
    setcolor(CYAN);   outtextxy(lx + 30, ly, (char*)"W  -  Up");         ly += gap;
    setcolor(CYAN);   outtextxy(lx + 30, ly, (char*)"A  -  Left");       ly += gap;
    setcolor(CYAN);   outtextxy(lx + 30, ly, (char*)"S  -  Down");       ly += gap;
    setcolor(CYAN);   outtextxy(lx + 30, ly, (char*)"D  -  Right");      ly += gap + 10;

    setcolor(WHITE);  outtextxy(lx, ly, (char*)"Goal:");                 ly += gap;
    setcolor(LIGHTGRAY); outtextxy(lx + 30, ly, (char*)"Eat apples to grow and reach the exit."); ly += gap + 10;

    setcolor(WHITE);  outtextxy(lx, ly, (char*)"Items:");                ly += gap;

    // Apple icon + text
    setfillstyle(SOLID_FILL, RED);
    setcolor(RED);
    fillcircle(lx + 15, ly + 10, 10);
    setcolor(LIGHTGREEN);
    outtextxy(lx + 35, ly, (char*)"Apple     :  Increase snake length");
    ly += gap;

    // Blackhole icon + text
    setfillstyle(SOLID_FILL, BLACK);
    setcolor(CYAN);
    fillcircle(lx + 15, ly + 10, 10);
    circle(lx + 15, ly + 10, 10);
    setcolor(LIGHTGRAY);
    outtextxy(lx + 35, ly, (char*)"Black Hole:  Teleport");
    ly += gap;

    // Stone icon + text
    setfillstyle(SOLID_FILL, DARKGRAY);
    setcolor(LIGHTGRAY);
    bar(lx + 5, ly + 2, lx + 27, ly + 20);
    setcolor(LIGHTGRAY);
    outtextxy(lx + 35, ly, (char*)"Stone     :  Obstacle");

    // BACK button
    int bx1 = (px1 + px2) / 2 - 80, by1 = py2 - 58;
    int bx2 = (px1 + px2) / 2 + 80, by2 = py2 - 18;
    setfillstyle(SOLID_FILL, GREEN);
    setcolor(WHITE);
    bar(bx1, by1, bx2, by2);
    rectangle(bx1, by1, bx2, by2);
    settextstyle(BOLD_FONT, HORIZ_DIR, 2);
    setcolor(BLACK);
    drawCentredText((bx1 + bx2) / 2, by1 + 8, "BACK");
}

// ---------------------------------------------
//  DRAW MAP SELECT
// ---------------------------------------------
void drawMapSelect()
{
    setfillstyle(SOLID_FILL, BLACK);
    bar(0, 0, SCREEN_WIDTH - 1, SCREEN_HEIGHT - 1);

    // Title
    settextstyle(BOLD_FONT, HORIZ_DIR, 4);
    setcolor(YELLOW);
    drawCentredText(SCREEN_WIDTH / 2, 40, "SELECT LEVEL");

    const char* labels[4] = {"LEVEL 1","LEVEL 2","LEVEL 3","LEVEL 4"};
    int colors[4] = { LIGHTGREEN, LIGHTBLUE, YELLOW, LIGHTRED };

    // 2x2 grid
    int bw = 340, bh = 160;
    int gapX = 60, gapY = 40;
    int startX = (SCREEN_WIDTH  - (2 * bw + gapX)) / 2;
    int startY = 120;

    for (int i = 0; i < 4; i++) {
        int col = i % 2, row = i / 2;
        int x1 = startX + col * (bw + gapX);
        int y1 = startY + row * (bh + gapY);
        int x2 = x1 + bw, y2 = y1 + bh;

        // Card background
        setfillstyle(SOLID_FILL, DARKGRAY);
        bar(x1, y1, x2, y2);

        // Coloured border (double)
        setcolor(colors[i]);
        rectangle(x1, y1, x2, y2);
        setcolor(WHITE);
        rectangle(x1 + 4, y1 + 4, x2 - 4, y2 - 4);

        // Level number decoration
        settextstyle(BOLD_FONT, HORIZ_DIR, 5);
        setcolor(colors[i]);
        char numStr[3];
        sprintf(numStr, "%d", i + 1);
        drawCentredText((x1 + x2) / 2, y1 + 20, numStr);

        // Label
        settextstyle(BOLD_FONT, HORIZ_DIR, 2);
        setcolor(WHITE);
        drawCentredText((x1 + x2) / 2, y2 - 40, labels[i]);

        // Stars (difficulty)
        setcolor(YELLOW);
        int stars = i + 1;
        int sx = (x1 + x2) / 2 - (stars * 20) / 2;
        for (int s = 0; s < stars; s++) {
            outtextxy(sx + s * 20, y2 - 65, (char*)"*");
        }
    }

    // BACK button
    settextstyle(BOLD_FONT, HORIZ_DIR, 2);
    setcolor(WHITE);
    drawRoundRect(SCREEN_WIDTH / 2 - 80, SCREEN_HEIGHT - 60,
                  SCREEN_WIDTH / 2 + 80, SCREEN_HEIGHT - 20, 8, DARKGRAY, WHITE);
    setcolor(LIGHTGRAY);
    drawCentredText(SCREEN_WIDTH / 2, SCREEN_HEIGHT - 50, "BACK");
}

// ---------------------------------------------
//  DRAW JUNGLE BACKGROUND
// ---------------------------------------------
void drawJungleBackground()
{
    // Gradient sky (dark blue ? dark green)
    for (int y = 0; y < SCREEN_HEIGHT; y++) {
        int g = 20 + (y * 60) / SCREEN_HEIGHT;
        int b = 40 - (y * 30) / SCREEN_HEIGHT;
        setcolor(COLOR(0, g, b));
        line(0, y, SCREEN_WIDTH - 1, y);
    }

    // Hanging vines (circles down from top)
    for (int v = 0; v < 8; v++) {
        int vx = 60 + v * 120;
        setcolor(DARKGRAY);
        for (int vy = 0; vy < 180; vy += 14) {
            setcolor(COLOR(20, 80, 20));
            fillellipse(vx, vy, 4, 6);
        }
    }

    // Bottom bushes
    setcolor(GREEN);
    for (int b = 0; b < 18; b++) {
        int bx = 28 + b * 56;
        int by = SCREEN_HEIGHT - 25;
        setfillstyle(SOLID_FILL, DARKGREEN);
        fillellipse(bx,      by,      22, 14);
        fillellipse(bx - 18, by + 6,  16, 10);
        fillellipse(bx + 18, by + 6,  16, 10);
        setfillstyle(SOLID_FILL, GREEN);
        fillellipse(bx,      by - 8,  18, 12);
    }
}

// ---------------------------------------------
//  DRAW TILE MAP
// ---------------------------------------------
void drawMap(int /*level*/)
{
    for (int r = 0; r < ROWS; r++) {
        for (int c = 0; c < COLS; c++) {
            int x = MAP_OFFSET_X + c * TILE_SIZE;
            int y = MAP_OFFSET_Y + r * TILE_SIZE;

            if (map[r][c] == 1) {
                // Stone block with 3-D effect
                setfillstyle(SOLID_FILL, DARKGRAY);
                bar(x, y, x + TILE_SIZE - 1, y + TILE_SIZE - 1);

                // Light edge (top/left)
                setcolor(LIGHTGRAY);
                line(x, y, x + TILE_SIZE - 1, y);
                line(x, y, x, y + TILE_SIZE - 1);

                // Dark edge (bottom/right)
                setcolor(BLACK);
                line(x + TILE_SIZE - 1, y, x + TILE_SIZE - 1, y + TILE_SIZE - 1);
                line(x, y + TILE_SIZE - 1, x + TILE_SIZE - 1, y + TILE_SIZE - 1);

                // Moss on top row (not on border)
                if (r > 0 && map[r-1][c] == 0) {
                    setfillstyle(SOLID_FILL, GREEN);
                    bar(x + 2, y, x + TILE_SIZE - 2, y + 5);
                    setcolor(DARKGREEN);
                    for (int mx = x + 4; mx < x + TILE_SIZE - 4; mx += 6)
                        fillellipse(mx, y + 3, 3, 4);
                }
            } else {
                // Empty tile – subtle dark green grid
                setfillstyle(SOLID_FILL, COLOR(10, 40, 10));
                bar(x, y, x + TILE_SIZE - 1, y + TILE_SIZE - 1);
                setcolor(COLOR(15, 55, 15));
                rectangle(x, y, x + TILE_SIZE - 1, y + TILE_SIZE - 1);
            }
        }
    }
}

// ---------------------------------------------
//  DRAW APPLE
// ---------------------------------------------
void drawApple(int col, int row)
{
    int cx = MAP_OFFSET_X + col * TILE_SIZE + TILE_SIZE / 2;
    int cy = MAP_OFFSET_Y + row * TILE_SIZE + TILE_SIZE / 2 + 3;

    // Body
    setfillstyle(SOLID_FILL, RED);
    setcolor(DARKRED);
    fillcircle(cx, cy, 10);

    // Highlight
    setfillstyle(SOLID_FILL, WHITE);
    fillcircle(cx - 3, cy - 4, 3);

    // Stem
    setcolor(COLOR(100, 60, 0));
    setlinestyle(SOLID_LINE, 0, 2);
    line(cx + 1, cy - 10, cx + 4, cy - 16);
    setlinestyle(SOLID_LINE, 0, 1);

    // Leaf
    setfillstyle(SOLID_FILL, GREEN);
    setcolor(DARKGREEN);
    fillellipse(cx + 6, cy - 15, 6, 4);
}

// ---------------------------------------------
//  DRAW BLACK HOLE
// ---------------------------------------------
void drawBlackHole()
{
    int cx = MAP_OFFSET_X + blackHole.x * TILE_SIZE + TILE_SIZE / 2;
    int cy = MAP_OFFSET_Y + blackHole.y * TILE_SIZE + TILE_SIZE / 2;

    // Outer glow rings
    for (int r = 14; r >= 8; r--) {
        int g = 255 - r * 15;
        setcolor(COLOR(0, g, g));
        circle(cx, cy, r);
    }
    // Black centre
    setfillstyle(SOLID_FILL, BLACK);
    fillcircle(cx, cy, 7);

    // Swirl lines
    setcolor(CYAN);
    for (int a = 0; a < 360; a += 60) {
        double rad = a * 3.14159 / 180.0;
        int x2 = cx + (int)(12 * cos(rad));
        int y2 = cy + (int)(6  * sin(rad));
        line(cx, cy, x2, y2);
    }
}

// ---------------------------------------------
//  DRAW SNAKE
// ---------------------------------------------
void drawSnake()
{
    for (int i = snakeLen - 1; i >= 0; i--) {
        int cx = MAP_OFFSET_X + snakeBody[i].x * TILE_SIZE + TILE_SIZE / 2;
        int cy = MAP_OFFSET_Y + snakeBody[i].y * TILE_SIZE + TILE_SIZE / 2;

        if (i == 0) {
            // Head – brighter, larger
            setfillstyle(SOLID_FILL, GREEN);
            setcolor(DARKGREEN);
            fillcircle(cx, cy, 13);

            // Eyes
            setfillstyle(SOLID_FILL, WHITE);
            fillcircle(cx + 5, cy - 5, 3);
            fillcircle(cx - 5, cy - 5, 3);
            setfillstyle(SOLID_FILL, BLACK);
            fillcircle(cx + 6, cy - 5, 1);
            fillcircle(cx - 4, cy - 5, 1);

            // Tongue
            setcolor(RED);
            line(cx, cy + 10, cx, cy + 16);
            line(cx, cy + 16, cx - 3, cy + 20);
            line(cx, cy + 16, cx + 3, cy + 20);

        } else if (i == snakeLen - 1) {
            // Tail – smaller
            setfillstyle(SOLID_FILL, LIGHTGREEN);
            setcolor(GREEN);
            fillcircle(cx, cy, 7);
        } else {
            // Body
            int shade = 180 - i * 8;
            if (shade < 80) shade = 80;
            setfillstyle(SOLID_FILL, COLOR(0, shade, 0));
            setcolor(DARKGREEN);
            fillcircle(cx, cy, 11);

            // Scale pattern
            setcolor(COLOR(0, shade + 40 < 255 ? shade + 40 : 255, 0));
            arc(cx, cy, 0, 180, 8);
        }
    }
}

// ---------------------------------------------
//  DRAW TIMER
// ---------------------------------------------
void drawTimer()
{
    // Background pill
    setfillstyle(SOLID_FILL, COLOR(20, 20, 20));
    setcolor(YELLOW);
    bar(MAP_OFFSET_X + 5, MAP_OFFSET_Y - 35, MAP_OFFSET_X + 145, MAP_OFFSET_Y - 8);
    rectangle(MAP_OFFSET_X + 5, MAP_OFFSET_Y - 35, MAP_OFFSET_X + 145, MAP_OFFSET_Y - 8);

    settextstyle(BOLD_FONT, HORIZ_DIR, 2);
    setcolor(YELLOW);
    outtextxy(MAP_OFFSET_X + 12, MAP_OFFSET_Y - 30, (char*)"TIME: 0:00");
}

// ---------------------------------------------
//  DRAW SETTING (GEAR) BUTTON  – top-left
// ---------------------------------------------
void drawSettingButton()
{
    int cx = 30, cy = 30;
    int outerR = 16, innerR = 8;
    int teeth = 8;

    // Outer gear teeth
    setcolor(WHITE);
    setfillstyle(SOLID_FILL, LIGHTGRAY);
    for (int i = 0; i < teeth; i++) {
        double a1 = i * 2 * 3.14159 / teeth - 0.2;
        double a2 = a1 + 0.4;
        int x1 = cx + (int)(outerR * cos(a1));
        int y1 = cy + (int)(outerR * sin(a1));
        int x2 = cx + (int)((outerR + 5) * cos((a1 + a2) / 2));
        int y2 = cy + (int)((outerR + 5) * sin((a1 + a2) / 2));
        int x3 = cx + (int)(outerR * cos(a2));
        int y3 = cy + (int)(outerR * sin(a2));
        line(x1, y1, x2, y2);
        line(x2, y2, x3, y3);
    }
    // Outer circle
    setfillstyle(SOLID_FILL, LIGHTGRAY);
    fillcircle(cx, cy, outerR);
    setcolor(DARKGRAY);
    circle(cx, cy, outerR);

    // Inner circle (hole)
    setfillstyle(SOLID_FILL, DARKGRAY);
    fillcircle(cx, cy, innerR);
    setcolor(WHITE);
    circle(cx, cy, innerR);
}

// ---------------------------------------------
//  DRAW RESTART BUTTON  – top-left (below gear)
// ---------------------------------------------
void drawRestartButton()
{
    int cx = 30, cy = 70;
    int r = 14;

    // Circular arrow (arc + arrowhead)
    setcolor(YELLOW);
    setlinestyle(SOLID_LINE, 0, 2);
    arc(cx, cy, 20, 340, r);   // almost full circle
    setlinestyle(SOLID_LINE, 0, 1);

    // Arrowhead at end of arc (~20 degrees)
    double aRad = 20 * 3.14159 / 180.0;
    int ax = cx + (int)(r * cos(aRad));
    int ay = cy - (int)(r * sin(aRad));
    setfillstyle(SOLID_FILL, YELLOW);
    setcolor(YELLOW);
    // Simple triangle arrow
    int pts[8] = {
        ax - 5, ay - 2,
        ax + 5, ay - 5,
        ax + 2, ay + 5,
        ax - 5, ay - 2
    };
    fillpoly(4, pts);
}

// ---------------------------------------------
//  DRAW SETTING POPUP
// ---------------------------------------------
void drawSettingPopup()
{
    // Semi-transparent overlay (simulate with dark bars)
    setfillstyle(SOLID_FILL, BLACK);
    setcolor(BLACK);
    // Dark overlay stripes
    for (int y = 0; y < SCREEN_HEIGHT; y += 2)
        line(0, y, SCREEN_WIDTH - 1, y);

    // Panel
    int px1 = 300, py1 = 160, px2 = 700, py2 = 440;
    setfillstyle(SOLID_FILL, COLOR(30, 30, 30));
    setcolor(LIGHTGREEN);
    bar(px1, py1, px2, py2);
    rectangle(px1, py1, px2, py2);
    setcolor(GREEN);
    rectangle(px1 + 5, py1 + 5, px2 - 5, py2 - 5);

    // Title
    settextstyle(BOLD_FONT, HORIZ_DIR, 3);
    setcolor(YELLOW);
    drawCentredText((px1 + px2) / 2, py1 + 20, "SETTINGS");

    setcolor(LIGHTGRAY);
    line(px1 + 20, py1 + 65, px2 - 20, py1 + 65);

    // Buttons
    int cx = (px1 + px2) / 2;
    struct BtnInfo { const char* label; int color; int y; };
    BtnInfo btns[3] = {
        {"Continue",           LIGHTGREEN, py1 + 90},
        {"Back to Map Select", LIGHTBLUE,  py1 + 170},
        {"Exit Game",          LIGHTRED,   py1 + 250}
    };

    for (int i = 0; i < 3; i++) {
        int bx1 = cx - 130, by1 = btns[i].y;
        int bx2 = cx + 130, by2 = by1 + 50;
        setfillstyle(SOLID_FILL, DARKGRAY);
        setcolor(btns[i].color);
        bar(bx1, by1, bx2, by2);
        rectangle(bx1, by1, bx2, by2);
        settextstyle(BOLD_FONT, HORIZ_DIR, 2);
        setcolor(btns[i].color);
        drawCentredText(cx, by1 + 14, btns[i].label);
    }
}

// ---------------------------------------------
//  DRAW FULL GAMEPLAY SCREEN
// ---------------------------------------------
void drawPlaying()
{
    drawJungleBackground();
    drawMap(selectedLevel);

    // Draw apples
    for (int i = 0; i < appleCount; i++)
        drawApple(apples[i].x, apples[i].y);

    drawBlackHole();
    drawSnake();
    drawTimer();
    drawSettingButton();
    drawRestartButton();

    // Level label (top-right)
    char lvlStr[20];
    sprintf(lvlStr, "LV %d", selectedLevel);
    settextstyle(BOLD_FONT, HORIZ_DIR, 2);
    setcolor(WHITE);
    int tw = textwidth(lvlStr);
    int rx = MAP_OFFSET_X + COLS * TILE_SIZE - tw;
    outtextxy(rx, MAP_OFFSET_Y - 30, lvlStr);

    // Score placeholder
    settextstyle(BOLD_FONT, HORIZ_DIR, 2);
    setcolor(CYAN);
    outtextxy(MAP_OFFSET_X + 170, MAP_OFFSET_Y - 30, (char*)"SCORE: 0");
}

// ---------------------------------------------
//  HANDLE MOUSE CLICKS
// ---------------------------------------------
void handleMouse()
{
    if (!ismouseclick(WM_LBUTTONDOWN)) return;
    int mx, my;
    getmouseclick(WM_LBUTTONDOWN, mx, my);

    int cx = SCREEN_WIDTH / 2;

    // -- MENU ----------------------------------
    if (currentState == MENU) {
        // ENTER-to-Play button
        if (inRect(mx, my, cx - 180, 260, cx + 180, 310)) {
            currentState = MAP_SELECT;
        }
        // Guide button
        if (inRect(mx, my, cx - 100, 335, cx + 100, 378)) {
            currentState = GUIDE;
        }
        // Setting button (popup while in menu – just open map select for now)
        if (inRect(mx, my, cx - 100, 400, cx + 100, 443)) {
            stateBeforePopup = MENU;
            currentState = SETTING_POPUP;
        }
    }

    // -- GUIDE ---------------------------------
    else if (currentState == GUIDE) {
        int px1 = 150, py2 = 520;
        int bx1 = (px1 + 850) / 2 - 80, by1 = py2 - 58;
        int bx2 = (px1 + 850) / 2 + 80, by2 = py2 - 18;
        if (inRect(mx, my, bx1, by1, bx2, by2)) {
            currentState = MENU;
        }
    }

    // -- MAP SELECT ----------------------------
    else if (currentState == MAP_SELECT) {
        int bw = 340, bh = 160, gapX = 60, gapY = 40;
        int startX = (SCREEN_WIDTH  - (2 * bw + gapX)) / 2;
        int startY = 120;

        for (int i = 0; i < 4; i++) {
            int col = i % 2, row = i / 2;
            int x1 = startX + col * (bw + gapX);
            int y1 = startY + row * (bh + gapY);
            if (inRect(mx, my, x1, y1, x1 + bw, y1 + bh)) {
                selectedLevel = i + 1;
                currentState  = PLAYING;
                return;
            }
        }
        // BACK button
        if (inRect(mx, my, cx - 80, SCREEN_HEIGHT - 60, cx + 80, SCREEN_HEIGHT - 20)) {
            currentState = MENU;
        }
    }

    // -- PLAYING -------------------------------
    else if (currentState == PLAYING) {
        // Setting gear (top-left, ~55x55 area)
        if (inRect(mx, my, 5, 5, 55, 55)) {
            stateBeforePopup = PLAYING;
            currentState = SETTING_POPUP;
        }
        // Restart button (~5,55 to 55,100)
        if (inRect(mx, my, 5, 55, 55, 100)) {
            // Reload map – already drawn, nothing to reset in prototype
        }
    }

    // -- SETTING POPUP -------------------------
    else if (currentState == SETTING_POPUP) {
        int pcx = SCREEN_WIDTH / 2;
        int py1 = 160;

        // Continue  (py1+90 to py1+140)
        if (inRect(mx, my, pcx - 130, py1 + 90,  pcx + 130, py1 + 140)) {
            currentState = stateBeforePopup;
        }
        // Back to Map Select  (py1+170 to py1+220)
        if (inRect(mx, my, pcx - 130, py1 + 170, pcx + 130, py1 + 220)) {
            currentState = MAP_SELECT;
        }
        // Exit Game  (py1+250 to py1+300)
        if (inRect(mx, my, pcx - 130, py1 + 250, pcx + 130, py1 + 300)) {
            closegraph();
            exit(0);
        }
    }
}

// ---------------------------------------------
//  HANDLE KEYBOARD
// ---------------------------------------------
void handleKeyboard()
{
    if (!kbhit()) return;
    int key = getch();

    if (key == 13) { // ENTER
        if (currentState == MENU)
            currentState = MAP_SELECT;
    }
    if (key == 27) { // ESC
        if (currentState == PLAYING) {
            stateBeforePopup = PLAYING;
            currentState = SETTING_POPUP;
        } else if (currentState == SETTING_POPUP) {
            currentState = stateBeforePopup;
        } else if (currentState == GUIDE || currentState == MAP_SELECT) {
            currentState = MENU;
        }
    }
}

// ---------------------------------------------
//  MAIN
// ---------------------------------------------
int main()
{
    // Initialise graphics window
    int gd = DETECT, gm;
    initwindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Snake Vuot Ai", 0, 0, false, true);

    // Enable mouse
    clearmouseclick(WM_LBUTTONDOWN);

    int page = 0; // active draw page (double buffer)

    // -- MAIN LOOP -----------------------------
    while (true)
    {
        // Draw to back buffer
        setactivepage(page);
        cleardevice();

        // Render current state
        switch (currentState) {
            case MENU:           drawMenu();        break;
            case GUIDE:          drawGuide();       break;
            case MAP_SELECT:     drawMapSelect();   break;
            case PLAYING:        drawPlaying();     break;
            case SETTING_POPUP:
                // Draw game underneath, then popup on top
                drawPlaying();
                drawSettingPopup();
                break;
        }

        // Flip pages (show what we just drew)
        setvisualpage(page);
        page = 1 - page;  // toggle 0/1

        // Input
        handleMouse();
        handleKeyboard();

        // ~60 FPS
        delay(16);
    }

    closegraph();
    return 0;
}

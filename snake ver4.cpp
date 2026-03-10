#include <graphics.h>
#include <conio.h>
#include <math.h>
#include <stdio.h>

#define SCREEN_WIDTH 1000
#define SCREEN_HEIGHT 600

#define TILE_SIZE 30
#define ROWS 15
#define COLS 20

//------------------------------------
// STATE MACHINE
//------------------------------------

enum GameState
{
    MENU,
    GUIDE,
    MAP_SELECTION,
    LEVEL_1,
    LEVEL_2,
    LEVEL_3,
    LEVEL_4,
    SETTING_OVERLAY
};

GameState currentState = MENU;
GameState previousState = MENU;

//------------------------------------
// UI STRUCT
//------------------------------------

struct Button
{
    int x1,y1,x2,y2;
};

//------------------------------------
// BUTTONS
//------------------------------------

Button btnPlay = {400,250,600,310};
Button btnGuide = {400,330,600,390};
Button btnExit = {400,410,600,470};

Button btnBack = {40,520,150,570};

Button map1 = {250,180,380,310};
Button map2 = {420,180,550,310};
Button map3 = {250,340,380,470};
Button map4 = {420,340,550,470};

Button btnRestart = {880,20,980,60};
Button btnSetting = {20,20,60,60};

Button btnContinue = {420,240,580,290};
Button btnMapSelect = {420,310,580,360};
Button btnExitGame = {420,380,580,430};

//------------------------------------
// CLICK CHECK
//------------------------------------

bool isInside(Button b,int x,int y)
{
    return (x>=b.x1 && x<=b.x2 && y>=b.y1 && y<=b.y2);
}

//------------------------------------
// JUNGLE BACKGROUND
//------------------------------------

void drawJungleBackground()
{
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
}

//------------------------------------
// MAP DRAW
//------------------------------------

void drawMap() {
    int map[ROWS][COLS] = {
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,1,1,1,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,2,2,2,0,0,0,0,0,0,0,0,2,2,2,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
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
}

//------------------------------------
// SNAKE DRAW
//------------------------------------

void drawSnake()
{
    int sx=200+5*TILE_SIZE;
    int sy=80+6*TILE_SIZE+5;
	int margin=6; 
	 int bodySize = TILE_SIZE - 2*margin;
    for(int i=0;i<5;i++)
    {
        int x = sx - i*bodySize;
        if(i==0)
            setfillstyle(SOLID_FILL,GREEN);
        else
            setfillstyle(SOLID_FILL,LIGHTGREEN);
        bar(x+margin,sy+margin,x+TILE_SIZE-margin,sy+TILE_SIZE-margin);
        if(i==0)
        {
            setfillstyle(SOLID_FILL,WHITE);
            fillellipse(x+8,sy+10,3,3);
            fillellipse(x+22,sy+10,3,3);
        }
    }
}

//------------------------------------
// APPLE
//------------------------------------

void drawApple()
{
    int ax=200+10*TILE_SIZE;
    int ay=80+6*TILE_SIZE;

    setfillstyle(SOLID_FILL,RED);
    fillellipse(ax+15,ay+15,10,10);

    setcolor(GREEN);
    line(ax+15,ay+5,ax+15,ay-3);
}
// 7. BlackHole
void drawBlackHole(){
    int hx = 200 + 15*TILE_SIZE + TILE_SIZE/2;
    int hy = 80 + 3*TILE_SIZE + TILE_SIZE/2;
    setcolor(BLUE);
    circle(hx, hy, 10);
    setfillstyle(SOLID_FILL, BLACK);
    floodfill(hx, hy, BLUE);
}
//------------------------------------
// TIME BAR
//------------------------------------

void drawTime()
{
    setcolor(WHITE);
    settextstyle(DEFAULT_FONT,HORIZ_DIR,1);
    outtextxy(470,20,"TIME : 0:00");
}

//------------------------------------
// SETTING ICON
//------------------------------------

void drawSettingIcon()
{
    int cx=40;
    int cy=40;

    setcolor(WHITE);
    circle(cx,cy,15);

    for(int i=0;i<8;i++)
    {
        double a=i*3.14/4;
        line(cx+cos(a)*15,cy+sin(a)*15,
             cx+cos(a)*22,cy+sin(a)*22);
    }
}

//------------------------------------
// RESTART
//------------------------------------

void drawRestart()
{
    rectangle(btnRestart.x1,btnRestart.y1,btnRestart.x2,btnRestart.y2);
    outtextxy(895,35,"RESTART");
}

//------------------------------------
// MENU
//------------------------------------

void drawMenu()
{
    

    setcolor(WHITE);
    settextstyle(DEFAULT_FONT,HORIZ_DIR,5);
    outtextxy(310,120,"SNAKE VUOT AI");

    settextstyle(DEFAULT_FONT,HORIZ_DIR,2);

    rectangle(btnPlay.x1,btnPlay.y1,btnPlay.x2,btnPlay.y2);
    outtextxy(470,270,"PLAY");

    rectangle(btnGuide.x1,btnGuide.y1,btnGuide.x2,btnGuide.y2);
    outtextxy(460,350,"GUIDE");

    rectangle(btnExit.x1,btnExit.y1,btnExit.x2,btnExit.y2);
    outtextxy(470,430,"EXIT");
}

//------------------------------------
// GUIDE
//------------------------------------

void drawGuide()
{
    drawJungleBackground();

    setfillstyle(SOLID_FILL,COLOR(0,50,0));
    bar(250,120,750,460);

    setcolor(WHITE);
    rectangle(250,120,750,460);

    settextstyle(DEFAULT_FONT,HORIZ_DIR,3);
    outtextxy(380,140,"HUONG DAN");

    settextstyle(DEFAULT_FONT,HORIZ_DIR,2);

    outtextxy(300,200,"W : DI LEN");
    outtextxy(300,240,"A : SANG TRAI");
    outtextxy(300,280,"S : DI XUONG");
    outtextxy(300,320,"D : SANG PHAI");

    outtextxy(300,360,"TAO DO : DIEM");
    outtextxy(300,390,"TAO VANG : TOC DO");
    outtextxy(300,420,"TAO XANH : TIME");

    rectangle(btnBack.x1,btnBack.y1,btnBack.x2,btnBack.y2);
    outtextxy(65,540,"BACK");
}

//------------------------------------
// MAP PREVIEW
//------------------------------------

void drawPreview(Button b,int type)
{
    rectangle(b.x1,b.y1,b.x2,b.y2);

    int cx=(b.x1+b.x2)/2;
    int cy=(b.y1+b.y2)/2;

    setcolor(LIGHTGRAY);

    if(type==1)
        rectangle(cx-20,cy-20,cx+20,cy+20);

    if(type==2)
    {
        rectangle(cx-30,cy-10,cx+30,cy+10);
        rectangle(cx-10,cy-30,cx+10,cy+30);
    }

    if(type==3)
    {
        line(cx-30,cy,cx+30,cy);
        line(cx,cy-30,cx,cy+30);
    }

    if(type==4)
    {
        rectangle(cx-30,cy-30,cx+30,cy+30);
        rectangle(cx-20,cy-20,cx+20,cy+20);
    }
}

//------------------------------------
// MAP SELECT
//------------------------------------

void drawMapSelection()
{
    drawJungleBackground();

    settextstyle(DEFAULT_FONT,HORIZ_DIR,4);
    outtextxy(380,80,"SELECT MAP");

    settextstyle(DEFAULT_FONT,HORIZ_DIR,1);

    drawPreview(map1,1);
    outtextxy(275,160,"LEVEL 1");

    drawPreview(map2,2);
    outtextxy(445,160,"LEVEL 2");

    drawPreview(map3,3);
    outtextxy(275,320,"LEVEL 3");

    drawPreview(map4,4);
    outtextxy(445,320,"LEVEL 4");

    rectangle(btnBack.x1,btnBack.y1,btnBack.x2,btnBack.y2);
    outtextxy(65,540,"BACK");
}

//------------------------------------
// LEVEL DRAW
//------------------------------------

void drawLevel()
{
    drawJungleBackground();
    drawMap();
    drawSnake();
    drawApple();
    drawBlackHole();
    drawTime();
    drawSettingIcon();
    drawRestart();
}

//------------------------------------
// SETTING OVERLAY
//------------------------------------

void drawSettingOverlay()
{
    setfillstyle(SOLID_FILL,COLOR(0,0,0));
    bar(0,0,SCREEN_WIDTH,SCREEN_HEIGHT);

    setfillstyle(SOLID_FILL,COLOR(0,80,0));
    bar(350,200,650,450);

    setcolor(WHITE);
    rectangle(350,200,650,450);

    rectangle(btnContinue.x1,btnContinue.y1,btnContinue.x2,btnContinue.y2);
    outtextxy(450,260,"CONTINUE");

    rectangle(btnMapSelect.x1,btnMapSelect.y1,btnMapSelect.x2,btnMapSelect.y2);
    outtextxy(440,330,"MAP SELECT");

    rectangle(btnExitGame.x1,btnExitGame.y1,btnExitGame.x2,btnExitGame.y2);
    outtextxy(450,400,"EXIT GAME");
}

//------------------------------------
// MAIN
//------------------------------------

int main()
{
    initwindow(SCREEN_WIDTH,SCREEN_HEIGHT,"Snake Vuot Ai");

    int page=0;

    while(true)
    {
        setactivepage(page);
        cleardevice();

        //--------------------------------
        // DRAW STATE
        //--------------------------------

        if(currentState==MENU) drawMenu();
        if(currentState==GUIDE) drawGuide();
        if(currentState==MAP_SELECTION) drawMapSelection();

        if(currentState==LEVEL_1 ||
           currentState==LEVEL_2 ||
           currentState==LEVEL_3 ||
           currentState==LEVEL_4)
        {
            drawLevel();
        }

        if(currentState==SETTING_OVERLAY)
        {
            drawLevel();
            drawSettingOverlay();
        }

        //--------------------------------
        // MOUSE
        //--------------------------------

        if(ismouseclick(WM_LBUTTONDOWN))
        {
            int mx,my;
            getmouseclick(WM_LBUTTONDOWN,mx,my);

            if(currentState==MENU)
            {
                if(isInside(btnPlay,mx,my)) currentState=MAP_SELECTION;
                if(isInside(btnGuide,mx,my)) currentState=GUIDE;
                if(isInside(btnExit,mx,my)) break;
            }

            else if(currentState==GUIDE)
            {
                if(isInside(btnBack,mx,my)) currentState=MENU;
            }

            else if(currentState==MAP_SELECTION)
            {
                if(isInside(map1,mx,my)) currentState=LEVEL_1;
                if(isInside(map2,mx,my)) currentState=LEVEL_2;
                if(isInside(map3,mx,my)) currentState=LEVEL_3;
                if(isInside(map4,mx,my)) currentState=LEVEL_4;

                if(isInside(btnBack,mx,my)) currentState=MENU;
            }

            else if(currentState>=LEVEL_1 && currentState<=LEVEL_4)
            {
                if(isInside(btnSetting,mx,my))
                {
                    previousState=currentState;
                    currentState=SETTING_OVERLAY;
                }
            }

            else if(currentState==SETTING_OVERLAY)
            {
                if(isInside(btnContinue,mx,my))
                    currentState=previousState;

                if(isInside(btnMapSelect,mx,my))
                    currentState=MAP_SELECTION;

                if(isInside(btnExitGame,mx,my))
                    break;
            }
        }

        //--------------------------------
        setvisualpage(page);
        page=1-page;
    }

    closegraph();
    return 0;
}

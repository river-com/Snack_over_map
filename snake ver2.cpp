#include <graphics.h>
#include <conio.h>
#include <stdio.h>
#include <math.h>

#define SCREEN_WIDTH 1000
#define SCREEN_HEIGHT 600

#define TILE_SIZE 30
#define ROWS 15
#define COLS 20

// Map can gi?a
#define MAP_WIDTH (COLS*TILE_SIZE)
#define MAP_HEIGHT (ROWS*TILE_SIZE)

int mapOffsetX = (SCREEN_WIDTH - MAP_WIDTH)/2;
int mapOffsetY = (SCREEN_HEIGHT - MAP_HEIGHT)/2;

enum GameState{
    MENU,
    GUIDE,
    MAP_SELECT,
    PLAYING,
    SETTING_POPUP
};

GameState state = MENU;
GameState prevState = MENU;

int currentLevel = 1;

// Map d? li?u demo
int mapData[ROWS][COLS];


// ===================== UTILITY =====================
bool inside(int x,int y,int x1,int y1,int x2,int y2)
{
    return (x>=x1 && x<=x2 && y>=y1 && y<=y2);
}


// ===================== BACKGROUND =====================
void drawJungleBackground()
{
    for(int y=0;y<SCREEN_HEIGHT;y++)
    {
        int g = 80 + y/4;
        setcolor(COLOR(0,g,0));
        line(0,y,SCREEN_WIDTH,y);
    }

    // dây leo
    setcolor(DARKGRAY);
    for(int i=0;i<15;i++)
    {
        int x = 50 + i*60;
        for(int y=0;y<SCREEN_HEIGHT;y+=20)
        {
            circle(x,y,3);
        }
    }

    // b?i cây
    setcolor(GREEN);
    setfillstyle(SOLID_FILL,GREEN);

    for(int i=0;i<12;i++)
    {
        int x = i*90;
        fillellipse(x,SCREEN_HEIGHT-10,40,25);
    }
}


// ===================== MAP =====================
void drawMap(int level)
{
    // stone demo
    for(int r=0;r<ROWS;r++)
        for(int c=0;c<COLS;c++)
            mapData[r][c]=0;

    mapData[5][6]=1;
    mapData[5][7]=1;
    mapData[5][8]=1;
    mapData[8][12]=1;

    for(int r=0;r<ROWS;r++)
    {
        for(int c=0;c<COLS;c++)
        {
            int x = mapOffsetX + c*TILE_SIZE;
            int y = mapOffsetY + r*TILE_SIZE;

            if(mapData[r][c]==1)
            {
                setfillstyle(SOLID_FILL,DARKGRAY);
                bar(x,y,x+TILE_SIZE,y+TILE_SIZE);

                setcolor(GREEN);
                line(x,y,x+TILE_SIZE,y);
            }

            setcolor(DARKGRAY);
            rectangle(x,y,x+TILE_SIZE,y+TILE_SIZE);
        }
    }
}


// ===================== SNAKE =====================
void drawSnake()
{
    int startX = mapOffsetX + 4*TILE_SIZE;
    int startY = mapOffsetY + 4*TILE_SIZE;

    setfillstyle(SOLID_FILL,LIGHTGREEN);

    for(int i=0;i<4;i++)
    {
        fillellipse(startX - i*20,startY,10,10);
    }
}


// ===================== APPLE =====================
void drawApple(int x,int y)
{
    setfillstyle(SOLID_FILL,RED);
    fillellipse(x,y,8,8);

    setcolor(BROWN);
    line(x,y-8,x,y-12);

    setcolor(GREEN);
    fillellipse(x+4,y-12,4,2);
}


// ===================== BLACK HOLE =====================
void drawBlackHole(int x,int y)
{
    setcolor(CYAN);
    circle(x,y,15);

    setfillstyle(SOLID_FILL,BLACK);
    fillellipse(x,y,13,13);
}


// ===================== TIMER =====================
void drawTimer()
{
    setcolor(WHITE);
    settextstyle(DEFAULT_FONT,0,2);
    outtextxy(mapOffsetX,mapOffsetY-40,"TIME: 0:00");
}


// ===================== BUTTONS =====================
void drawSettingButton()
{
    int cx=30,cy=30;

    circle(cx,cy,10);

    for(int i=0;i<8;i++)
    {
        float a=i*3.14/4;
        int x1=cx+cos(a)*10;
        int y1=cy+sin(a)*10;
        int x2=cx+cos(a)*16;
        int y2=cy+sin(a)*16;

        line(x1,y1,x2,y2);
    }

    circle(cx,cy,4);
}

void drawRestartButton()
{
    int x=SCREEN_WIDTH-60;
    int y=30;

    circle(x,y,12);

    arc(x,y,30,300,12);

    line(x+5,y-10,x+12,y-12);
}


// ===================== MENU =====================
void drawMenu()
{
    settextstyle(DEFAULT_FONT,0,5);
    setcolor(GREEN);

    outtextxy(SCREEN_WIDTH/2-180,150,"SNAKE VUOT AI");

    settextstyle(DEFAULT_FONT,0,2);

    outtextxy(SCREEN_WIDTH/2-100,300,"Press ENTER to Play");

    rectangle(SCREEN_WIDTH/2-80,350,SCREEN_WIDTH/2+80,390);
    outtextxy(SCREEN_WIDTH/2-30,360,"Guide");

    rectangle(SCREEN_WIDTH/2-80,410,SCREEN_WIDTH/2+80,450);
    outtextxy(SCREEN_WIDTH/2-35,420,"Setting");
}


// ===================== GUIDE =====================
void drawGuide()
{
    setfillstyle(SOLID_FILL,DARKGRAY);
    bar(200,100,800,500);

    setcolor(WHITE);

    settextstyle(DEFAULT_FONT,0,3);
    outtextxy(420,120,"HOW TO PLAY");

    settextstyle(DEFAULT_FONT,0,2);

    outtextxy(250,200,"Move snake:");
    outtextxy(250,230,"W - Up");
    outtextxy(250,260,"A - Left");
    outtextxy(250,290,"S - Down");
    outtextxy(250,320,"D - Right");

    outtextxy(500,200,"Goal:");
    outtextxy(500,230,"Eat apples and reach exit");

    outtextxy(500,280,"Items:");
    outtextxy(500,310,"Apple : grow");
    outtextxy(500,340,"Black hole : teleport");
    outtextxy(500,370,"Stone : obstacle");

    rectangle(430,430,570,470);
    outtextxy(470,440,"BACK");
}


// ===================== MAP SELECT =====================
void drawMapSelect()
{
    settextstyle(DEFAULT_FONT,0,4);
    outtextxy(360,80,"SELECT MAP");

    int w=200,h=120;

    rectangle(200,200,200+w,200+h);
    outtextxy(250,240,"LEVEL 1");

    rectangle(600,200,600+w,200+h);
    outtextxy(650,240,"LEVEL 2");

    rectangle(200,380,200+w,380+h);
    outtextxy(250,420,"LEVEL 3");

    rectangle(600,380,600+w,380+h);
    outtextxy(650,420,"LEVEL 4");
}


// ===================== SETTING POPUP =====================
void drawSettingPopup()
{
    setfillstyle(SOLID_FILL,BLACK);
    bar(300,150,700,450);

    setcolor(WHITE);

    rectangle(300,150,700,450);

    settextstyle(DEFAULT_FONT,0,3);
    outtextxy(420,180,"SETTING");

    rectangle(380,250,620,290);
    outtextxy(450,260,"Continue");

    rectangle(380,310,620,350);
    outtextxy(410,320,"Back to Map");

    rectangle(380,370,620,410);
    outtextxy(450,380,"Exit");
}


// ===================== GAMEPLAY =====================
void drawGameplay()
{
    drawJungleBackground();

    drawMap(currentLevel);

    drawSnake();

    drawApple(mapOffsetX+5*TILE_SIZE,mapOffsetY+3*TILE_SIZE);
    drawApple(mapOffsetX+10*TILE_SIZE,mapOffsetY+7*TILE_SIZE);
    drawApple(mapOffsetX+14*TILE_SIZE,mapOffsetY+10*TILE_SIZE);

    drawBlackHole(mapOffsetX+15*TILE_SIZE,mapOffsetY+2*TILE_SIZE);

    drawTimer();

    drawSettingButton();
    drawRestartButton();
}


// ===================== INPUT =====================
void handleMouse()
{
    int x,y;

    if(ismouseclick(WM_LBUTTONDOWN))
    {
        getmouseclick(WM_LBUTTONDOWN,x,y);

        if(state==MENU)
        {
            if(inside(x,y,SCREEN_WIDTH/2-80,350,SCREEN_WIDTH/2+80,390))
                state=GUIDE;
        }

        else if(state==GUIDE)
        {
            if(inside(x,y,430,430,570,470))
                state=MENU;
        }

        else if(state==MAP_SELECT)
        {
            if(inside(x,y,200,200,400,320))
            {
                currentLevel=1;
                state=PLAYING;
            }
        }

        else if(state==PLAYING)
        {
            if(inside(x,y,10,10,60,60))
            {
                prevState=PLAYING;
                state=SETTING_POPUP;
            }

            if(inside(x,y,SCREEN_WIDTH-80,10,SCREEN_WIDTH,60))
            {
                // restart
                state=PLAYING;
            }
        }

        else if(state==SETTING_POPUP)
        {
            if(inside(x,y,380,250,620,290))
                state=prevState;

            if(inside(x,y,380,310,620,350))
                state=MAP_SELECT;

            if(inside(x,y,380,370,620,410))
                closegraph();
        }
    }
}


// ===================== MAIN =====================
int main()
{
    initwindow(SCREEN_WIDTH,SCREEN_HEIGHT,"Snake Vuot Ai");

    int page=0;

    while(true)
    {
        setactivepage(page);
        cleardevice();

        if(state==MENU)
            drawMenu();

        if(state==GUIDE)
            drawGuide();

        if(state==MAP_SELECT)
            drawMapSelect();

        if(state==PLAYING)
            drawGameplay();

        if(state==SETTING_POPUP)
        {
            drawGameplay();
            drawSettingPopup();
        }

        handleMouse();

        if(kbhit())
        {
            char c=getch();

            if(state==MENU && c==13)
                state=MAP_SELECT;
        }

        setvisualpage(page);
        page=1-page;

        delay(16);
    }

    closegraph();
}

#ifndef THEGAME
#define THEGAME
#include<stdlib.h>
#include<stdbool.h>
#include<stdio.h>
#include<termios.h>
#include<sys/ioctl.h>
#include<unistd.h>

typedef struct window{
    int width;
    int height;
}window;
//this works like this " window win = get_window();"
static inline window get_window(void) {
    struct winsize w = {0};
    ioctl(STDOUT_FILENO, TIOCGWINSZ, &w);
    return (window){ w.ws_col, w.ws_row };
}

typedef struct Position{
    int x;
    int y;
}Position;

typedef struct Color{
    int r;
    int g;
    int b; 
}Color;

typedef struct Player{
    Position pos;
    Color color;
}Player;

typedef struct Obstacle{
    Position pos;
    Color color;
}Obstacle;

static void gameend(int score){
    printf("\n \033[31;1;4mGAME OVER\033[0m\n Score: %d\n",score);

}


// if(gamechekk(player, obstacle, window, &score) == 1){
//     gameend();
//     break;
// }

static int gamecheck(Player p, Obstacle o, int *score){    
    if(p.pos.x == o.pos.x && p.pos.y == o.pos.y){
        return 1;
    }
    if(p.pos.x == o.pos.x && p.pos.y != o.pos.y){
            *score += 1;
            return 0;
        }
    return 0;
}
//void drawCanva(Player p, Obstacle o, window win)
void drawCanva(window win) {
    printf("\033[H");                                   
    for (int i = 0; i < win.height; i++) {
        if (win.height - i > 3){
            printf("\033[48;2;135;206;235m");
        }   
        else{
            printf("\033[48;2;124;252;0m");}
        printf("%*s\033[0m", win.width, "");
        if (i < win.height - 1){
            putchar('\n');}
    }
}

void declareObstacle(Obstacle *o){
    o->pos.x = 1;
    o->pos.y = 4;
    o->color.r = 255;
    o->color.b = 0;
    o->color.g = 0;
}

void declarePlayer(Player *p){
    p->pos.x = 10;
    p->pos.y = 4;
    p->color.r =123;
    p->color.g =41;
    p->color.b =94;
}


//this is jargon related to the space button
static struct termios orig;

static void restore(void) { tcsetattr(STDIN_FILENO, TCSANOW, &orig); }

static void raw_mode(void) {
    tcgetattr(STDIN_FILENO, &orig);
    struct termios raw = orig;
    raw.c_lflag &= ~(ICANON | ECHO);
    raw.c_cc[VMIN] = 0;    
    raw.c_cc[VTIME] = 0;
    tcsetattr(STDIN_FILENO, TCSANOW, &raw);
    atexit(restore);       
}

bool is_space_pressed(void) {
    char ch;
    bool pressed = false;
    while (read(STDIN_FILENO, &ch, 1) == 1)   
        if (ch == ' ') pressed = true;
    return pressed;
}

void drawObstacle(Obstacle o, window win){
    printf("\033[%d;%dH\033[48;2;%d;%d;%dm \033[0m",win.height - o.pos.y + 1, o.pos.x,o.color.r, o.color.g, o.color.b);
}
void drawPlayer(Player p, window win) {
    printf("\033[%d;%dH\033[48;2;%d;%d;%dm \033[0m",win.height - p.pos.y + 1, p.pos.x,p.color.r, p.color.g, p.color.b);
}


#endif
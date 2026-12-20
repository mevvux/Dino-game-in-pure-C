#include"THEGAME.h"
int main(){
    raw_mode();
    //033[31;2;<r>;<g>;<b>m this is to specify the color
    //\033[31;1;4m this is for a basic color red
    //printf("\033[31;1;4m█\033[0m pluh \n");
    //this prints the mc red after it pluh


    /*
    this overhere helps us get the terminal window dimensions
    w.ws_row is the height of the function while w.ws_col is the width

    while(0!=1){
    struct winsize w;
    ioctl(STDOUT_FILENO,TIOCGWINSZ,&w);
    printf("lines %d, columns %d \r", w.ws_row, w.ws_col);

    /r updates the line instead of making a new one
    }
    
    */

    /*
    int r1= 255, g1 =0, b1=0;
    int r2= 0, g2 =0, b2=255;
    int width = 500;
    int height = 3;
    for (;;)
    {
        for (int j = 0; j < height; j++)
    {
        for (int i =0 ; i < width ; i++)
    {
        float v = (float)i/width;
        int r = (1-v)*r1 + v*r2;
        int g = (1-v)*g1 + v*g2;
        int b = (1-v)*b1 + v*b2;
        printf("\033[38;2;%d;%d;%dm█",r,g,b);
    }
    printf("\n");
    }
    
    printf("\033[0m\n");
        
    }
    
    */
   Player p;
   Obstacle o;
   declareObstacle(&o);
   declarePlayer(&p);
   int air = 0;                       // frames left in the jump
   int score = 0;
    for (;;) {
        window win = get_window();
        if (o.pos.x == 1)
        {
            o.pos.x = win.width;
        }
        o.pos.x = o.pos.x - 1;
        
        if (air == 0 && is_space_pressed()) air = 6;
        p.pos.y = (air > 0) ? 5 : 4;   // one row up while in the air
        if (air > 0) air--;

        drawCanva(win);
        drawPlayer(p, win);
        drawObstacle(o,win);
        if(gamecheck(p,o,&score) == 1){
            gameend(score);
            break;
        }
        fflush(stdout);
        usleep(50000);
}
   
   
    return 0;
}
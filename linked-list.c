#include <stdlib.h>
#include <stdarg.h>
#include <stdio.h>
#include <curses.h>

FILE *log_file = NULL;
int my_init_log(const char *filename){
    fprintf(stderr, "initializing log\n");
    log_file = fopen(filename, "a");
    if(log_file == NULL){
        return 1;
    }
    setbuf(log_file, NULL);
    return 0;
}

#define my_log(fmt, ...) _my_log("%s(): " fmt "\n", __func__, __VA_ARGS__)

int _my_log(const char *fmt, ...){
    if(log_file == NULL){
        my_init_log("log.txt");
    }
    va_list args;
    va_start(args, fmt);
    return vfprintf(log_file, fmt, args);
};



int my_init_curses(){
    my_log( "%s(): begin\n", __func__);
    // manpage recommends
    initscr();
    cbreak();
    noecho();

    // manpage: most programs would additionally use
    nonl();
    intrflush(stdscr, FALSE);
    keypad(stdscr, TRUE);

    return 0;
}

struct point {
    struct point *next;
    int x;
    int y;
};

struct snake {
    struct point *head;
};

enum direction { UP, DOWN, LEFT, RIGHT } ;
int advance_snake(struct snake *s, enum direction dir){
    my_log("%s(): begin\n", __func__);
    int prev_x = s->head->x;
    int prev_y = s->head->y;
    switch(dir){
        case UP:    s->head->y-=1; break;
        case DOWN:  s->head->y+=1; break;
        case LEFT:  s->head->x-=1; break;
        case RIGHT: s->head->x+=1; break;
    }
    my_log("New head: (%d, %d)", s->head->x, s->head->y);
    int cur_x;
    int cur_y;
    for(struct point* cur = s->head->next, *prev = s->head; cur != NULL; cur = cur->next){
        cur_x = cur->x;
        cur_y = cur->y;
        cur->x = prev_x;
        cur->y = prev_y;
        prev_x = cur_x;
        prev_y = cur_y;
    }
    return 0;
}

int draw_snake(struct snake *s){
    int i = 0;
    for(struct point *cur = s->head; cur != NULL; cur = cur->next, i++){
        mvwprintw(stdscr, cur->y, cur->x, "x");
    }
    wmove(stdscr, s->head->y, s->head->x);
    return 0;
}

int main(int argc, char **argv){

    if(argc < 1){
        fprintf(stderr, "%s: ERROR: Not enough arguments: %d\n", argv[0], argc);
        return 1;
    }

    if(my_init_log("log.txt")){
        return 1;
    }

    my_log("%s", "BEGIN");
    my_init_curses();

    // refresh();
    my_log("%s", "waiting for characters");

    int x = 0;
    int y = 0;
    struct snake s;
    struct point *pt = malloc(sizeof(*pt));
    s.head = pt;
    struct point *cur = pt;

    for(int i = 0; i < 10; i++){
        struct point *new_pt = malloc(sizeof(*new_pt));
        new_pt->x = 0;
        new_pt->y = 0;
        cur->next = new_pt;
        cur = new_pt;
    }
    cur->next = NULL;



    for(char c = getch(); ; c = getch()){
        my_log("character pressed: '%c' (%d)", c, c);
        switch (c){
            case 3: case 'w': advance_snake(&s, UP); my_log("%s", "up-arrow"); break;
            case 2: case 's': advance_snake(&s, DOWN); my_log("%s", "down-arrow"); break;
            case 5: case 'd': advance_snake(&s, RIGHT);; my_log("%s", "right-arrow"); break;
            case 4: case 'a': advance_snake(&s, LEFT);; my_log("%s", "left-arrow"); break;
        }
        wclear(stdscr);
        draw_snake(&s);
        refresh();
    }

    endwin();

    return 0;
}


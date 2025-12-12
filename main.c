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
    int x;
    int y;
};

struct snake {
    struct point *points;
    int nb_points;
    int capacity;
};

int snake_init(struct snake *self, int capacity){
    self->points = malloc(capacity * sizeof(*self->points));
    self->capacity = capacity;
    self->nb_points = 0;
    return 0;
}

int snake_grow(struct snake *self){
    self->capacity = 2*self->capacity;
    self->points = realloc(self->points, self->capacity);
    return 0;
}

int snake_push(struct snake *self, struct point pt){
    if (self->nb_points == self->capacity){
        snake_grow(self);
    }
    self->points[self->nb_points++] = pt;
    return 0;
}

enum direction { UP, DOWN, LEFT, RIGHT } ;

int advance_snake(struct snake *s, enum direction dir){
    switch(dir){
        case UP:    s->points[0].y-=1; break;
        case DOWN:  s->points[0].y+=1; break;
        case LEFT:  s->points[0].x-=1; break;
        case RIGHT: s->points[0].x+=1; break;
    }
    struct point cur;
    struct point prev = s->points[0];
    for(int i = 1; i < s->nb_points; i++){
        cur = s->points[i];
        s->points[i] = prev;
        prev = cur;
    }
    return 0;
}

int draw_snake(struct snake *s){
    for(int i = 0; i < s->nb_points; i++) {
        mvwprintw(stdscr, s->points[i].y, s->points[i].x, "@");
    }
    wmove(stdscr, s->points[0].y, s->points[0].x);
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

    struct snake s;
    snake_init(&s, 16);
    for(int i = 0; i < 10; i++){
        struct point pt = { .x=0, .y=0 } ;
        snake_push(&s, pt);
    }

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


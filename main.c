#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <sys/ioctl.h>
#include <unistd.h>

#define TICKS 60

typedef struct
{
    int red;
    int green;
    int blue;
} Color;


void print_farme(struct winsize ws, Color start_color, Color end_color) {
    for (int i = 0; i < ws.ws_row - 1; i++) {
        for (int j = 0; j < ws.ws_col; j++) {
            double row_factor = ((double) i) / (ws.ws_row - 1) / 2;
            double col_factor = ((double) j) / ws.ws_col / 2;
            
            int red = (0.5l - col_factor) * start_color.red + (col_factor) * end_color.red + (0.5l - row_factor) * start_color.red + (row_factor) * end_color.red;
            int green = (0.5l - col_factor) * start_color.green + (col_factor) * end_color.green + (0.5l - row_factor) * start_color.green + (row_factor) * end_color.green;
            int blue = (0.5l - col_factor) * start_color.blue + (col_factor) * end_color.blue + (0.5l - row_factor) * start_color.blue + (row_factor) * end_color.blue;

            printf("\033[38;2;%d;%d;%dm█", red, green, blue);
        }
        printf("\n");
    }
}

void do_on_exit() {
    printf("\033[0m");
}

Color rand_color() {
    Color color = {
        .red = rand() % 256,
        .green = rand() % 256,
        .blue = rand() % 256
    };
    return color;
}

int main() {
    atexit(do_on_exit);

    srand(time(NULL));

    struct winsize ws;

    if (ioctl(STDOUT_FILENO, TIOCGWINSZ, &ws) == -1) {
        perror("ioctl");
        return 1;
    }

    Color start_color = rand_color();

    Color end_color = rand_color();


    // for (;;) {
    //     Color new_start_color = rand_color();
    //     Color new_end_color = rand_color();
    //     for (int tick = 0; tick < TICKS; tick++) {
    //         double factor = ((double) tick) / TICKS;
    //         Color curr_start_color = {
    //             .red   = (1 - factor) * start_color.red   + factor * new_start_color.red,
    //             .blue  = (1 - factor) * start_color.blue  + factor * new_start_color.blue,
    //             .green = (1 - factor) * start_color.green + factor * new_start_color.green
    //         };

    //         Color curr_end_color = {
    //             .red   = (1 - factor) * end_color.red   + factor * new_end_color.red,
    //             .blue  = (1 - factor) * end_color.blue  + factor * new_end_color.blue,
    //             .green = (1 - factor) * end_color.green + factor * new_end_color.green
    //         };
    //         print_farme(ws, curr_start_color, curr_end_color);
    //         usleep(160000); //160ms sleep
    //         printf("\033[H");
    //     }
    //     start_color = new_start_color;
    //     end_color = new_end_color;
    // }

    print_farme(ws, start_color, end_color);

    return 0;
}
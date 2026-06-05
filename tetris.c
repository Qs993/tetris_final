#include <SDL2/SDL.h>

#include <stdio.h>

#include <stdlib.h>

#include <time.h>

#define BOARD_ROWS 20
#define BOARD_COLS 10
#define CELL_SIZE 30
#define WINDOW_WIDTH (BOARD_COLS * CELL_SIZE)
#define WINDOW_HEIGHT (BOARD_ROWS * CELL_SIZE)
#define PIECE_SIZE 4

typedef struct {
    int x;
    int y;
    int type;
    int shape[PIECE_SIZE][PIECE_SIZE];
} Piece;

void copyShape(int dest[4][4], const int src[4][4]) {

    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            dest[i][j] = src[i][j];
        }
    }
}

void getShape(int type, int shape[4][4]) {

    const int I[4][4] = {

        {0,0,0,0},

        {1,1,1,1},

        {0,0,0,0},

        {0,0,0,0}

    };

    const int O[4][4] = {
        {0,1,1,0},

        {0,1,1,0},

        {0,0,0,0},

        {0,0,0,0}

    };

    const int T[4][4] = {

        {0,1,0,0},

        {1,1,1,0},

        {0,0,0,0},

        {0,0,0,0}

    };

    switch(type) {

        case 1: copyShape(shape, I); break;

        case 2: copyShape(shape, O); break;

        case 3: copyShape(shape, T); break;

    }
}

Piece createPiece() {

    Piece p;
    p.x = 3;
    p.y = 0;
    p.type = rand() % 3 + 1;
    getShape(p.type, p.shape);
    return p;
}

void initBoard(int board[BOARD_ROWS][BOARD_COLS]) {

    for(int r = 0; r < BOARD_ROWS; r++) {
        for(int c = 0; c < BOARD_COLS; c++) {
            board[r][c] = 0;
        }
    }
}
int validMove(int board[BOARD_ROWS][BOARD_COLS], Piece p) {
    for(int i = 0; i < 4; i++) {
        for(int j = 0; j < 4; j++) {
            if(p.shape[i][j]) {

                int newRow = p.y + i;
                int newCol = p.x + j;
                if(newCol < 0 || newCol >= BOARD_COLS)
                    return 0;
                if(newRow >= BOARD_ROWS)
                    return 0;
                if(newRow >= 0 && board[newRow][newCol])
                    return 0;
            }
        }

    }
    return 1;
}

Piece rotatePiece(Piece p) {
    Piece rotated = p;
    for(int i = 0; i < 4; i++) {
        for(int j = 0; j < 4; j++) {
            rotated.shape[j][3 - i] = p.shape[i][j];
        }

    }
    return rotated;
}

void placePiece(int board[BOARD_ROWS][BOARD_COLS], Piece p) {
    for(int i = 0; i < 4; i++) {
        for(int j = 0; j < 4; j++) {
            if(p.shape[i][j]) {
                int row = p.y + i;
                int col = p.x + j;
                if(row >= 0) {
                    board[row][col] = p.type;
                }

            }

        }

    }

}

void clearLines(int board[BOARD_ROWS][BOARD_COLS]) {
    for(int row = BOARD_ROWS - 1; row >= 0; row--) {
        int full = 1;
        for(int col = 0; col < BOARD_COLS; col++) {



            if(board[row][col] == 0) {

                full = 0;

                break;

            }

        }
        if(full) {
            for(int r = row; r > 0; r--) {
                for(int c = 0; c < BOARD_COLS; c++) {

                    board[r][c] = board[r - 1][c];

                }

            }

            for(int c = 0; c < BOARD_COLS; c++) {
                board[0][c] = 0;

            }
            row++;

        }

    }

}

void drawCell(SDL_Renderer *renderer, int x, int y, int value) {

    SDL_Rect rect = {x, y, CELL_SIZE, CELL_SIZE};

    switch(value) {

        case 1:

            SDL_SetRenderDrawColor(renderer, 0, 255, 255, 255);

            break;

        case 2:

            SDL_SetRenderDrawColor(renderer, 255, 255, 0, 255);

            break;

        case 3:

            SDL_SetRenderDrawColor(renderer, 180, 0, 255, 255);

            break;

        default:

            SDL_SetRenderDrawColor(renderer, 40, 40, 40, 255);

    }

    SDL_RenderFillRect(renderer, &rect);

    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);

    SDL_RenderDrawRect(renderer, &rect);

}

void drawBoard(SDL_Renderer *renderer,

               int board[BOARD_ROWS][BOARD_COLS],

               Piece piece) {

    SDL_SetRenderDrawColor(renderer, 20, 20, 20, 255);

    SDL_RenderClear(renderer);

    for(int r = 0; r < BOARD_ROWS; r++) {

        for(int c = 0; c < BOARD_COLS; c++) {

            drawCell(renderer,
                     c * CELL_SIZE,
                     r * CELL_SIZE,
                     board[r][c]);

        }

    }

    for(int i = 0; i < 4; i++) {

        for(int j = 0; j < 4; j++) {

            if(piece.shape[i][j]) {

                int x = (piece.x + j) * CELL_SIZE;
                int y = (piece.y + i) * CELL_SIZE;
                drawCell(renderer, x, y, piece.type);

            }

        }

    }
    SDL_RenderPresent(renderer);

}

int main() {
    srand(time(NULL));
    SDL_Init(SDL_INIT_VIDEO);
    SDL_Window *window = SDL_CreateWindow(

        "Simple Tetris",

        SDL_WINDOWPOS_CENTERED,

        SDL_WINDOWPOS_CENTERED,

        WINDOW_WIDTH,

        WINDOW_HEIGHT,

        0

    );
    SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, 0);
    int board[BOARD_ROWS][BOARD_COLS];
    initBoard(board);
    Piece current = createPiece();
    int running = 1;
    Uint32 lastFall = SDL_GetTicks();
    while(running) {
        SDL_Event event;
        while(SDL_PollEvent(&event)) {
            if(event.type == SDL_QUIT) {
                running = 0;
            }
            if(event.type == SDL_KEYDOWN) {
                Piece temp = current;
                switch(event.key.keysym.sym) {
                    case SDLK_LEFT:
                        temp.x--;
                        if(validMove(board, temp))

                            current = temp;

                        break;
                    case SDLK_RIGHT:
                        temp.x++;
                        if(validMove(board, temp))

                            current = temp;

                        break;
                    case SDLK_DOWN:

                        temp.y++;

                        if(validMove(board, temp))

                            current = temp;

                        break;
                    case SDLK_UP:

                        temp = rotatePiece(current);

                        if(validMove(board, temp))

                            current = temp;

                        break;

                }

            }

        }

        if(SDL_GetTicks() - lastFall > 500) {

            Piece temp = current;

            temp.y++;
            if(validMove(board, temp)) {
                current = temp;
            } else {
                placePiece(board, current);
                clearLines(board);
                current = createPiece();
                if(!validMove(board, current)) {

                    printf("Game Over\n");

                    running = 0;

                }

            }
            lastFall = SDL_GetTicks();

        }
        drawBoard(renderer, board, current);
        SDL_Delay(16);

    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;

}
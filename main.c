#include <SDL2/SDL.h>
#include <stdio.h>
#include <stdlib.h>

#define WIDTH 837
#define HEIGHT 666
#define N 3

char board[N][N];
int turn = 1;
char winner = 0;
char player;
void init()
{

    // Inicializamos el tablero a Espacios
    for (int i = 0; i < N; i++)
    {
        memset(&board[i], ' ', N * sizeof(char)); // Lo llenamos con ESPACIOS " "
    }
}

void drawCircle(SDL_Renderer *renderer, int cx, int cy, int radius)
{
    int x = radius;
    int y = 0;
    int err = 0;

    SDL_SetRenderDrawColor(renderer, 0, 0, 255, SDL_ALPHA_OPAQUE); // Ajustamos al color AZUL

    while (x >= y)
    {
        SDL_RenderDrawPoint(renderer, cx + x, cy + y);
        SDL_RenderDrawPoint(renderer, cx + y, cy + x);
        SDL_RenderDrawPoint(renderer, cx - y, cy + x);
        SDL_RenderDrawPoint(renderer, cx - x, cy + y);
        SDL_RenderDrawPoint(renderer, cx - x, cy - y);
        SDL_RenderDrawPoint(renderer, cx - y, cy - x);
        SDL_RenderDrawPoint(renderer, cx + y, cy - x);
        SDL_RenderDrawPoint(renderer, cx + x, cy - y);

        y++;
        if (err <= 0)
        {
            err += 2 * y + 1;
        }
        if (err > 0)
        {
            x--;
            err -= 2 * x + 1;
        }
    }
}

void drawX(SDL_Renderer *renderer,
           int x, int y,
           int size)
{
    SDL_SetRenderDrawColor(renderer, 255, 0, 0, SDL_ALPHA_OPAQUE); // Ajustamos el color a ROJO
    SDL_RenderDrawLine(renderer,
                       x - size, y - size,
                       x + size, y + size);

    SDL_RenderDrawLine(renderer,
                       x - size, y + size,
                       x + size, y - size);
}

// Esta función es para debugeo en detrimento de no tener aún GUI
void print_board()
{
    for (int i = 0; i < N; i++)
    {
        for (int j = 0; j < N; j++)
        {
            printf("|%c|", board[i][j]);
        }
        printf("\n");
    }
}
void draw_board(SDL_Renderer *renderer, int width, int height)
{
    int cellW = width / N;
    int cellH = height / N;

    for (int i = 0; i < N; i++)
    {
        SDL_RenderDrawLine(renderer, i * cellW, 0, i * cellW, height);
        SDL_RenderDrawLine(renderer, 0, i * cellH, width, i * cellH);
    }

    for (int i = 0; i < N; i++)
    {
        for (int j = 0; j < N; j++)
        {
            switch (board[i][j])
            {
            case 'O':
                drawCircle(renderer, width / N * (0.5f + j), height / N * (0.5f + i), height / N / 2);
                break;
            case 'X':
                drawX(renderer, width / N * (0.5f + j), height / N * (0.5f + i), height / N / 2);
                break;
            }
        }
    }
}

void comprobar_Victoria(int row, int col)
{

    // Comprobamos las Verticales
    for (int i = 0; i < N; i++)
    {
        if (board[i][col] != player)
        {
            break;
        }
        else if ((N - 1) == i)
        {
            winner = player;
            printf("HA GANADO: %c\n", winner);
        }
    }

    // Comprobamos las Horizontales
    for (int i = 0; i < N; i++)
    {
        if (board[row][i] != player)
        {
            break;
        }
        else if ((N - 1) == i)
        {
            winner = player;
            printf("HA GANADO: %c\n", winner);
        }
    }

    // Comprobamos la Diagonal mayor
    for (int i = 0; i < N; i++)
    {
        if (board[i][i] != player)
        {
            break;
        }
        else if ((N - 1) == i)
        {
            winner = player;
            printf("HA GANADO: %c\n", winner);
        }
    }

    // Comprobamos la AntiDiagonal
    for (int i = 0; i < N; i++)
    {
        if (board[i][N - 1 - i] != player)
        {
            break;
        }
        else if ((N - 1) == i)
        {
            winner = player;
            printf("HA GANADO: %c\n", winner);
        }
    }
}
int main()
{
    SDL_Init(SDL_INIT_VIDEO);
    SDL_Event e;

    int selectedRow = -1;
    int selectedCol = -1;

    init();

    SDL_Window *window = SDL_CreateWindow(
        "SDL Grid",
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        WIDTH, HEIGHT,
        SDL_WINDOW_SHOWN);

    SDL_Renderer *renderer = SDL_CreateRenderer(
        window, -1, SDL_RENDERER_ACCELERATED);

    int running = 1;

    while (running)
    {
        while (SDL_PollEvent(&e))
        {
            if (e.type == SDL_QUIT)
            {
                running = 0;
            }
            if (e.key.keysym.sym == SDLK_SPACE)
            {
                turn = 1;
                for (int i = 0; i < N; i++)
                {
                    for (int j = 0; j < N; j++)
                    {
                        board[i][j] = ' ';
                        
                    }
                }
            }
            if (e.type == SDL_MOUSEBUTTONDOWN)
            {
                selectedCol = (float)e.button.x / (float)WIDTH * N;
                selectedRow = (float)e.button.y / (float)HEIGHT * N;

                if (selectedRow >= 0 && selectedRow < N && selectedCol >= 0 && selectedCol < N)
                {
                    if (' ' == board[selectedRow][selectedCol])
                    {
                        board[selectedRow][selectedCol] = (turn % 2) ? 'X' : 'O'; // Si el turno es impar, le toca X, sino a O
                        player = board[selectedRow][selectedCol];
                        turn++;
                        comprobar_Victoria(selectedRow, selectedCol);
                    }
                }
            }
            SDL_SetRenderDrawColor(renderer, 20, 20, 20, 255);
            SDL_RenderClear(renderer);

            // Grid color
            SDL_SetRenderDrawColor(renderer, 200, 200, 200, 255);
            draw_board(renderer, WIDTH, HEIGHT);

            SDL_RenderPresent(renderer);
        }
    }
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}

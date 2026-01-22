#include <stdio.h>
#include <math.h>
#include <stdlib.h>

#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

#define lineIntervals 40
#define width 800
#define height 800

typedef struct angle {
    double angle;
    double side;
} angle_t;

void SetColor(SDL_Renderer *renderer, Uint8 r, Uint8 g, Uint8 b, Uint8 a)
{
    SDL_SetRenderDrawColor(renderer, r, g, b, a);
}

void RenderArrow(SDL_Renderer *renderer, angle_t angle, bool direction, float mag, int xPos, int yPos)
{
    SetColor(renderer, 255, 255, 255, 255);
    float dir = angle.angle + (angle.side == -1 ? M_PI : 0);
    float xEnd = xPos + (cos(dir) * mag * lineIntervals / 2);

    if (angle.side == 1 && direction == false)
    {
        float yEnd = yPos + (sin(dir) * mag * lineIntervals / 2);
        SDL_RenderLine(renderer, xEnd, yEnd, xEnd + (cos(dir + ((5 * M_PI) / 4)) * mag * lineIntervals / 4), yEnd + (sin(dir + ((5 * M_PI) / 4)) * mag * lineIntervals / 4));
        SDL_RenderLine(renderer, xEnd, yEnd, xEnd + (cos(dir + ((3 * M_PI) / 4)) * mag * lineIntervals / 4), yEnd + (sin(dir + ((3 * M_PI) / 4)) * mag * lineIntervals / 4));
        SDL_RenderLine(renderer, xPos, yPos, xEnd, yEnd);
    }
    else if (direction == false)
    {
        float yEnd = yPos - (sin(dir) * mag * lineIntervals / 2);
        SDL_RenderLine(renderer, xEnd, yEnd, xEnd + (cos(dir + ((5 * M_PI) / 4)) * mag * lineIntervals / 4), yEnd - (sin(dir + ((5 * M_PI) / 4)) * mag * lineIntervals / 4));
        SDL_RenderLine(renderer, xEnd, yEnd, xEnd + (cos(dir + ((3 * M_PI) / 4)) * mag * lineIntervals / 4), yEnd - (sin(dir + ((3 * M_PI) / 4)) * mag * lineIntervals / 4));
        SDL_RenderLine(renderer, xPos, yPos, xEnd, yEnd);
    }

    if (angle.side == 1 && direction == true)
    {
        float yEnd = yPos + (sin(dir) * mag * lineIntervals / 2);
        SDL_RenderLine(renderer, xPos, yPos, xPos + (cos(dir + (M_PI / 4)) * mag * lineIntervals / 4), yPos + (sin(dir + (M_PI / 4)) * mag * lineIntervals / 4));
        SDL_RenderLine(renderer, xPos, yPos, xPos + (cos(dir + ((7 * M_PI) / 4)) * mag * lineIntervals / 4), yPos + (sin(dir + ((7 * M_PI) / 4)) * mag * lineIntervals / 4));
        SDL_RenderLine(renderer, xPos, yPos, xEnd, yEnd);
    }
    else if (direction == true)
    {
        float yEnd = yPos - (sin(dir) * mag * lineIntervals / 2);
        SDL_RenderLine(renderer, xPos, yPos, xPos + (cos(dir + (M_PI / 4)) * mag * lineIntervals / 4), yPos - (sin(dir + (M_PI / 4)) * mag * lineIntervals / 4));
        SDL_RenderLine(renderer, xPos, yPos, xPos + (cos(dir + ((7 * M_PI) / 4)) * mag * lineIntervals / 4), yPos - (sin(dir + ((7 * M_PI) / 4)) * mag * lineIntervals / 4));
        SDL_RenderLine(renderer, xPos, yPos, xEnd, yEnd);
    }
}

int main()
{
    SDL_Init(0);

    SDL_Window *pWindow = SDL_CreateWindow("My Window", width, height, 0);
    SDL_Renderer *pRenderer = SDL_CreateRenderer(pWindow, 0);

    bool running = true;

    float direction = 0;
    bool pointing = false;

    while (running)
    {
        // Events
        SDL_Event e;
        while (SDL_PollEvent(&e))
        {
            if (e.type == SDL_EVENT_QUIT)
            {
                running = false;
            }

            if (e.type == SDL_EVENT_KEY_DOWN)
            {
                if (e.key.key == SDLK_SPACE)
                    pointing = !pointing;
            }
        }

        // Rendering
        SetColor(pRenderer, 0, 0, 0, 0);
        SDL_RenderClear(pRenderer);

        float mx, my;
        mx = my = 0;
        SDL_GetMouseState(&mx, &my);
        for (unsigned int i = 0; i < width; i += lineIntervals)
        {
            for (unsigned int j = 0; j < height; j += lineIntervals)
            {
                float yPos = i + lineIntervals / 2;
                float xPos = j + lineIntervals / 2;
                float magnitude = 200 / (sqrt(((xPos - mx) * (xPos - mx)) + ((yPos - my) * (yPos - my))) < 200 ? 200 : sqrt(((xPos - mx) * (xPos - mx)) + ((yPos - my) * (yPos - my))));
                RenderArrow(pRenderer, (angle_t){atan((yPos - my) / abs(xPos - mx)), abs(xPos - mx) / (xPos - mx)}, pointing, magnitude, xPos, yPos);
            }
        }

        SDL_RenderPresent(pRenderer);
    }
    return 0;
}

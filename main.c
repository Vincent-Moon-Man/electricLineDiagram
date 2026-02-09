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

typedef struct arrow {
    float magnitude;
    angle_t angle;
} arrow_t;

typedef struct particle {
    bool negative;
    float x;
    float y;
    bool grabbed;
} particle_t;

typedef struct vector2D {
    double magnitudeX;
    double magnitudeY;
} vector2D_t;

void SetColor(SDL_Renderer *renderer, Uint8 r, Uint8 g, Uint8 b, Uint8 a)
{
    SDL_SetRenderDrawColor(renderer, r, g, b, a);
}

float GetDistance(float x1, float y1, float x2, float y2)
{
    return sqrt((y2 - y1) * (y2 - y1) + (x2 - x1) * (x2 - x1));
}

int GetSign(float number)
{
    return abs(number) / number;
}

angle_t GetAngle(float x1, float y1, float x2, float y2)
{
    return (angle_t){atan((y2 - y1) / abs(x2 - x1)), GetSign(x2 - x1)};
}

// Source - https://stackoverflow.com/a
// Posted by Scotty Stephens, modified by community. See post 'Timeline' for change history
// Retrieved 2026-01-22, License - CC BY-SA 4.0

void DrawCircle(SDL_Renderer * renderer, int32_t centreX, int32_t centreY, int32_t radius)
{
   const int32_t diameter = (radius * 2);

   int32_t x = (radius - 1);
   int32_t y = 0;
   int32_t tx = 1;
   int32_t ty = 1;
   int32_t error = (tx - diameter);

   while (x >= y)
   {
      //  Each of the following renders an octant of the circle
      SDL_RenderPoint(renderer, centreX + x, centreY - y);
      SDL_RenderPoint(renderer, centreX + x, centreY + y);
      SDL_RenderPoint(renderer, centreX - x, centreY - y);
      SDL_RenderPoint(renderer, centreX - x, centreY + y);
      SDL_RenderPoint(renderer, centreX + y, centreY - x);
      SDL_RenderPoint(renderer, centreX + y, centreY + x);
      SDL_RenderPoint(renderer, centreX - y, centreY - x);
      SDL_RenderPoint(renderer, centreX - y, centreY + x);

      if (error <= 0)
      {
         ++y;
         error += ty;
         ty += 2;
      }

      if (error > 0)
      {
         --x;
         tx += 2;
         error += (tx - diameter);
      }
   }
}

void drawParticle(SDL_Renderer *renderer, particle_t particle)
{
    if (particle.negative == true)
    {
        SetColor(renderer, 255, 50, 50, 255);
    }
    else
    {
        SetColor(renderer, 50, 50, 255, 255);
    }

    DrawCircle(renderer, particle.x, particle.y, 10);
}

vector2D_t GetMagnitude(particle_t startParticle, particle_t particle)
{
    long int Ke = -8.24 * pow(10, -8);
    long int e1 = 1.602 * pow(10, -19) * (startParticle.negative ? -1 : 1);
    long int e2 = 1.602 * pow(10, -19) * (particle.negative ? -1 : 1);
    return (vector2D){(Ke * e1 * e2) / ((particle.x - startParticle.x) * (particle.x - startParticle.x)), (Ke * e1 * e2) / ((particle.y - startParticle.y) * (particle.y - startParticle.y)})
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
    bool mouseDown = false;

    float direction = 0;
    bool pointing = false;

    particle_t electron = {true, 102, 100, false};
    particle_t proton = {false, 202, 100, false};

    float mx, my;
    mx = my = 0;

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

            switch (e.type) {
            case SDL_EVENT_QUIT:
                running = false;
                break;

            case SDL_EVENT_KEY_DOWN:
                if (e.key.key == SDLK_SPACE)
                        pointing = !pointing;
                break;
            
            case SDL_EVENT_MOUSE_BUTTON_DOWN:
                mouseDown = true;
                break;

            case SDL_EVENT_MOUSE_BUTTON_UP:
                mouseDown = false;
                electron.grabbed = false;
                proton.grabbed = false;
                break;
            }
        }

        SDL_GetMouseState(&mx, &my);
        if (mouseDown)
        {
            if (GetDistance(electron.x, electron.y, mx, my) <= 10)
            {
                electron.grabbed = true;
            }
            if (GetDistance(proton.x, proton.y, mx, my) <= 10)
            {
                proton.grabbed = true;
            }
        }

        if (electron.grabbed)
        {
            electron.x = mx;
            electron.y = my;
        }

        if (proton.grabbed)
        {
            proton.x = mx;
            proton.y = my;
        }

        while(GetDistance(proton.x, proton.y, electron.x, electron.y) < 20)
        {
            proton.y += 1;
            electron.y -= 1;
        }

        // Render arrows
        SetColor(pRenderer, 0, 0, 0, 0);
        SDL_RenderClear(pRenderer);

        for (unsigned int i = 0; i < height; i += lineIntervals)
        {
            for (unsigned int j = 0; j < width; j += lineIntervals)
            {
                float yPos = i + lineIntervals / 2;
                float xPos = j + lineIntervals / 2;
                float magnitude = 200 / ((GetDistance(xPos, yPos, electron.x, electron.y) < 200) ? 200 : GetDistance(xPos, yPos, electron.x, electron.y));
                RenderArrow(pRenderer, GetAngle(xPos, yPos, electron.x, electron.y), pointing, magnitude, xPos, yPos);
                printf("%f", GetMagnitude((particle_t){false, xPos, yPos, false}, proton));
            }
        }

        // Render particle
        drawParticle(pRenderer, electron);
        drawParticle(pRenderer, proton);

        SDL_RenderPresent(pRenderer);
    }
    return 0;
}

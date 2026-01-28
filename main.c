#define TAU 2 * 3.14159

#include <stdio.h>
#include <SDL.h>
#include <unistd.h>
#include <stdbool.h>
#include <math.h>

void wait() {
  system("read 1");
}

void compute(int *r, int *g, int *b, int x, int y, int w, int h, int frame) {
  float v_x = 2 * w/60;
  float v_y = 2 * -h/60;

  float _x = x - v_x * frame;
  float _y = y - v_y * frame;

  *r = 255.0 * (1.0 + sin(_x * TAU / w))/2.0 * (1.0 + sin(_y * TAU / h))/2.0;
  *g = 255.0 * (1.0 + sin(_x * 1.1 * TAU / h))/2.0 * (1.0 + sin(_y * 1.1 * TAU / h))/2.0;
  *b = 255.0 * (1.0 + sin(_x * 1.2 * TAU / h))/2.0 * (1.0 + sin(_y * 1.2 * TAU / h))/2.0;
}

int main(int argc, char** args) {
  SDL_Window* window = NULL;
  SDL_Renderer* renderer = NULL;
  SDL_Texture *texture = NULL;
  int w = 480;
  int h = 480;
  SDL_Init( SDL_INIT_VIDEO );
  SDL_CreateWindowAndRenderer(w, h, 0, &window, &renderer);
  texture = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_RGBA8888, SDL_TEXTUREACCESS_STREAMING, w, h);

  SDL_Event e;
  char loop = 1;
  int r, g, b;
  int frame = 0;

  Uint64 start, end;

  while (loop) {
    start = SDL_GetPerformanceCounter();
    SDL_RenderClear(renderer);
    while (SDL_PollEvent(&e)) {
      if (e.type == SDL_QUIT) {
	loop = 0;
      }
    }

    int pitch;
    unsigned char* pixels;

    SDL_LockTexture(texture, NULL, (void**)&pixels, &pitch);

    unsigned int channel, pos, x, y;

    for (int i = 0; i < pitch * h; ++i) {
      channel = i % 4;

      pos = i / 4;
      y = pos / w;
      x = pos % w;

      if (channel == 0) {
	compute(&r, &g, &b, x, y, w, h, frame);
      }

      // RGBA8888
      switch (channel) {
      case 0: // a
	//pixels[i] = 255;
	break;
      case 1: // b
	pixels[i] = b;
	break;
      case 2: // g
	pixels[i] = g;
	break;
      case 3: // r
	pixels[i] = r;
	break;
      }
    }

    SDL_UnlockTexture(texture);

    SDL_RenderCopy(renderer, texture, NULL, NULL);
    SDL_RenderPresent(renderer);

    end = SDL_GetPerformanceCounter();
    float elapsedMS = (end - start) / (float)SDL_GetPerformanceFrequency() * 1000.0f;
    SDL_Delay(fmax(floor(16.666f - elapsedMS), 0));
    frame += 1;
  }

  SDL_DestroyRenderer(renderer);
  SDL_DestroyWindow(window);
  SDL_DestroyTexture(texture);
  SDL_Quit();
  return 0;
}

/*
 * Heroes Car — سيارة هيروس
 * Android milestone 1: SDL3 boot screen with the animated brand gradient.
 * All motion is delta-time based so the animation is identical at any FPS.
 * Drawing uses plain filled rects — guaranteed on every SDL3 renderer.
 *
 * Based on the VDrift engine project (GPL-3.0). Branding (C) 2026 m777m44.
 */
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <cmath>

namespace
{

#define HEROES_CAR_WINDOW_TITLE "Heroes Car — سيارة هيروس"

struct Rgb
{
	float r, g, b;
};

/* Brand palette — src/branding.h tokens (docs/BRAND_GUIDE.md). */
const Rgb PRIMARY_1 = {0.00f, 0.898f, 1.00f}; /* #00E5FF cyan electric */
const Rgb PRIMARY_2 = {1.00f, 0.180f, 0.769f}; /* #FF2EC4 magenta neon */
const Rgb PRIMARY_3 = {1.00f, 0.835f, 0.290f}; /* #FFD54A gold premium */

Rgb Lerp(const Rgb &a, const Rgb &b, float t)
{
	Rgb out;
	out.r = a.r + (b.r - a.r) * t;
	out.g = a.g + (b.g - a.g) * t;
	out.b = a.b + (b.b - a.b) * t;
	return out;
}

/*
 * Hue cycle across the three brand primaries: 0..1 maps
 * cyan → magenta → gold → cyan.
 */
Rgb BrandCycle(float t)
{
	t = t - std::floor(t);
	if (t < 1.0f / 3.0f)
		return Lerp(PRIMARY_1, PRIMARY_2, t * 3.0f);
	if (t < 2.0f / 3.0f)
		return Lerp(PRIMARY_2, PRIMARY_3, (t - 1.0f / 3.0f) * 3.0f);
	return Lerp(PRIMARY_3, PRIMARY_1, (t - 2.0f / 3.0f) * 3.0f);
}

Uint8 ToByte(float v)
{
	if (v < 0.0f) v = 0.0f;
	if (v > 1.0f) v = 1.0f;
	return static_cast<Uint8>(v * 255.0f + 0.5f);
}

} // namespace

int main(int argc, char **argv)
{
	(void)argc;
	(void)argv;

	if (!SDL_Init(SDL_INIT_VIDEO))
	{
		SDL_Log("SDL_Init failed: %s", SDL_GetError());
		return 1;
	}

	SDL_Window *window = SDL_CreateWindow(HEROES_CAR_WINDOW_TITLE, 1280, 720, SDL_WINDOW_RESIZABLE);
	if (!window)
	{
		SDL_Log("SDL_CreateWindow failed: %s", SDL_GetError());
		SDL_Quit();
		return 1;
	}

	/* Explicit GLES2 first (the reliable path on Android), then auto, then software. */
	SDL_Renderer *renderer = SDL_CreateRenderer(window, "opengles2");
	if (!renderer)
	{
		SDL_Log("opengles2 renderer failed (%s), trying auto", SDL_GetError());
		renderer = SDL_CreateRenderer(window, nullptr);
	}
	if (!renderer)
	{
		SDL_Log("auto renderer failed (%s), trying software", SDL_GetError());
		renderer = SDL_CreateRenderer(window, "software");
	}
	if (!renderer)
	{
		SDL_Log("SDL_CreateRenderer failed: %s", SDL_GetError());
		SDL_DestroyWindow(window);
		SDL_Quit();
		return 1;
	}
	SDL_Log("Heroes Car M1 core up: renderer=%s", SDL_GetRendererName(renderer));

	Uint64 last = SDL_GetPerformanceCounter();
	const Uint64 freq = SDL_GetPerformanceFrequency();
	float cycle = 0.0f;
	bool running = true;

	while (running)
	{
		const Uint64 now = SDL_GetPerformanceCounter();
		const float dt = static_cast<float>(now - last) / static_cast<float>(freq);
		last = now;

		SDL_Event event;
		while (SDL_PollEvent(&event))
		{
			if (event.type == SDL_EVENT_QUIT || event.type == SDL_EVENT_KEY_DOWN ||
				event.type == SDL_EVENT_FINGER_DOWN || event.type == SDL_EVENT_MOUSE_BUTTON_DOWN)
			{
				running = false;
			}
		}

		/* 8s full brand cycle (BRAND_GUIDE.md), scaled by dt. */
		cycle += dt / 8.0f;
		const Rgb left = BrandCycle(cycle);
		const Rgb right = BrandCycle(cycle + 0.35f);

		int ww = 0, wh = 0;
		SDL_GetWindowSizeInPixels(window, &ww, &wh);
		if (ww <= 0 || wh <= 0)
		{
			ww = 1280;
			wh = 720;
		}

		/* Vertical gradient via horizontal strips — plain fill, full coverage. */
		const int STRIPS = 48;
		for (int i = 0; i < STRIPS; ++i)
		{
			const float t = static_cast<float>(i) / static_cast<float>(STRIPS - 1);
			const Rgb c = Lerp(left, right, t);
			SDL_FRect strip;
			strip.x = 0.0f;
			strip.y = t * static_cast<float>(wh);
			strip.w = static_cast<float>(ww);
			strip.h = static_cast<float>(wh) / static_cast<float>(STRIPS) + 2.0f;
			SDL_SetRenderDrawColor(renderer, ToByte(c.r), ToByte(c.g), ToByte(c.b), 255);
			SDL_RenderFillRect(renderer, &strip);
		}

		/* Dark-glass strip at the bottom (SURFACE token). */
		SDL_SetRenderDrawColor(renderer, ToByte(0.039f), ToByte(0.047f), ToByte(0.078f), 140);
		{
			SDL_FRect surface;
			surface.x = 0.0f;
			surface.y = static_cast<float>(wh) * 0.85f;
			surface.w = static_cast<float>(ww);
			surface.h = static_cast<float>(wh) * 0.15f;
			SDL_RenderFillRect(renderer, &surface);
		}

		SDL_RenderPresent(renderer);
	}

	SDL_DestroyRenderer(renderer);
	SDL_DestroyWindow(window);
	SDL_Quit();
	return 0;
}

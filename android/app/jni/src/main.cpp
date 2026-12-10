/*
 * Heroes Car — سيارة هيروس
 * Android milestone 1: SDL3 boot screen with the animated brand gradient.
 * All motion is delta-time based so the animation is identical at any FPS.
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

	SDL_Renderer *renderer = SDL_CreateRenderer(window, nullptr);
	if (!renderer)
	{
		/* GPU renderer unavailable — fall back to software so the app still boots. */
		SDL_Log("GPU renderer failed (%s), trying software renderer", SDL_GetError());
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

		SDL_Vertex quad[4];
		int ww = 0, wh = 0;
		SDL_GetWindowSizeInPixels(window, &ww, &wh);

		const SDL_FColor cl = {left.r, left.g, left.b, 1.0f};
		const SDL_FColor cr = {right.r, right.g, right.b, 1.0f};
		const SDL_FPoint tl = {0.0f, 0.0f}, tr = {(float)ww, 0.0f}, bl = {0.0f, (float)wh}, br = {(float)ww, (float)wh};
		quad[0] = {tl, cl, {0, 0}};
		quad[1] = {tr, cr, {0, 0}};
		quad[2] = {bl, cl, {0, 0}};
		quad[3] = {br, cr, {0, 0}};

		SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_NONE);
		SDL_RenderGeometry(renderer, nullptr, quad, 4, nullptr, 0);

		/* Soft dark-glass vignette strip at the bottom (surface token). */
		const SDL_FColor surface = {0.039f, 0.047f, 0.078f, 0.55f};
		const SDL_FPoint stl = {0.0f, wh * 0.85f}, str = {(float)ww, wh * 0.85f};
		SDL_Vertex strip[4];
		strip[0] = {stl, surface, {0, 0}};
		strip[1] = {str, surface, {0, 0}};
		strip[2] = {bl, {0, 0, 0, 0}, {0, 0}};
		strip[3] = {br, {0, 0, 0, 0}, {0, 0}};
		SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
		SDL_RenderGeometry(renderer, nullptr, strip, 4, nullptr, 0);

		SDL_RenderPresent(renderer);
	}

	SDL_DestroyRenderer(renderer);
	SDL_DestroyWindow(window);
	SDL_Quit();
	return 0;
}

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <SDL2/SDL.h>

#define WIDTH 900
#define HEIGHT 600
#define SCALE 3

typedef struct {
	int vx;
	int vy;
} Velocity;

struct Agent {
	SDL_Rect rect;
	Uint32 color;
};

/* 
 * Returns a 2 dimensional unit velocity vector; it will contains horizontal and vertical direction
 */
Velocity get_agent_velocity() {
	int direction = rand() % 4; // pseudo-casual number between 0 and 3
	switch(direction) {
		case 0: // up
			return (Velocity){0, 1};
		case 1: // down
			return (Velocity){0, -1};
		case 2: // right
			return (Velocity){1, 0};
		case 3: // left
			return (Velocity){-1, 0};
	}
	fprintf(stderr, "This part of code can't be reached!\n");
	exit(-1);
}

/*
 * Computes three casual components (rgb) that will create a casual color for a specific agent
 */
Uint32 get_random_color(SDL_Surface* surface) {
	Uint8 r = rand() % 256;
	Uint8 g = rand() % 256;
	Uint8 b = rand() % 256;
	return SDL_MapRGB(surface->format, r, g, b);
}

/*
 * Updates an agent position on the surface
 */
void update_agent(SDL_Surface* surface, struct Agent* agent) {
	Velocity V = get_agent_velocity();
	for (int j = 0; j < SCALE; j++) {
		SDL_FillRect(surface, &agent->rect, agent->color);
		agent->rect.x += V.vx;
		agent->rect.y += V.vy;
	}
}

int main(int argc, const char* argv[]){
	srand(time(NULL));
	int num_agents;
	if (argc == 1) {
		num_agents = 5;
	}
	else if (argc == 2) { 
		num_agents = atoi(argv[1]); // ASCII to integer
	}
	else if (argc > 2) {
		fprintf(stderr, "Too much arguments!\n");
		return -1;
	}

	// Set up the SDL window
	SDL_Window* window = SDL_CreateWindow("Random Walk", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, WIDTH, HEIGHT,SDL_WINDOW_ALLOW_HIGHDPI);
	if (window == NULL) {
		fprintf(stderr, "Error occured during window creation\n");
		SDL_DestroyWindow(window);
		return -1;
	}

	SDL_Surface* surface = SDL_GetWindowSurface(window);
	if (surface == NULL) {
		fprintf(stderr, "Error occured during surface creation\n");
		SDL_DestroyWindow(window);
		return -1;
	}

	// variables for the retina display
	int ret_width = WIDTH * 2;
	int ret_height = HEIGHT * 2;

	// initializes the agents
	struct Agent agents[num_agents];
	for (int i = 0; i < num_agents; i++) {
		agents[i].rect = (SDL_Rect){ret_width / 2, ret_height / 2, 2, 2};
		agents[i].color =  get_random_color(surface);
	}


	// render loop
	int is_running = 1;
	while (is_running) {
		SDL_Event event;
		while (SDL_PollEvent(&event)) {
			if (event.type == SDL_QUIT)
				is_running = 0;
		}

		// agents update
		for (int i = 0; i < num_agents; i++) {
			update_agent(surface, &agents[i]);
		}
		SDL_UpdateWindowSurface(window);
		// small delay to avoid eventual crushes
		SDL_Delay(20);
		
		
	}


	return 0;
}

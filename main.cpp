#include <iostream>
#include <SDL3/SDL.h>
#include <cmath>

float WIN_HEIGHT = 600;
float WIN_WIDTH = 800;
float CX = 400;
float CY = 300;

constexpr float pi = 3.1415926535;
constexpr float e = 2.7182818284;

struct Pair{
	float x, y;
};

struct Line{
	float y;
	Line();
	void reposition();
};

Line::Line(){ y = CY; }
void Line::reposition() { y = CY; }

float to_xoy_y(const float &y) { return y  - CY; }
float to_screen_y(const float &y) { return y + CY; }

float to_xoy_x(const float &x) { return x - CX; }
float to_screen_x(const float &x) { return x + CX; }

int main(int argc, char* argv[]){

	SDL_Init(SDL_INIT_VIDEO);
	SDL_Window* window = SDL_CreateWindow("string", WIN_WIDTH, WIN_HEIGHT, SDL_WINDOW_RESIZABLE);
	SDL_Renderer* renderer = SDL_CreateRenderer(window, NULL);

	bool run = true;
	SDL_Event evt;
	bool mouse_down = false;
	float mouse_y = to_xoy_y(CY);
	
	SDL_SetWindowRelativeMouseMode(window, true);
	
	Line string;
	
	int energy = 0;
	float time = 0;
	float dt = 1;
	float w = 0.5;
	float l = 0.003;
	
	while(run){
		while(SDL_PollEvent(&evt)){
			if(evt.type == SDL_EVENT_QUIT) run = false;
			if(evt.type == SDL_EVENT_MOUSE_BUTTON_DOWN){ 
				mouse_down = true;
				SDL_WarpMouseInWindow(window, CX, CY);
				mouse_y = to_xoy_y(CY);
			}
			if(evt.type == SDL_EVENT_MOUSE_BUTTON_UP){ 
				mouse_down = false;
				energy = mouse_y;
				mouse_y = to_xoy_y(CY);
				time = 0;
			}
			if(mouse_down){
				if(SDL_GetMouseState(NULL, &mouse_y) == SDL_BUTTON_LEFT){
					mouse_y = to_xoy_y(mouse_y);
				}
			}
			if(evt.type == SDL_EVENT_WINDOW_RESIZED){
				int w, h;
				SDL_GetWindowSize(window, &w, &h);
				WIN_HEIGHT = h;
				WIN_WIDTH = w;
				CX = WIN_WIDTH / 2;
				CY = WIN_HEIGHT / 2;
				string.reposition();
				mouse_y = to_xoy_y(CY);
			}
			switch(evt.key.scancode){
			case SDL_SCANCODE_L:
				SDL_SetWindowRelativeMouseMode(window, true);
				break;
			case SDL_SCANCODE_U:
				SDL_SetWindowRelativeMouseMode(window, false);
				break;
			}
		}
		SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
		SDL_RenderClear(renderer);

		//render curve
		
		SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
		
		if(mouse_down){
			Pair prevPoint = {to_xoy_x(0), 0};

			for(int i = 0; i < WIN_WIDTH; i++){		
				float cur_x = i;
				cur_x = to_xoy_x(cur_x);
				float cur_y = mouse_y * std::cos((pi * cur_x) / WIN_WIDTH);
				Pair currentPoint = {cur_x, cur_y};

				float sx_prev = to_screen_x(prevPoint.x);
				float sy_prev = to_screen_y(prevPoint.y);
				float sx_cur = to_screen_x(currentPoint.x);
				float sy_cur = to_screen_y(currentPoint.y);

				SDL_RenderLine(renderer, sx_prev, sy_prev, sx_cur, sy_cur);

				prevPoint.x = currentPoint.x;
				prevPoint.y = currentPoint.y;
			}
		}
		else if(energy == 0){
			SDL_RenderLine(renderer, 0, CY, WIN_WIDTH, CY);
		}
		else{
			Pair prevPoint = {to_xoy_x(0), 0};
			for(int i = 0; i < WIN_WIDTH; i++){		
				float cur_x = i;
				cur_x = to_xoy_x(cur_x);
				
				float cur_y = energy * std::cos((pi * cur_x) / (WIN_WIDTH)) * std::cos(w * time) * std::pow(e, (-1 * l * time));
				
				Pair currentPoint = {cur_x, cur_y};
				
				float sx_prev = to_screen_x(prevPoint.x);
				float sy_prev = to_screen_y(prevPoint.y);
				float sx_cur = to_screen_x(currentPoint.x);
				float sy_cur = to_screen_y(currentPoint.y);
				
				SDL_RenderLine(renderer, sx_prev, sy_prev, sx_cur, sy_cur);
				
				prevPoint.x = currentPoint.x;
				prevPoint.y = currentPoint.y;
			}
			time += dt;
			
		}
		
		//render curve

		SDL_RenderPresent(renderer);

		SDL_Delay(5);
	}

	SDL_DestroyRenderer(renderer);
	SDL_DestroyWindow(window);
	SDL_Quit();

	return 0;
}

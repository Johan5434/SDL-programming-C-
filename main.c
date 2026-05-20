#include <stdio.h>
#include <SDL2/SDL.h>

// struct som är anonym. Sätt character.hp = 10; för att använda. finns bara en kopia. 
struct {
    int hp; 
    char name; 
    double xp; 
} character; 

// Detta är en "vanlig" struct. skapa hur många som helst med: struct InputState input1 = {0,0} osv... 
struct InputState{
int move_x; 
int move_y; 
}; 

struct AllowedPath{
int up; 
int down; 
int left; 
int right;    
}; 
int arr[4]; 


int main(int argc, char *argv[])
{
    SDL_Init(SDL_INIT_VIDEO); 
    
    SDL_Window *window = SDL_CreateWindow(
        "Game window", 
        0, 
        0, 
        640, 
        480, 
        SDL_WINDOW_SHOWN
    ); 
    SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED); 
    SDL_SetRenderDrawColor(renderer, 0, 0, 255, 200); 
    SDL_RenderClear(renderer); 
    SDL_Rect rect = {100, 40, 200, 200}; 
    SDL_RenderFillRect(renderer, &rect); 
    SDL_Rect moving_rect = {40, 40, 40, 40};
    struct AllowedPath allowed_for_rect = {1, 1, 1, 1}; 
    SDL_RenderFillRect(renderer, &moving_rect); 
    int running = 1;
    Uint32 last_time = SDL_GetTicks(); 
    struct InputState input1 = {0,0}; 

while (running)
{
    Uint32 now = SDL_GetTicks(); 
    float dt = (now - last_time) / 1000.0f; 
    SDL_Event event;
    while (SDL_PollEvent(&event)) 
    {
        if (event.type == SDL_QUIT) 
        {
            running = 0;
        }
        if (event.type == SDL_KEYDOWN) 
            {
            if (event.key.keysym.sym == SDLK_LEFT && allowed_for_rect.left == 1) 
                {  input1.move_x = -1;}
            if (event.key.keysym.sym == SDLK_RIGHT && allowed_for_rect.right == 1) 
                {input1.move_x = 1;}
            if (event.key.keysym.sym == SDLK_DOWN && allowed_for_rect.down == 1)
                {input1.move_y = 1;}
            if (event.key.keysym.sym == SDLK_UP && allowed_for_rect.up == 1)
                {input1.move_y = -1;}
            if (SDL_HasIntersection(&moving_rect, &rect))
                {
                // SDL räknar ut en intersection (struct v struct )
                // nu behöver jag matematisk logik för att avgöra vilket håll rektangeln kom ifrån
                arr[0] = (moving_rect.x + moving_rect.w) - rect.x; 
                arr[1]   = (rect.x + rect.w) - moving_rect.x;
                arr[2]   = (moving_rect.y + moving_rect.h) - rect.y;
                arr[3]     = (rect.y + rect.h) - moving_rect.y;
                //int min = arr[0]; 
                //for (int i = 1; i < len(arr); i++)
                    //{
                       
                    //}       
                printf("Vi har en intersection här!! \n");    
                } 
            printf("%d \t", input1.move_x); 
            printf("%d \n", input1.move_y);
        }
        if (event.type == SDL_KEYUP)
        {
            {
                if (event.key.keysym.sym == SDLK_LEFT || event.key.keysym.sym == SDLK_RIGHT)
                    input1.move_x = 0;
                if (event.key.keysym.sym == SDLK_UP || event.key.keysym.sym == SDLK_DOWN)
                    input1.move_y = 0;
            }
        }
    }
    moving_rect.x += (int)(500.0f * input1.move_x * dt);
    moving_rect.y += (int)(500.0f * input1.move_y * dt); 

    SDL_SetRenderDrawColor(renderer, 0, 0, 255, 100);
    SDL_RenderClear(renderer); // tror denna typ sätter bakgrundsfärgen till det senaste render colorer blev 
    SDL_SetRenderDrawColor(renderer, 0, 100, 155, 100);
    SDL_RenderFillRect(renderer, &rect);

    // testar nu kollision (geometribaserat)

    SDL_RenderFillRect(renderer, &moving_rect);
    SDL_RenderPresent(renderer);
    
    SDL_Delay(1);
    last_time = now; 
}
    SDL_DestroyWindow(window); 
    SDL_DestroyRenderer(renderer); 
    SDL_Quit(); 
    
    return 0; 
}



// noteringar: 

/* 
Genom att sätta 
{  input1.move_x -= 10;}
Så får vi en accelererande effekt. Sätt till 1 för utan acceleration. 


*/
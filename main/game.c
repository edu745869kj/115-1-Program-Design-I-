#include "game.h"
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

int init_game(struct GAME *game, struct map *m, int mode){
    if(game == NULL || m == NULL || mode <= 0){
        return -1;
    }
    game->snake_pos = NULL;
    game->boosters = NULL;
    game->max_boosters = 0;
    game->max_snake_length = 0;

    game->m = m;
    game->snake_pos = malloc(m->cols * m->rows * sizeof(struct POSI));
    if(game->snake_pos == NULL){
        destroy_game(game);
        return -1;
    }
    game->boosters = malloc(mode * 5 * sizeof(struct booster));
    if(game->boosters == NULL){
        destroy_game(game);
        return -1;
    }
    
    game->max_boosters = mode * 5;
    game->max_snake_length = m->cols * m->rows;
    reset_game(game);
    return 0;
}
void destroy_game(struct GAME *game){
    if(game != NULL){
        free(game->snake_pos);
        game->snake_pos = NULL;
        free(game->boosters);
        game->boosters = NULL;
        game->m = NULL;
    }
}
static int is_pos_occupied(const struct GAME *game, int x, int y){
    if(game == NULL || game->snake_pos == NULL || game->boosters == NULL){
        return 0;
    }
    for(int i=0;i<game->snake_length;i++){
        if(game->snake_pos[i].x == x && game->snake_pos[i].y == y){
            return 1;
        }
    }
    for(int i=0;i<game->max_boosters;i++){
        if(game->boosters[i].is_active && game->boosters[i].pos.x == x && game->boosters[i].pos.y == y){
            return 1;
        }
    }
    return 0;
}
void reset_game(struct GAME *game){
    if(game == NULL || game->m == NULL){
        return;
    }
    game->snake_length = 3;
    //srand((unsigned int)time(NULL)); 移到main函数中，避免每次调用reset_game时都重新设置随机种子
    game->snake_pos[0].x = game->m->cols / 2;
    game->snake_pos[0].y = game->m->rows / 2;
    for(int i=1;i<game->snake_length;i++){
        game->snake_pos[i].x = game->snake_pos[0].x+i;
        game->snake_pos[i].y = game->snake_pos[0].y;
    }
    if (game->boosters != NULL && game->max_boosters > 0){
        for (int i = 0; i < game->max_boosters; i++) {
            game->boosters[i].is_active = 0;
            game->boosters[i].type = NONE;
        }
    
        int r = rand() % game->max_boosters  + 1;
        for(int i=0;i<r;i++){
            int placed = 0;
            for (int attempt = 0; attempt < 16; attempt++){
                int rand_x = rand() % game->m->cols;
                int rand_y = rand() % game->m->rows;
                if(!is_pos_occupied(game, rand_x, rand_y)){
                    game->boosters[i].type = rand() % 3;
                    game->boosters[i].pos.x = rand_x;
                    game->boosters[i].pos.y = rand_y;
                    game->boosters[i].is_active = 1;
                    placed = 1;
                    break;
                }
            }
            if(!placed){
                game->boosters[i].is_active = 0;
                game->boosters[i].type = NONE;
            }
            
        }
    }

    game->snake_dir = LEFT;
    game->snake_next_dir = STAY;
    game->score = 0;
    game->lives = 3;
    game->phase = RUNNING;

}
void set_dir(struct GAME *game, enum DIRECTION dir){
    if(game == NULL||game->phase != RUNNING){
        return;
    }
    if((game->snake_dir == UP && dir == DOWN) || (game->snake_dir == DOWN && dir == UP) ||
       (game->snake_dir == LEFT && dir == RIGHT) || (game->snake_dir == RIGHT && dir == LEFT)){
        
        return;
    }
    if (game->snake_dir == STAY && game->snake_length >= 2) {
        int next_x = game->snake_pos[0].x;
        int next_y = game->snake_pos[0].y;
        if(dir == UP){next_y--;}
        else if(dir == DOWN){next_y++;}
        else if(dir == LEFT){next_x--;}
        else if(dir == RIGHT){next_x++;}
    
        if (next_x == game->snake_pos[1].x && next_y == game->snake_pos[1].y) {
                return;
        }
    
    }
    
    game->snake_next_dir = dir;
    
}
void update_game(struct GAME *game,int velocity){
    if (game == NULL || game->m == NULL || game->phase != RUNNING) return;    
    if (game->lives <= 0) {
        game->phase = END;
        return;
    }
    if (velocity <= 0) velocity = 1;
    for (int step = 0; step < velocity; step++) {
        int x=game->snake_pos[0].x,y=game->snake_pos[0].y;
        game->snake_dir = game->snake_next_dir;
        if(game->snake_dir == STAY){
            continue;
            
        }
        else if(game->snake_dir == UP){     
        y= game->snake_pos[0].y-1;
        }
        else if(game->snake_dir == DOWN){    
            y= game->snake_pos[0].y+1;
        }
        else if(game->snake_dir == LEFT){
            x= game->snake_pos[0].x-1 ; 
        }
        else if(game->snake_dir == RIGHT){
            x= game->snake_pos[0].x+1; 
        }
        if(x < 0 || x >= game->m->cols || y < 0 || y >= game->m->rows){
            game->lives--;
            if (game->lives <= 0) { game->phase = END; return; }
            game->snake_pos[0].x = game->m->cols / 2;
            game->snake_pos[0].y = game->m->rows / 2;
            for(int i=1;i<game->snake_length;i++){
                game->snake_pos[i].x = game->snake_pos[0].x+i;
                game->snake_pos[i].y = game->snake_pos[0].y;
            }
            game->snake_dir = STAY;
            game->snake_next_dir = STAY;
            return;

        }else{
            for(int i=0;i<game->max_boosters;i++){
                if(game->boosters[i].is_active && game->boosters[i].pos.x == x && game->boosters[i].pos.y == y){
                    return;
                }
            }
            for(int i=game->snake_length-1;i>0;i--){
                game->snake_pos[i].x = game->snake_pos[i-1].x;
                game->snake_pos[i].y = game->snake_pos[i-1].y;
            }
            game->snake_pos[0].x = x;
            game->snake_pos[0].y = y;

        }
    }
}

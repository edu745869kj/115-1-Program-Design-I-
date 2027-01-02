
#include "map.h"

struct POSI {
     int x;
     int y;
 };
enum DIRECTION {
    STAY ,
    UP ,
    DOWN ,
    LEFT ,
    RIGHT ,
};
enum BOOSTERFU {
    NONE ,
    SPEEDBooster,
    LENGTHReducer ,
    EXTRALIFE ,
    
};
enum GAMEPHASE {
    WIN,
    RUNNING,
    END,
};
struct booster {
    enum BOOSTERFU type;
    struct POSI pos;
    int is_active;
};
struct GAME {
    struct map *m;
    int max_snake_length;
    int snake_length;
    struct POSI *snake_pos;
    enum DIRECTION snake_dir;
    enum DIRECTION snake_next_dir;
    struct booster *boosters;
    int max_boosters;
    int score;
    int lives;
    enum GAMEPHASE phase;
    
};
static int is_pos_occupied(const struct GAME *game, int x, int y);
int init_game(struct GAME    *g, struct map *m, int mode);
void destroy_game(struct GAME *g);
void reset_game(struct GAME *g);
void set_dir(struct GAME *g, enum DIRECTION dir);
void update_game(struct GAME *g, int velocity);
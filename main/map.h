
struct map {
    int rows;
    int cols;
    char **data;
    int is_ready;
};

enum cell_type {
    CELL_EMPTY = '.',
    CELL_WALL  = '#',
    CELL_ITEM  = 'A'
};
enum decision_code {
    DECISION_INVALID = -1,
    DECISION_BLOCKED = 0,
    DECISION_MOVE    = 1,
    DECISION_PICKUP  = 2
};

struct map *create_map(int rows, int cols);
void del_map(struct map **m);
enum decision_code decision( struct map *m, int r, int c);
void print_map( struct map *m);
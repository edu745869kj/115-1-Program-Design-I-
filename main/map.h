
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


struct map *create_map(int rows, int cols);
void del_map(struct map **m);
void print_map( struct map *m);
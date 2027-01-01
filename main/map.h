#include <stdlib.h>
#include <stdio.h>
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

void del_map(struct map **m) {
    if (!m || !*m) return;

    if ((*m)->data) {
        for (int i = 0; i < (*m)->rows; i++) {
            free((*m)->data[i]); 
        }
        free((*m)->data);
        (*m)->data = NULL;
    }

    free(*m);
    *m = NULL;
}

struct map *create_map(int rows, int cols) {
    if (rows < 5 || cols < 5) {
        return NULL; 
    }

    struct map *m = (struct map *)malloc(sizeof(struct map));
    if (!m) {
        return NULL;
    }

    m->rows = rows;
    m->cols = cols;
    m->is_ready = 0;

    m->data = malloc(rows * sizeof(char *));
    if (!m->data) {
        del_map(&m);
        return NULL;
    }

    for (int i = 0; i < rows; i++) {
        m->data[i] = NULL;
    }

    for (int i = 0; i < rows; i++) {
        m->data[i] = malloc(cols * sizeof(char));
        if (!m->data[i]) {
            del_map(&m);
            return NULL;
        }
    }

    
    for (int j = 0; j < cols; j++) {
        m->data[0][j] = CELL_WALL;
        m->data[m->rows - 1][j] = CELL_WALL;
    }
    

    for (int i = 1; i < rows - 1; i++) {
        m->data[i][0] = CELL_WALL;
        m->data[i][cols - 1] = CELL_WALL;
    }
    for(int i = 1; i < rows - 1; i++) {
        for (int j = 1; j < cols - 1; j++) {
            m->data[i][j] = CELL_EMPTY;
        }
    }

    m->is_ready = 1;
    return m;
}

enum decision_code decision(struct map *m,int x,int y) {
    if (!m || !m->is_ready|| !m->data) {
        return DECISION_INVALID; 
    }
    if (x < 0 || x >= m->rows || y < 0 || y >= m->cols) {
        return DECISION_INVALID; 
    }
   

    switch (m->data[x][y]) {
        case CELL_WALL:
            return DECISION_BLOCKED;
        case CELL_ITEM:
            return DECISION_PICKUP;
        case CELL_EMPTY:
            return DECISION_MOVE;
        default:
            return DECISION_INVALID;
    } 
}
void print_map(struct map *m) {
    if (!m || !m->is_ready || !m->data) {
        printf("Map is not ready or invalid.\n");
        return;
    }

    for (int i = 0; i < m->rows; i++) {
        for (int j = 0; j < m->cols; j++) {
            printf("%c", m->data[i][j]);
        }
        printf("\n");
    }
}
    
   
    

    

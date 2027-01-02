
#include "map.h"
#include <stdio.h>

int main(void) {
    struct map *m = create_map(8, 16);
    if (!m) {
        fprintf(stderr, "create_map failed\n");
        return 1;
    }

    print_map(m);

    /* 簡單抽測邊界與內部，確認沒越界誤判 */
    printf("decision(0, 0)=%d, decision(3, 5)=%d, decision(-1, 0)=%d, decision(8, 0)=%d\n",
           decision(m, 0, 0),
           decision(m, 3, 5),
           decision(m, -1, 0),
           decision(m, 8, 0));

    /* 連續銷毀兩次，驗證指標歸零與雙釋放安全 */
    del_map(&m);
    del_map(&m);

    printf("after double del_map: m=%p\n", (void *)m);
    return 0;
}
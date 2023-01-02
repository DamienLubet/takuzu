
#include <stdio.h>
#include <stdlib.h>
#include "game.h"
#include "queue.h"

struct game_s{
    square ** array;
    uint size;
    uint rows;
    uint cols;
    bool wrapping;
    bool unique;
    queue * q ;
    queue * p ;
};

struct moves{
  uint indice_row ;
  uint indice_col;
  square current_square ;
  square last_square;
};

typedef struct moves* move;
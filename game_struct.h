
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
//    queue* p_redo;
//    queue* p_undo;
};

typedef struct move_{
  uint rows;
  uint cols;
  square s;
  square sb;
}move;

// old
/*
struct game_s {
  square** array;
  unsigned int size;
};
*/
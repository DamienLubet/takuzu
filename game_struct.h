
#include <stdio.h>
#include <stdlib.h>
#include "game.h"

struct game_s{
    square ** array;
    uint size;
    uint rows;
    uint cols;
    bool wrapping;
    bool unique;
};


// old
/*
struct game_s {
  square** array;
  unsigned int size;
};
*/
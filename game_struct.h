/**
 * @file game_struct.h
 * @brief Private Game Structure.
 * @copyright University of Bordeaux. All rights reserved, 2022.
 **/

#ifndef __GAME_STRUCT_H__
#define __GAME_STRUCT_H__

#include <stdbool.h>

#include "game.h"
#include "queue.h"



#include <stdio.h>
#include <stdlib.h>

#include "game.h"
#include "queue.h"

struct game_s {
  square** array;
  uint rows;
  uint cols;
  bool wrapping;
  bool unique;
  queue* q;
  queue* p;
};

struct moves {
  uint indice_row;
  uint indice_col;
  square current_square;
  square last_square;
};

typedef struct moves* move;

#endif  // __GAME_STRUCT_H__
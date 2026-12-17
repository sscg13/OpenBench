/*  Sjaak, a program for playing chess variants
 *  Copyright (C) 2011  Evert Glebbeek
 *
 *  This program is free software: you can redistribute it and/or modify
 *  it under the terms of the GNU General Public License as published by
 *  the Free Software Foundation, either version 3 of the License, or
 *  (at your option) any later version.
 *
 *  This program is distributed in the hope that it will be useful,
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 *  GNU General Public License for more details.
 *
 *  You should have received a copy of the GNU General Public License
 *  along with this program.  If not, see <http://www.gnu.org/licenses/>.
 */
#ifndef SJAAK_H
#define SJAAK_H

#include <stdint.h>
#include <stdbool.h>

#include "assert.h"
#include "alphabeta.h"
#include "attack_table.h"
#include "bitboard.h"
#include "bits.h"
#include "board.h"
#include "computer.h"
#include "evaluate.h"
#include "game.h"
#include "genrand.h"
#include "hashtable.h"
#include "hashkey.h"
#include "move.h"
#include "movegen.h"
#include "pieces.h"
#include "square.h"
#include "see.h"
#include "square.h"
#include "timer.h"

#include "variants.h"

#endif

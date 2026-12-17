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
#ifndef EVALPARAM_H
#define EVALPARAM_H

#include <stdint.h>

#define EVAL_PARAM_INT     0x0001
#define EVAL_PARAM_FLOAT   0x0002
typedef struct eval_param_t {
   const char *name;
   uint8_t flags;
   void *var;

   int mul, div;
   int max, min;
} eval_param_t;

extern eval_param_t eval_param[];

#endif

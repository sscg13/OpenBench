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
#ifndef CONFIG_H
#define CONFIG_H

/* The material balance can either be stored separately, or the value of the pieces can be pulled into the
 * piece square table, which then implicitly pulls it in, saving some (very minor) calculation time.
 */
#undef PIECE_VALUES_IN_PSQ

/* Whether the search returns relative or absolute mate scores.
 * This affects the way scores are stored in the transposition table and
 * the way search bounds are adjusted at each ply.
 */
#define ABSOLUTE_MATE_SCORES

#endif

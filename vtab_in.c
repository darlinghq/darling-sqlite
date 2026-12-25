/*
 This file is part of Darling.

 Copyright (C) 2026 Lubos Dolezel

 Darling is free software: you can redistribute it and/or modify
 it under the terms of the GNU General Public License as published by
 the Free Software Foundation, either version 3 of the License, or
 (at your option) any later version.

 Darling is distributed in the hope that it will be useful,
 but WITHOUT ANY WARRANTY; without even the implied warranty of
 MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 GNU General Public License for more details.

 You should have received a copy of the GNU General Public License
 along with Darling.  If not, see <http://www.gnu.org/licenses/>.
*/

/*
 * The sqlite3_vtab_in() interfaces of SQLite 3.38 (https://sqlite.org/c3ref/vtab_in.html) on this SQLite, whose query
 * planner never passes all the values of an IN operator to xFilter at once. sqlite3_vtab_in() therefore reports that
 * no constraint can be processed that way, which makes a virtual table use one value per xFilter call, and the two
 * functions that would step through the values fail.
 */

#include "sqlite3.h"

int sqlite3_vtab_in(sqlite3_index_info *info, int constraint, int handle);
int sqlite3_vtab_in_first(sqlite3_value *value, sqlite3_value **out);
int sqlite3_vtab_in_next(sqlite3_value *value, sqlite3_value **out);

int sqlite3_vtab_in(sqlite3_index_info *info, int constraint, int handle)
{
	return 0;
}

int sqlite3_vtab_in_first(sqlite3_value *value, sqlite3_value **out)
{
	*out = 0;
	return SQLITE_ERROR;
}

int sqlite3_vtab_in_next(sqlite3_value *value, sqlite3_value **out)
{
	*out = 0;
	return SQLITE_ERROR;
}

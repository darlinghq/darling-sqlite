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
 * sqlite3_changes64() of SQLite 3.37 (https://sqlite.org/c3ref/changes.html) on this SQLite, which counts the
 * changed rows in an int.
 */

#include "sqlite3.h"

sqlite3_int64 sqlite3_changes64(sqlite3 *db);

sqlite3_int64 sqlite3_changes64(sqlite3 *db)
{
	return sqlite3_changes(db);
}

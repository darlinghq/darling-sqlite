/*
 * sqlite3_changes64() counts the rows that the last statement changed.
 * Build: clang sqlite3_changes64.c -lsqlite3 -o sqlite3_changes64
 */
#include <stdio.h>
#include <sqlite3.h>

/* Not in the headers of SQLite before 3.37. */
sqlite3_int64 sqlite3_changes64(sqlite3 *);

static int failures;

static void expect(sqlite3 *db, const char *sql, sqlite3_int64 changes)
{
	int rc = sqlite3_exec(db, sql, 0, 0, 0);
	sqlite3_int64 found = sqlite3_changes64(db);

	if (rc != SQLITE_OK || found != changes || sqlite3_changes(db) != changes) {
		printf("FAIL %s: rc %d, %lld changes, not %lld\n", sql, rc, (long long)found, (long long)changes);
		failures++;
	}
}

int main(void)
{
	sqlite3 *db;

	if (sqlite3_open(":memory:", &db) != SQLITE_OK)
		return 1;
	expect(db, "CREATE TABLE t(a)", 0);
	expect(db, "INSERT INTO t VALUES (1), (2), (3)", 3);
	expect(db, "SELECT * FROM t", 3); /* a statement that changes nothing keeps the count */
	expect(db, "UPDATE t SET a = a + 1 WHERE a > 1", 2);
	expect(db, "DELETE FROM t WHERE a = 100", 0);
	expect(db, "DELETE FROM t", 3);
	sqlite3_close(db);
	if (failures == 0)
		printf("PASS\n");
	return failures != 0;
}

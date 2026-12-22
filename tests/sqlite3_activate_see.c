#include <stdio.h>
#include "sqlite3.h"

void sqlite3_activate_see(const char *zPassPhrase);

int main(void){
  sqlite3 *db = 0;
  sqlite3_stmt *st = 0;
  sqlite3_activate_see("x");
  sqlite3_activate_see(NULL);
  if( sqlite3_open(":memory:", &db)!=SQLITE_OK ){ printf("FAIL: open\n"); return 1; }
  if( sqlite3_prepare_v2(db, "SELECT 1", -1, &st, 0)!=SQLITE_OK ){ printf("FAIL: prepare\n"); return 1; }
  if( sqlite3_step(st)!=SQLITE_ROW || sqlite3_column_int(st, 0)!=1 ){ printf("FAIL: select\n"); return 1; }
  sqlite3_finalize(st);
  sqlite3_close(db);
  printf("PASS: sqlite3-activate-see\n");
  return 0;
}

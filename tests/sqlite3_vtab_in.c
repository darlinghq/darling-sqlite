#include <stdio.h>
#include "sqlite3.h"

int sqlite3_vtab_in(sqlite3_index_info *, int, int);
int sqlite3_vtab_in_first(sqlite3_value *, sqlite3_value **);
int sqlite3_vtab_in_next(sqlite3_value *, sqlite3_value **);

int main(void){
  sqlite3_value *v = (sqlite3_value *)&v;
  if( sqlite3_vtab_in(0, 0, -1)!=0 ){ printf("FAIL: vtab_in\n"); return 1; }
  if( sqlite3_vtab_in_first(0, &v)!=SQLITE_ERROR || v!=0 ){ printf("FAIL: first\n"); return 1; }
  v = (sqlite3_value *)&v;
  if( sqlite3_vtab_in_next(0, &v)!=SQLITE_ERROR || v!=0 ){ printf("FAIL: next\n"); return 1; }
  printf("PASS: sqlite3-vtab-in\n");
  return 0;
}

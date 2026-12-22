#include "sqlite3.h"

/* Exported by macOS's libsqlite3; this build has no SEE codec, so there is nothing to activate. */
SQLITE_API void sqlite3_activate_see(const char *zPassPhrase);
SQLITE_API void sqlite3_activate_see(const char *zPassPhrase){
  (void)zPassPhrase;
}

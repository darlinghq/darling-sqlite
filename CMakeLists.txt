project(sqlite3)

cmake_minimum_required(VERSION 3.13)
enable_language(C ASM)

if(COMMAND cmake_policy)
	cmake_policy(SET CMP0003 NEW)
endif(COMMAND cmake_policy)

# DARLING: -msse* is x86-only; gate by target arch.
# The SSE options are for the Intel slices only
darling_archs(_sse_archs FAMILY x86)
darling_xarch_flags(_sse_flags ARCHS ${_sse_archs} OPTIONS -msse -msse2 -msse3)
set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} ${_sse_flags}")
set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -w -nostdinc")
set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -D__DARWIN_UNIX03 -fPIC")

# SQLITE_ENABLE_DESERIALIZE for sqlite3_serialize/sqlite3_deserialize (exported by macOS's libsqlite3;
# used by the iOS simulator runtime's update_dyld_sim_shared_cache)
add_definitions(-DHAVE_CONFIG_H -DSQLITE_ENABLE_FTS5 -DSQLITE_ENABLE_DESERIALIZE)
# The full text search, R*Tree and math function modules macOS's libsqlite3 has (PRAGMA compile_options on 26.7.3).
add_definitions(-DSQLITE_ENABLE_FTS3 -DSQLITE_ENABLE_FTS3_PARENTHESIS -DSQLITE_ENABLE_FTS3_TOKENIZER
	-DSQLITE_ENABLE_FTS4 -DSQLITE_ENABLE_RTREE -DSQLITE_ENABLE_MATH_FUNCTIONS)
# macOS's libsqlite3 is built with this value (PRAGMA compile_options on 10.14.4 and 26.7.3): a connection to a
# database in WAL mode uses synchronous=NORMAL unless it sets the pragma, so commits don't wait for the disk; only
# checkpoints do. System daemons and applications make many small transactions with that in mind.
add_definitions(-DSQLITE_DEFAULT_WAL_SYNCHRONOUS=1)

include_directories(${CMAKE_CURRENT_SOURCE_DIR}/)

set(DYLIB_INSTALL_NAME "/usr/lib/libsqlite3.0.dylib")
set(DYLIB_COMPAT_VERSION "9.0.0")
set(DYLIB_CURRENT_VERSION "252.0.0")

add_darling_library(sqlite3 SHARED sqlite3.c sqlite3_see.c apple_exec_b.c vtab_in.c changes64.c)
set_source_files_properties(apple_exec_b.c PROPERTIES COMPILE_FLAGS -fblocks)
# SQLite's Unix VFS can use libSystem usleep for millisecond busy retries.
target_compile_definitions(sqlite3 PRIVATE HAVE_USLEEP=1)
make_fat(sqlite3)
target_link_libraries(sqlite3 system)
set_target_properties(sqlite3 PROPERTIES OUTPUT_NAME "sqlite3.0")

InstallSymlink("libsqlite3.0.dylib" "${CMAKE_INSTALL_PREFIX}/libexec/darling/usr/lib/libsqlite3.dylib")
install(TARGETS sqlite3 DESTINATION libexec/darling/usr/lib)

# The ppc slice (opt-in, see cmake/darling_ppc.cmake), from the same source
if (DARLING_PPC)
	darling_ppc_library(sqlite3
		SOURCES sqlite3.c sqlite3_see.c vtab_in.c changes64.c
		OUTPUT_NAME libsqlite3.0.dylib
		INSTALL_NAME ${DYLIB_INSTALL_NAME}
		COMPATIBILITY_VERSION ${DYLIB_COMPAT_VERSION}
		CURRENT_VERSION ${DYLIB_CURRENT_VERSION}
		LIBRARIES system
		STATIC_LIBGCC)
	darling_ppc_merge(sqlite3 sqlite3)
endif ()

if (NOT DARLING_NO_EXECUTABLES)
	include(darling_exe)
	add_darling_executable(sqlite shell.c)
	target_link_libraries(sqlite sqlite3)
	# The target name sqlite3 is taken by the library.
	set_target_properties(sqlite PROPERTIES OUTPUT_NAME "sqlite3")

	install(TARGETS sqlite DESTINATION libexec/darling/usr/bin)
endif (NOT DARLING_NO_EXECUTABLES)


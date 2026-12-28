//type:fp
//options:--c23 --clang_version=210108:--c++20 --gnu_version=150000
//options_all:--include_directory=not_a_directory --include_directory=.
//remark:[GH #?] A search directory that is a file is passed by
//cases:2
//source_files:found.h not_a_directory
//
// A name of the search path that has a part which should be a directory and is
// not one stands for no file: the search goes on, as in other compilers, also
// now that a file that cannot be opened ends it with an error.
// 12/28/26  [GH #?]

#include <found.h>
#if !__has_include(<found.h>) || FOUND != 1
#error the header is not found
#endif
int main(void) { return 0; }

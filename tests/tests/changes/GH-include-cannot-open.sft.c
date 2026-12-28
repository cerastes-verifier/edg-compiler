//type:fn
//options:--c23 --clang_version=210108 -DCASE=1:--c23 --clang_version=210108 -DCASE=2 --include_directory=aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa
//options_all:--no_wrap_diagnostics
//remark:[GH #?] A file that cannot be opened is not passed by
//cases:2
//match_regex:catastrophic error: cannot open source file "[^"]*aaaa[^"]*": File name too long
//
// The search for an included file went on to the next directory after a file
// that could not be opened, whatever the reason: a file further along the
// search path was read in its place, and __has_include answered that there is
// no such file.  Here the reason is a name that is too long; a file without
// read permission and a loop of symbolic links were passed by too.
// 12/28/26  [GH #?]

#if CASE == 1
#if __has_include("aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa")
#endif
#else
#include <stddef.h>
#endif

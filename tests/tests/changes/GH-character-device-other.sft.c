//type:fn
//options:--c23 --clang_version=210108 -DCASE=1:--c23 --clang_version=210108 -DCASE=2:--c++20 --clang_version=210108 -DCASE=3
//options_all:--include_directory=/dev --no_wrap_diagnostics
//remark:[GH #?] Only the null device is a source file
//cases:3
//match_regex:catastrophic error: cannot open source file "/dev/zero": not a regular file
//
// A character device other than the null device is not read: compilers differ
// in what they take from it.  Found on the search path or named directly, it is
// an error, and no file further along the path is read instead.
// 12/28/26  [GH #?]

#if CASE == 1
#include <zero>
#elif CASE == 2
#include "/dev/zero"
#else
#if __has_include(<zero>)
#endif
#endif

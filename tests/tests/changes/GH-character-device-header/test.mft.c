//type:fp
//options:--c23 --clang_version=210108:--c23 --gnu_version=150000:--c++20 --clang_version=210108
//options_all:--include_directory=/dev --include_directory=.
//remark:[GH #?] The null device is opened as a source file
//cases:3
//source_files:null
//
// /dev/null is commonly used as an empty header, directly or behind a link
// that replaces a header.  GCC and Clang read it as an empty file; the front
// end accepted a regular file only, so it went on to the next directory of
// the search path, or did not find the header at all.  The file "null" beside
// this test is such a header further along the path, which is not to be read.
// 12/28/26  [GH #?]

#include <null>
#include "/dev/null"
#if !__has_include("/dev/null") || !__has_include(<null>)
#error the device is not found
#endif
int main(void) { return 0; }

//type:fn
//options:--c23 --clang_version=210108 -DCASE=1:--c23 --clang_version=210108 -DCASE=2:--c23 --clang_version=210108 -DCASE=3:--c23 --clang_version=210108 -DCASE=4
//options_all:--no_wrap_diagnostics
//remark:[GH #?] The file of an #embed has to be a regular file
//cases:4
//match_regex:catastrophic error: cannot open (source file "/dev/zero"|embed file "/dev/null"): not a regular file
//
// The size of a file for #embed is taken from the file system, which says
// nothing about what a read of a device delivers: an #embed of /dev/zero must
// not be taken as empty.  /dev/zero is not opened at all, and the null device,
// which is, is refused as an embedded file.
// 12/28/26  [GH #?]

#if CASE == 1
unsigned char a[] = {
#embed "/dev/zero" limit(4)
};
#elif CASE == 2
int n = __has_embed("/dev/zero" limit(4));
#elif CASE == 3
unsigned char a[] = {
#embed "/dev/null"
};
#else
int n = __has_embed("/dev/null");
#endif

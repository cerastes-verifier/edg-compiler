//type:fn
//options:--c23 --clang_version=210108 -DCASE=1:--c23 --clang_version=210108 -DCASE=2
//options_all:--no_wrap_diagnostics
//remark:[GH #?] The file of an #embed has to be a regular file
//cases:2
//match_regex:catastrophic error: cannot open embed file "/dev/zero": not a regular file
//
// The size of a file for #embed is taken from the file system, which says
// nothing about what a read of a character device delivers: an #embed of
// /dev/zero must not be taken as empty.
// 12/28/26  [GH #?]

#if CASE == 1
unsigned char a[] = {
#embed "/dev/zero" limit(4)
};
#else
int n = __has_embed("/dev/zero" limit(4));
#endif

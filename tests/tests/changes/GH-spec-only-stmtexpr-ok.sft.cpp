//type:fp
//options_all:--g++ --c++20
//remark:[GH #?] Statement expressions in real code stay as they are
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
//cases:2
//match_regex:\A(?![\s\S]*error)
// 12/11/26  [GH #?]
//
// A statement expression in the code of the function, next to spec-only code (the check is of the code that is
// spec-only), and in the argument of another registered attribute (the program that embeds the front end reads the
// argument and has its own rule).
//
// Case 2 aborts the C++ generating front end (cpfe-cp) in a debug build that does not run in faster mode (edgy -M, or
// the front end run by hand without --set_flag=no_very_expensive_checking): the checking pragma that the debug build
// adds to a construct without pragmas meets the write-read check of the IL ("IL entry write-read difference ...
// Internal error: read_memory_region"), for a statement expression in the argument of a registered attribute at file
// scope.  That is older than the spec-only series (it reproduces at the commit before the series) and the harness's
// default run does not meet it.

#if TEST_NUMBER == 1
int f1(int x) {
  int y = ({ int t = x + 1; t * 2; });
  [[edg::r_ghost(int g = x + y)]];
  [[edg::r_ghost(g = g + 1)]];
  return ({ if (y) y += 1; y; });
}
#elif TEST_NUMBER == 2
[[edg::r_pre(({ int t = 1; t > 0; }))]] void f2(int x);
#endif

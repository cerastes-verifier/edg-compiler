//type:fp
//options_all:--c++20 --g++ --il_display
//remark:[GH #?] The bound of a cast's type that holds a statement expression is kept
//match_regex:constant-expr referrer:\s+file-scope constant@\w+: 3(UL)?\s
// 12/26/26  [GH #?]
// The same as GH-kept-expressions, for a bound that holds a statement
// expression: the bound was discarded and is now kept.  The C++-generating
// back end cannot print such a bound (an internal error that does not depend
// on this change), so the test is not run with it.
struct S {
  constexpr unsigned long find(char c, unsigned long pos = 0) const {
    return pos + (c == 'a' ? 1 : 2);
  }
};

int cast_bound(int n) {
  (void)sizeof(((int (*)[({ int q = 3; q; }) +
                         (int)S{}.find('a') * 0])0)[0][0]);
  return n;
}

//type:fp
//options:--c++20 --clang_version=210108
//require:DO_IL_LOWERING 1
//remark:[GH #?] A sizeof operand with a lambda expression is not kept
//
// The operand of a sizeof whose value is a constant made in file scope inside
// a function is recorded in the function's memory region, but not one with a
// lambda expression, of which only the type is recorded: the closure object
// of a lambda with an init-capture left entries in that region that nothing
// referred to, and reading the IL back failed.
// 12/28/26  [GH #?]

void f(int n) {
  enum { A = sizeof([x = 1] { return x; }()) };
  struct L {
    char m[sizeof([x = 2] { return x; })];
    unsigned b : sizeof([x = 3] { return x; }());
    alignas(sizeof([x = 4] { return x; }())) char a;
    static_assert(sizeof([x = 5] { return x; }()) > 0, "");
    void g(int k = sizeof([x = 6] { return x; }())) { }
    enum { B = sizeof(sizeof([x = 7] { return x; }()) + n) };
    enum { C = __alignof__([x = 8] { return x; }()) };
  } l;
  (void)l;
}

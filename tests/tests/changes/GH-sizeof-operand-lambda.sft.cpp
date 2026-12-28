//type:fp
//options:--c++20 --clang_version=210108
//require:DO_IL_LOWERING 1
//remark:[GH #?] A sizeof operand with a lambda expression is not kept
//
// The operand of a sizeof whose value is a constant made in file scope inside
// a function is recorded in the function's memory region, but not one with a
// lambda expression, of which only the type is recorded: the closure object
// of a lambda with an init-capture left entries in that region that nothing
// referred to, and reading the IL back failed.  The lambda can be reached
// through a default argument, or be scanned in an operand of typeid, which
// is scanned with an expression stack of its own.
// 12/28/26  [GH #?]

#include <typeinfo>

struct S2 {
  int g(int k = sizeof([x = 1] { return x; })) { return k; }
};

struct S3 {
  int g(int k = [x = 1] { return x; }()) { return k; }
};

int h(int k = sizeof([x = 1] { return x; })) { return k; }

template <class T> int t(int k = sizeof([x = 1] { return x; })) { return k; }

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
  struct M {
    unsigned b1 : sizeof(n + S2{}.g());
    unsigned b2 : sizeof(n + S3{}.g());
    unsigned b3 : sizeof(n + h());
    unsigned b4 : sizeof(n + t<int>());
    char c1[sizeof(typeid([x = 9] { return x; }) == typeid(n))];
    char c2[sizeof(typeid([x = 10] { return x; }()) == typeid(int))];
    char c3[sizeof(typeid(sizeof([x = 11] { return x; }()) + n) == typeid(n))];
    enum { D = sizeof(typeid(__alignof__([x = 12] { return x; }()) + n) ==
                      typeid(n)) };
  } m;
  (void)l;
  (void)m;
}

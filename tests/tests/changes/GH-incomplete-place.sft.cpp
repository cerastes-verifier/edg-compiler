//type:fn
//options_all:--c++20
//options:--clang_version=210108:--clang_version=210108:--clang_version=210108:--clang_version=210108:--clang_version=210108:--clang_version=210108:--clang_version=210108:--clang_version=210108:--clang_version=210108:--clang_version=210108:--clang_version=210108:--clang_version=210108:--clang_version=210108:--clang_version=210108:--clang_version=210108:--clang_version=210108:--clang_version=210108:--clang_version=210108:--clang_version=210108:--clang_version=210108:--clang_version=210108:--clang_version=210108:--clang_version=210108:--clang_version=210108:--clang_version=210108:--clang_version=210108
//remark:[GH #?] A registered attribute that takes places of incomplete type (RAF_INCOMPLETE_PLACE_OPERANDS)
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
//cases:52
//match_regex:(line 23: error: incomplete\s+type\s+"w"\s+is\s+not\s+allowed|line 27: error: incomplete\s+type\s+"w"\s+is\s+not\s+allowed|line 31: error: incomplete\s+type\s+"w"\s+is\s+not\s+allowed|line 35: error: incomplete\s+type\s+"w"\s+is\s+not\s+allowed|line 40: error: incomplete\s+type\s+"w"\s+is\s+not\s+allowed|line 44: error: incomplete\s+type\s+"w"\s+is\s+not\s+allowed|line 49: error: incomplete\s+type\s+"w"\s+is\s+not\s+allowed|line 54: error: incomplete\s+type\s+"w"\s+is\s+not\s+allowed|line 59: error: incomplete\s+type\s+"w"\s+is\s+not\s+allowed|line 64: error: incomplete\s+type\s+"w"\s+is\s+not\s+allowed|line 69: error: incomplete\s+type\s+"u"\s+is\s+not\s+allowed|line 73: error: incomplete\s+type\s+"S"\s+is\s+not\s+allowed|line 76: error: incomplete\s+type\s+"S"\s+is\s+not\s+allowed|line 79: error: incomplete\s+type\s+"S"\s+is\s+not\s+allowed|line 82: error: incomplete\s+type\s+"S"\s+is\s+not\s+allowed|line 86: error: incomplete\s+type\s+"w"\s+is\s+not\s+allowed|line 91: error: incomplete\s+type\s+"w"\s+is\s+not\s+allowed|line 99: error: incomplete\s+type\s+"D"\s+is\s+not\s+allowed|line 106: error: incomplete\s+type\s+"E"\s+is\s+not\s+allowed|line 111: error: incomplete\s+type\s+"w"\s+is\s+not\s+allowed|line 117: error: incomplete\s+type\s+"N::v"\s+is\s+not\s+allowed|line 124: error: incomplete\s+type\s+"S"\s+is\s+not\s+allowed|line 130: error: incomplete\s+type\s+"w"\s+is\s+not\s+allowed|line 137: error: incomplete\s+type\s+"D"\s+is\s+not\s+allowed|line 141: error: incomplete\s+type\s+"w"\s+is\s+not\s+allowed|line 145: error: incomplete\s+type\s+"w"\s+is\s+not\s+allowed)
//match_regex:^1 error detected
// 12/23/26  [GH #?]
//
// The flag RAF_INCOMPLETE_PLACE_OPERANDS has no effect in C++: a place of an
// incomplete class type cannot be passed to an ellipsis in an argument of an
// attribute that has it.  In C++ the completion can change what the same text
// means (which function is called, or which place the operand is).  Every
// class here is completed, so that each error is the one at the operand.  The
// cases run in a clang mode first and then in the default mode.
extern "C" bool owns(...) noexcept;
struct w;
#define NCASES 26
#define CASE ((TEST_NUMBER - 1) % NCASES + 1)
#if CASE == 1
// A function.
void f(w *p) [[edg::r_place(owns(*p))]];
struct w { int n; };
#elif CASE == 2
// A typedef of a function type.
typedef void t(w *p) [[edg::r_tplace(owns(*p))]];
struct w { int n; };
#elif CASE == 3
// A use of a reference.
void f(w &r) [[edg::r_place(owns(r))]];
struct w { int n; };
#elif CASE == 4
// A use of a reference to const.
void f(const w &r) [[edg::r_place(owns(r))]];
struct w { int n; };
#elif CASE == 5
// A call that returns a reference.
w &ref();
void f() [[edg::r_place(owns(ref()))]];
struct w { int n; };
#elif CASE == 6
// The result of the function.
w *h() [[edg::r_place_post(res, owns(*res))]];
struct w { int n; };
#elif CASE == 7
// A call operator with an ellipsis.
struct F { bool operator()(...) const; } obj;
void f(w *p) [[edg::r_place(obj(*p))]];
struct w { int n; };
#elif CASE == 8
// A member function with an ellipsis.
struct F { bool m(int, ...) const; } obj;
void f(w *p) [[edg::r_place(obj.m(1, *p))]];
struct w { int n; };
#elif CASE == 9
// A pointer to a function with an ellipsis.
bool (*fp)(...);
void f(w *p) [[edg::r_place(fp(*p))]];
struct w { int n; };
#elif CASE == 10
// A constructor with an ellipsis.
struct X { X(...); operator bool() const; };
void f(w *p) [[edg::r_place(X(*p))]];
struct w { int n; };
#elif CASE == 11
// A union, with qualifiers, in a namespace.
union u;
namespace N { void j(const volatile u *p) [[edg::r_place(owns(*p))]]; }
union u { int n; };
#elif CASE == 12
// In the class: the object itself.
struct S { void m() [[edg::r_place(owns(*this))]]; int n; };
#elif CASE == 13
// In the class: a reference parameter of its type.
struct S { void m(S &o) [[edg::r_place(owns(o))]]; int n; };
#elif CASE == 14
// In the class: a static member function.
struct S { static void s(S *p) [[edg::r_place(owns(*p))]]; int n; };
#elif CASE == 15
// In the class: a member function that is defined there.
struct S { void m() [[edg::r_place(owns(*this))]] {} int n; };
#elif CASE == 16
// A constexpr function.
constexpr bool ce(...) { return false; }
void f(w *p) [[edg::r_place(ce(*p))]];
struct w { int n; };
#elif CASE == 17
// A consteval function.
consteval bool cv(...) { return false; }
void f(w *p) [[edg::r_place(cv(*p))]];
struct w { int n; };
#elif CASE == 18
// The completed class is derived from a class that a better overload takes.
struct B {};
bool pred(const B &);
bool pred(...);
struct D;
void f(D *d) [[edg::r_place(pred(*d))]];
struct D : B {};
#elif CASE == 19
// The completed class has a conversion function that a better overload takes.
bool pred(int);
bool pred(...);
struct E;
void f(E *e) [[edg::r_place(pred(*e))]];
struct E { operator int() const; };
#elif CASE == 20
// A conversion function against a constructor with an ellipsis.
struct X { X(...); operator bool() const; };
void f(w *p) [[edg::r_place(X(*p))]];
struct w { operator X() const = delete; };
#elif CASE == 21
// A friend that argument-dependent lookup finds in the completed class.
bool pred(...);
namespace N { struct v; }
void f(N::v *p) [[edg::r_place(pred(*p))]];
namespace N { struct v { friend bool pred(const v &) { return true; } }; }
#elif CASE == 22
// A conversion function declared later in the class of the object.
bool pred(int);
bool pred(...);
struct S {
  void m() [[edg::r_place(pred(*this))]];
  operator int() const;
};
#elif CASE == 23
// The address-of operator of the completed class: "*&r" is another place.
struct o { int k; };
void f(w &r) [[edg::r_place(owns(*&r))]];
struct w { o *operator&(); };
#elif CASE == 24
// A cast to a class that is later derived from the class of the operand.
struct B { int b; };
struct A { int a; };
struct D;
void f(B *bp) [[edg::r_place(owns(*(D *)bp))]];
struct D : A, B {};
#elif CASE == 25
// A list of operands.
void f(w *p, w *q) [[edg::r_place_list(owns(*p))]];
struct w { int n; };
#elif CASE == 26
// A statement.
void f(w *p) { [[edg::r_place(owns(*p))]]; }
struct w { int n; };
#endif

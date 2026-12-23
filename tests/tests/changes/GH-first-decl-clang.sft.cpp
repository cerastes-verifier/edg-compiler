//type:fn
//options_all:--c++20 --clang_version=210108
//remark:[GH #?] A registered attribute that has to be on the first declaration of a function (RAF_FIRST_DECLARATION)
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
//cases:34
//match_regex:(line 17: error: attribute\s+"edg::r_first"\s+did\s+not\s+appear\s+on\s+original\s+declaration|line 22: error: attribute\s+"edg::r_first"\s+did\s+not\s+appear\s+on\s+original\s+declaration|line 26: error: attribute\s+"edg::r_first"\s+did\s+not\s+appear\s+on\s+original\s+declaration|line 30: error: attribute\s+"edg::r_first"\s+did\s+not\s+appear\s+on\s+original\s+declaration|line 34: error: attribute\s+"edg::r_first"\s+did\s+not\s+appear\s+on\s+original\s+declaration|line 39: error: attribute\s+"edg::r_first"\s+did\s+not\s+appear\s+on\s+original\s+declaration|line 43: error: attribute\s+"edg::r_first"\s+did\s+not\s+appear\s+on\s+original\s+declaration|line 47: error: attribute\s+"edg::r_first"\s+did\s+not\s+appear\s+on\s+original\s+declaration|line 52: error: attribute\s+"edg::r_first"\s+did\s+not\s+appear\s+on\s+original\s+declaration|line 57: error: attribute\s+"edg::r_first"\s+did\s+not\s+appear\s+on\s+original\s+declaration|line 63: error: attribute\s+"edg::r_first"\s+did\s+not\s+appear\s+on\s+original\s+declaration|line 68: error: attribute\s+"edg::r_first"\s+did\s+not\s+appear\s+on\s+original\s+declaration|line 73: error: attribute\s+"edg::r_first"\s+did\s+not\s+appear\s+on\s+original\s+declaration|line 77: error: attribute\s+"edg::r_first"\s+did\s+not\s+appear\s+on\s+original\s+declaration|line 82: error: attribute\s+"edg::r_first"\s+did\s+not\s+appear\s+on\s+original\s+declaration|line 88: error: attribute\s+"edg::r_first"\s+did\s+not\s+appear\s+on\s+original\s+declaration|line 92: error: attribute\s+"edg::r_first"\s+did\s+not\s+appear\s+on\s+original\s+declaration|line 97: error: attribute\s+"edg::r_first"\s+did\s+not\s+appear\s+on\s+original\s+declaration|line 101: error: attribute\s+"edg::r_first"\s+did\s+not\s+appear\s+on\s+original\s+declaration|line 106: error: attribute\s+"edg::r_first"\s+did\s+not\s+appear\s+on\s+original\s+declaration|line 110: error: attribute\s+"edg::r_first"\s+did\s+not\s+appear\s+on\s+original\s+declaration|line 114: error: attribute\s+"edg::r_first"\s+did\s+not\s+appear\s+on\s+original\s+declaration|line 120: error: attribute\s+"edg::r_first_noconst"\s+did\s+not\s+appear\s+on\s+original\s+declaration|line 125: error: attribute\s+"edg::r_first_noconst"\s+did\s+not\s+appear\s+on\s+original\s+declaration|line 129: error: attribute\s+"edg::r_first"\s+did\s+not\s+appear\s+on\s+original\s+declaration|line 134: error: attribute\s+"edg::r_first"\s+did\s+not\s+appear\s+on\s+original\s+declaration|line 140: error: attribute\s+"edg::r_first_pre"\s+did\s+not\s+appear\s+on\s+original\s+declaration|line 144: error: attribute\s+"edg::r_first"\s+did\s+not\s+appear\s+on\s+original\s+declaration|line 148: error: attribute\s+"edg::r_first"\s+did\s+not\s+appear\s+on\s+original\s+declaration|line 154: error: attribute\s+"edg::r_first"\s+did\s+not\s+appear\s+on\s+original\s+declaration|line 159: error: attribute\s+"edg::r_first"\s+did\s+not\s+appear\s+on\s+original\s+declaration|line 164: error: attribute\s+"edg::r_first_noconst"\s+did\s+not\s+appear\s+on\s+original\s+declaration|line 168: error: attribute\s+"edg::r_first"\s+did\s+not\s+appear\s+on\s+original\s+declaration|line 172: error: attribute\s+"edg::r_first"\s+did\s+not\s+appear\s+on\s+original\s+declaration)
//match_regex:^1 error detected
// 12/23/26  [GH #?]
//
// GH-first-decl and GH-first-decl-gnu in clang mode.  Two cases of
// GH-first-decl are accepted there (see GH-first-decl-clang-body-ok).  The friend
// declarations of GH-first-decl-gnu that are not definitions cannot have a
// standard attribute in this mode.
#if TEST_NUMBER == 1
// A namespace-scope function, the attribute in the leading position.
void f(int);
[[edg::r_first]] void f(int);
#elif TEST_NUMBER == 2
// The attribute after the parameter list of the definition, after a use.
void f();
void g() { f(); }
void f() [[edg::r_first]] {}
#elif TEST_NUMBER == 3
// A member function defined outside its class.
struct S { void m(); };
[[edg::r_first]] void S::m() {}
#elif TEST_NUMBER == 4
// The attribute after the name in the definition of a static member.
struct S { static void s(); };
void S::s [[edg::r_first]] () {}
#elif TEST_NUMBER == 5
// A constructor defaulted outside its class.
struct S { S(); };
[[edg::r_first]] S::S() = default;
#elif TEST_NUMBER == 6
// A function template, declaration and then definition, after a use.
template<class T> void t(T);
void u() { t(1); }
template<class T> [[edg::r_first]] void t(T) {}
#elif TEST_NUMBER == 7
// A member template defined outside its class.
struct S { template<class T> void m(T); };
template<class T> [[edg::r_first]] void S::m(T) {}
#elif TEST_NUMBER == 8
// A member of a class template defined outside it.
template<class T> struct C { void f(); };
template<class T> [[edg::r_first]] void C<T>::f() {}
#elif TEST_NUMBER == 9
// A static member of a class template, the attribute after its name.
template<class T> struct C { static void g(); };
C<int> c;
template<class T> void C<T>::g [[edg::r_first]] () {}
#elif TEST_NUMBER == 10
// A second declaration of an explicit specialization.
template<class T> void t();
template<> void t<int>();
template<> [[edg::r_first]] void t<int>();
#elif TEST_NUMBER == 11
// An explicit specialization of an instance that an unevaluated operand
// referenced.
template<class T> int t(T);
decltype(t(1)) x = 0;
template<> [[edg::r_first]] int t<int>(int);
#elif TEST_NUMBER == 12
// A specialization of a member of a class template is a declaration of the
// member that the class declared.
template<class T> struct C { void f(); };
template<> [[edg::r_first]] void C<int>::f() {}
#elif TEST_NUMBER == 13
// A specialization of a member template for one instance of a class template,
// whose member template does not have the attribute.
template<class T> struct C { template<class U> void m(U); };
template<> template<class U> [[edg::r_first]] void C<int>::m(U) {}
#elif TEST_NUMBER == 14
// A friend function defined in a class is the first declaration.
struct S { friend void g(S) {} };
[[edg::r_first]] void g(S);
#elif TEST_NUMBER == 15
// A friend that the instantiation of a class template declares.
template<class T> struct C { friend void g(C) {} };
C<int> c;
[[edg::r_first]] void g(C<int>);
#elif TEST_NUMBER == 16
// A friend function template that the instantiation of a class template
// declares.
template<class T> struct C { template<class U> friend void g(C, U) {} };
C<int> c;
template<class U> [[edg::r_first]] void g(C<int>, U);
#elif TEST_NUMBER == 17
// A block-scope declaration is the first declaration.
void h() { void k(); k(); }
[[edg::r_first]] void k() {}
#elif TEST_NUMBER == 18
// A function declared through a typedef of its type.
using F = void();
F f;
[[edg::r_first]] void f();
#elif TEST_NUMBER == 19
// A function with C language linkage declared again in another namespace.
namespace N1 { extern "C" void e(); }
namespace N2 { extern "C" [[edg::r_first]] void e(); }
#elif TEST_NUMBER == 20
// A qualified declaration after a using-declaration of the function.
namespace N { void q(); }
using N::q;
[[edg::r_first]] void N::q() {}
#elif TEST_NUMBER == 21
// A predeclared operator new that was used.
void g() { new int; }
[[edg::r_first]] void *operator new(decltype(sizeof(0)));
#elif TEST_NUMBER == 22
// A predeclared operator delete that was not used: the front end's own
// declaration is still the first one.
[[edg::r_first]] void operator delete(void *) noexcept;
#elif TEST_NUMBER == 23
// A constexpr function that was evaluated before the attribute (which forbids
// constant evaluation) was declared.
constexpr int c() { return 1; }
static_assert(c() == 1, "");
[[edg::r_first_noconst]] constexpr int c();
#elif TEST_NUMBER == 24
// The same for a function template.
template<class T> constexpr int c(T) { return 1; }
static_assert(c(1) == 1, "");
template<class T> [[edg::r_first_noconst]] constexpr int c(T);
#elif TEST_NUMBER == 25
// A prefix shared by two declarators: the second one redeclares.
void z();
[[edg::r_first]] void y(), z();
#elif TEST_NUMBER == 26
// The first declarator of a shared prefix redeclares: it has the one error, and
// the second one, whose first declaration this is, has the attribute.
void z();
[[edg::r_first]] void z(), y();
[[edg::r_first]] void y();
#elif TEST_NUMBER == 27
// An attribute that also must match: the first declaration does not have it
// (the error is not the one of a mismatch).
void f();
[[edg::r_first_pre(true)]] void f();
#elif TEST_NUMBER == 28
// One of two attributes of a list is flagged.
[[edg::r_fn]] void d();
[[edg::r_fn, edg::r_first]] void d();
#elif TEST_NUMBER == 29
// The attribute named with a using prefix.
void f();
[[using edg: r_first]] void f();
#elif TEST_NUMBER == 30
// A definition outside its class of a member that another class also declares
// a friend.
struct S { void m(); };
struct T { friend void S::m(); };
[[edg::r_first]] void S::m() {}
#elif TEST_NUMBER == 31
// A function with C language linkage declared again in another namespace:
// GNU mode has a routine for each, and they are one function.
namespace N1 { extern "C" void e(); }
namespace N2 { extern "C" [[edg::r_first]] void e(); }
#elif TEST_NUMBER == 32
// The same, with constant evaluation in between.
namespace N1 { extern "C" constexpr int e() { return 1; } }
static_assert(N1::e() == 1, "");
namespace N2 { extern "C" [[edg::r_first_noconst]] constexpr int e(); }
#elif TEST_NUMBER == 33
// A builtin function that was used before it is declared.
void g() { __builtin_abs(1); }
extern "C" [[edg::r_first]] int __builtin_abs(int);
#elif TEST_NUMBER == 34
// A builtin function that was not used: the predeclaration is the first
// declaration.
extern "C" [[edg::r_first]] unsigned __builtin_bswap32(unsigned);
#endif /* TEST_NUMBER */

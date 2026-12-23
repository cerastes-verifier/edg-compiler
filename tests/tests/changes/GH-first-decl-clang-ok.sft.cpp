//type:fp
//options_all:--c++20 --clang_version=210108
//remark:[GH #?] A registered attribute that has to be on the first declaration of a function (RAF_FIRST_DECLARATION)
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
//cases:5
//match_regex:\A(?![\s\S]*error)
// 12/23/26  [GH #?]
//
// GH-first-decl-ok and GH-first-decl-gnu-ok in clang mode.
#if TEST_NUMBER == 1
// Namespace functions, members and templates.
[[edg::r_first]] void a();
void a();
[[edg::r_first]] void a() {}
struct S {
  [[edg::r_first]] void m();
  [[edg::r_first]] static void s();
  [[edg::r_first]] S();
  [[edg::r_first]] ~S();
  [[edg::r_first]] bool operator==(const S &) const = default;
};
[[edg::r_first]] void S::m() {}
void S::s() {}
S::S() {}
[[edg::r_first]] S::~S() {}
template<class T> [[edg::r_first]] void t(T);
void ut() { t(1); }
template<class T> [[edg::r_first]] void t(T) {}
struct D { template<class U> [[edg::r_first]] void m(U); };
template<class U> void D::m(U) {}
template<class T> struct C {
  [[edg::r_first]] void f();
  [[edg::r_first]] static int g();
  template<class U> [[edg::r_first]] void m(U);
};
template<class T> void C<T>::f() {}
template<class T> [[edg::r_first]] int C<T>::g() { return 1; }
void uc() { C<int> c; c.f(); c.m(1); C<char>::g(); }
template<> [[edg::r_first]] void C<long>::f() {}
template<> template<class U> void C<short>::m(U) {}
template<> template<> [[edg::r_first]] void C<char>::m<int>(int) {}
#elif TEST_NUMBER == 2
// Explicit specializations: the first declaration of a specialization of a
// template without the attribute, and specializations of a template with it.
template<class T> void u();
template<> [[edg::r_first]] void u<int>();
template<> [[edg::r_first]] void u<int>() {}
template<class T> [[edg::r_first]] void x();
template<> [[edg::r_first]] void x<int>();
template<> void x<char>() {}
template<> [[edg::r_first]] void x<char>();
struct E {
  template<class T> void f();
  template<> [[edg::r_first]] void f<int>() {}
};
#elif TEST_NUMBER == 3
// Friends, block scope, typedefs, linkage and using-declarations.
struct F {
  [[edg::r_first]] friend void g(F) {}
};
void g(F);
[[edg::r_first]] void g(F);
template<class T> struct G;
[[edg::r_first]] void h(G<int> *);
template<class T> struct G { friend void h(G *) {} };
G<int> gi;
void bs() { [[edg::r_first]] void k(); k(); }
[[edg::r_first]] void k() {}
[[edg::r_first]] void k2();
void bs2() { void k2(); k2(); }
using FT = void();
[[edg::r_first]] FT z;
void z();
[[edg::r_first]] void z() {}
namespace N1 { extern "C" [[edg::r_first]] void e(); }
namespace N2 { extern "C" [[edg::r_first]] void e(); }
namespace N3 { [[edg::r_first]] void q(); }
using N3::q;
[[edg::r_first]] void N3::q() {}
#elif TEST_NUMBER == 4
// Shared prefixes, other positions, attributes that also must match and
// forbid constant evaluation, and the name of a predeclared entity's overload.
[[edg::r_first]] void p1(), p2();
[[edg::r_first]] void p1(), p3();
void id [[edg::r_first]] ();
void id [[edg::r_first]] () {}
[[using edg: r_first]] void uu();
[[edg::r_first]] void uu();
[[edg::r_first_pre(true)]] void mm();
[[edg::r_first_pre(true)]] void mm();
void mm() {}
[[edg::r_first_pre(true)]] void pa();
[[edg::r_first_pre(true)]] void pa(), pb();
[[edg::r_first_pre(true)]] void pb();
[[edg::r_first_noconst]] constexpr int c() { return 1; }
constexpr int c();
int uc() { return c(); }
[[edg::r_first]] void *operator new(decltype(sizeof(0)), void *) noexcept;
int f(int);
[[edg::r_first]] int f(char);
int gf(int);
[[edg::r_first]] int gf(double);
#elif TEST_NUMBER == 5
// Functions with C language linkage in two namespaces.
namespace N1 { extern "C" [[edg::r_first]] void e(); }
namespace N2 { extern "C" [[edg::r_first]] void e(); }
namespace N3 { extern "C" void e(); }
namespace N4 { extern "C" [[edg::r_first]] void e(); }
#endif /* TEST_NUMBER */

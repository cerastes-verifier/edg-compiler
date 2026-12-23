//type:fp
//options:--c++20:--c++20 --gnu_version=150000:--c++20 --clang_version=210108
//remark:[GH #?] A registered attribute that takes places of incomplete type (RAF_INCOMPLETE_PLACE_OPERANDS)
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
//cases:3
//match_regex:\A(?![\s\S]*error)
// 12/23/26  [GH #?]
//
// The accepted uses in C++ (see GH-incomplete-place-c-ok).
extern "C" bool owns(...) noexcept;
struct w;
w &ref();
void f(w *p) [[edg::r_place(owns(*p))]];
typedef void callback(w *p) [[edg::r_tplace(owns(*p))]];
void g(w &r, const w &c)
    [[edg::r_place(owns(r) && owns(c) && owns(ref()))]];
w *h() [[edg::r_place_post(res, owns(*res))]];
// Other functions with an ellipsis.
struct F {
  bool operator()(...) const;
  bool m(int, ...) const;
} obj;
struct X { X(...); operator bool() const; };
bool (*fp)(...);
void i(w *p)
    [[edg::r_place(obj(*p) && obj.m(1, *p) && fp(*p) && X(*p))]];
union u;
namespace N { void j(const volatile u *p) [[edg::r_place(owns(*p))]]; }
// The class of a member function is incomplete in the class.
struct S {
  void m() [[edg::r_place(owns(*this))]];
  void m2(S &o) [[edg::r_place(owns(*this) && owns(o))]];
  static void s(S *p) [[edg::r_place(owns(*p))]];
  void defined() [[edg::r_place(owns(*this))]] {}
  int n;
};
void S::m() [[edg::r_place(owns(*this))]] {}
void S::m2(S &o) [[edg::r_place(owns(*this) && owns(o))]] {}
void S::s(S *p) [[edg::r_place(owns(*p))]] {}
// What the class turns out to be does not matter: it is not passed anywhere.
struct w {
  w();
  w(const w &) = delete;
  virtual void v() = 0;
  int n;
};
union u { int n; };
void f(w *p) [[edg::r_place(owns(*p))]] {}
// A constexpr or consteval function is not evaluated for such a place.
constexpr bool ce(...) { return false; }
consteval bool cv(...) { int *q = nullptr; return *q != 0; }
struct v;
void k(v *p) [[edg::r_place(ce(*p) && cv(*p))]];
struct v { int n; };

//type:fn
//options:--c++20:--c++20:--c++20:--c++20:--c++20:--c++20:--c++20 --gnu_version=150000
//remark:[GH #?] A registered attribute that has to be on the first declaration of a function (RAF_FIRST_DECLARATION)
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
//cases:7
//match_regex:(line 19: error: attribute\s+"edg::r_first_noconst"\s+did\s+not\s+appear\s+on\s+original\s+declaration|line 24: error: attribute\s+"edg::r_first_noconst"\s+did\s+not\s+appear\s+on\s+original\s+declaration|line 30: error: attribute\s+"edg::r_first_noconst"\s+did\s+not\s+appear\s+on\s+original\s+declaration|line 35: error: attribute\s+"edg::r_first_noconst"\s+did\s+not\s+appear\s+on\s+original\s+declaration|line 43: error: attribute\s+"edg::r_first_noconst"\s+did\s+not\s+appear\s+on\s+original\s+declaration|line 48: error: attribute\s+"edg::r_first"\s+did\s+not\s+appear\s+on\s+original\s+declaration|line 53: error: attribute\s+"edg::r_first"\s+did\s+not\s+appear\s+on\s+original\s+declaration)
//match_regex:^1 error detected
// 12/23/26  [GH #?]
//
// More paths to a redeclaration that adds the attribute of GH-first-decl.  The
// last case is a false error: in GNU mode each version of a function with
// target attributes is a routine of its own that the first one does not reach,
// so a later version cannot have the attribute even though the first has it.
#if TEST_NUMBER == 1
// Declared at file scope without the attribute, evaluated, then declared with
// it at block scope.
constexpr int f() { return 1; }
static_assert(f() == 1);
void g() { [[edg::r_first_noconst]] constexpr int f(); }
#elif TEST_NUMBER == 2
// The same, with the function hidden by a local variable.
constexpr int f() { return 1; }
static_assert(f() == 1);
void g() { int f = 0; { [[edg::r_first_noconst]] extern constexpr int f(); } (void)f; }
#elif TEST_NUMBER == 3
// An explicit specialization in a class of an instance that was referenced.
struct S {
  template<class T> static constexpr int f(T) { return 1; }
  typedef decltype(f(1)) X;
  template<> [[edg::r_first_noconst]] constexpr int f<int>(int) { return 2; }
};
#elif TEST_NUMBER == 4
// A friend definition with the attribute in a class template that is
// instantiated after a declaration without it.
template<class T> struct A { [[edg::r_first_noconst]] friend constexpr int ff(A<int>*) { return 1; } };
constexpr int ff(A<int>*);
constexpr bool b = noexcept(ff(nullptr));
A<int> a;
#elif TEST_NUMBER == 5
// A member of a partial specialization.
template<class T> struct S;
template<class T> struct S<T*> { constexpr int m() const; };
template<class T> [[edg::r_first_noconst]] constexpr int S<T*>::m() const { return 1; }
#elif TEST_NUMBER == 6
// An inline function.
inline int f() { return 1; }
int g() { return f(); }
[[edg::r_first]] extern int f();
#elif TEST_NUMBER == 7
// GNU function multiversioning, both versions with the attribute: the false
// error.
[[edg::r_first]] __attribute__((target("default"))) void mv() {}
[[edg::r_first]] __attribute__((target("avx2"))) void mv() {}
#endif /* TEST_NUMBER */

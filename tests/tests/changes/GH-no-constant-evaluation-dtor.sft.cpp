//type:fn
//options_all:--c++20
//cases:6
//remark:[GH #?] A virtual destructor whose override has the flag RAF_NO_CONSTANT_EVALUATION is not evaluated at compile time
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
//match_regex:(line 17: error: expression\s+must\s+have\s+a\s+constant\s+value|line 24: error: expression\s+must\s+have\s+a\s+constant\s+value|line 52: error: expression\s+must\s+have\s+a\s+constant\s+value|line 59: error: expression\s+must\s+have\s+a\s+constant\s+value|line 66: error: expression\s+must\s+have\s+a\s+constant\s+value|line 72: error: expression\s+must\s+have\s+a\s+constant\s+value)
//match_regex:note: cannot\s+call\s+function\s+"D::~D"[^\n]*\s+in\s+a\s+constant\s+expression:\s+an\s+attribute\s+of\s+the\s+function\s+does\s+not\s+allow\s+it
//match_regex:^1 error detected
// 12/23/26  [GH #?]
//
// The destructor that a virtual call is dispatched to is checked, as the
// destructor that the call named is (see GH-no-constant-evaluation).
#if TEST_NUMBER == 1
struct B { constexpr virtual ~B() {} };
struct D : B { [[edg::r_noconst]] constexpr ~D() {} };
constexpr int f() { D *p = new D; B *b = p; delete b; return 0; }
int a[f() + 1];
#elif TEST_NUMBER == 2
// The same, from a static_assert, through an intermediate class.
struct B { constexpr virtual ~B() {} };
struct C : B {};
struct D : C { [[edg::r_noconst]] constexpr ~D() {} };
constexpr bool f() { B *b = new D; delete b; return true; }
static_assert(f());
#elif TEST_NUMBER == 3
// An explicit destructor call through the base.
typedef decltype(sizeof(0)) size_t;
inline void *operator new(size_t, void *p) noexcept { return p; }
inline void operator delete(void *, void *) noexcept {}
namespace std {
template <class T> struct allocator {
  constexpr T *allocate(size_t n) {
    return static_cast<T *>(::operator new(n * sizeof(T)));
  }
  constexpr void deallocate(T *p, size_t) { ::operator delete(p); }
};
template <class T> constexpr T *construct_at(T *p) {
  return ::new (static_cast<void *>(p)) T();
}
}
struct B { constexpr virtual ~B() {} };
struct D : B { [[edg::r_noconst]] constexpr ~D() {} };
constexpr int f() {
  std::allocator<D> al;
  D *p = al.allocate(1);
  std::construct_at(p);
  B *b = p;
  b->~B();
  al.deallocate(p, 1);
  return 0;
}
int a[f() + 1];
#elif TEST_NUMBER == 4
// Delete through the second base of a class.
struct A { int x = 0; };
struct B { constexpr virtual ~B() {} };
struct D : A, B { [[edg::r_noconst]] constexpr ~D() {} };
constexpr int f() { B *b = new D; delete b; return 0; }
int a[f() + 1];
#elif TEST_NUMBER == 5
// The override is defined outside its class, with the attribute there only.
struct B { constexpr virtual ~B() {} };
struct D : B { constexpr ~D(); };
[[edg::r_noconst]] constexpr D::~D() {}
constexpr int f() { B *b = new D; delete b; return 0; }
int a[f() + 1];
#elif TEST_NUMBER == 6
// A constant variable whose initializer deletes through the base.
struct B { constexpr virtual ~B() {} };
struct D : B { [[edg::r_noconst]] constexpr ~D() {} };
constexpr int f() { B *b = new D; delete b; return 0; }
constexpr int k = f();
#endif /* TEST_NUMBER */

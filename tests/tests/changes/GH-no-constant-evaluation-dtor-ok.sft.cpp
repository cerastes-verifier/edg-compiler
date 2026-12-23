//type:fp
//options_all:--c++20
//remark:[GH #?] A virtual destructor without the flag RAF_NO_CONSTANT_EVALUATION is evaluated at compile time as before
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
//match_regex:\A(?![\s\S]*error)
// 12/23/26  [GH #?]
//
// See GH-no-constant-evaluation-dtor.  A virtual destructor call that is
// dispatched to a destructor without the flag is evaluated, also where a
// destructor of another class of the hierarchy has the flag, and a destructor
// that has the flag is run at run time.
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
// The override lacks the attribute that a sibling's destructor has.
struct B { constexpr virtual ~B() {} };
struct D : B { constexpr ~D() {} };
struct E : B { [[edg::r_noconst]] constexpr ~E() {} };
constexpr bool by_delete() { B *b = new D; delete b; return true; }
static_assert(by_delete());
constexpr bool by_call() {
  std::allocator<D> al;
  D *p = al.allocate(1);
  std::construct_at(p);
  B *b = p;
  b->~B();
  al.deallocate(p, 1);
  return true;
}
static_assert(by_call());
// A destructor of the flag that is not evaluated, run at run time.
void run_time(B *b) { delete b; }
void run_time_local() { E e; }
decltype(sizeof(E)) n = sizeof(E);

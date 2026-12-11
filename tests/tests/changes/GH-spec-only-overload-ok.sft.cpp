//type:fp
//options_all:--c++20 --instantiate=used
//remark:[GH #?] What stays accepted of the sets of overloads
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
//cases:2
//match_regex:\A(?![\s\S]*error)
// 12/11/26  [GH #?]
//
// A set of spec-only functions in spec-only code, and sets that have a function of the program (the rule is about the
// sets of spec-only functions alone: a real function that overload resolution selects from a mixed set is the one that
// the program without the spec-only code selects).

struct Tag { };
struct Tag2 { };
constexpr int h(long) { return 1; }

#if TEST_NUMBER == 1
namespace N1 {
  [[edg::r_ghost(void h(Tag t) { })]];
  [[edg::r_ghost(void h(Tag2 t) { })]];
  [[edg::r_ghost(void user(int n) { h(Tag()); h(Tag2()); })]];
  void f1() {
    [[edg::r_ghost(h(Tag()))]];
    [[edg::r_ghost(user(1))]];
  }
}
#elif TEST_NUMBER == 2
namespace N2 {
  constexpr int h(long) { return 1; }
  [[edg::r_ghost(void h(Tag t) { })]];
  constexpr int f2() { return h(1L); }
  static_assert(f2() == 1);
  template <class T> concept C2 = requires(T t) { h(t); };
  static_assert(C2<long>);
}
#endif

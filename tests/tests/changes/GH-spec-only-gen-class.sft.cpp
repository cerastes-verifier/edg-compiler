//type:rp
//options_all:--c++20
//remark:[GH #?] A spec-only variable of a class type with constructors is not in the code that the back ends generate
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
// 12/11/26  [GH #?]
//
// The class has constructors that are declared and never defined, and no destructor of its own.  A ghost local, a
// ghost variable and a lemma argument of that type are not in the program that the generating back ends (the one
// for C and the one for C++) write: they would not link if they were (the constructors have no definition), and
// the lemma writes the variable sink, so the program that is generated returns zero only without them.

int sink = 0;
template <class T>
class seq {
public:
  seq();
  template <class... U> explicit seq(U... elems);
  seq operator+(seq) const;
  int size() const;
};
[[edg::r_ghost(void bad(seq<int> s, int n) { sink = n; })]];
[[edg::r_ghost(seq<int> gv = seq<int>(1, 2))]];
namespace N {
  [[edg::r_ghost(seq<int> nv)]];
}
int f(int x) {
  [[edg::r_ghost(seq<int> a)]];
  [[edg::r_ghost(seq<int> b = seq<int>(x, 2))]];
  [[edg::r_ghost(seq<int> c = a + b)]];
  [[edg::r_ghost(bad(c, 5))]];
  [[edg::r_ghost(bad(seq<int>(3), 6))]];
  int ord = 0;
  for (int i = 0; i < x; ++i) {
    [[edg::r_ghost(seq<int> k = seq<int>(i))]];
    ord += i + 1;
  }
  return ord;
}
int main() {
  return f(3) == 6 && sink == 0 ? 0 : 1;
}

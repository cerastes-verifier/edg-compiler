//type:fp
//options_all:--c++20
//remark:[GH #?] Predicates of a registered attribute that convert in the instance
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
//match_regex:\A(?![\s\S]*error)
// 12/23/26  [GH #?]
//
// See GH-predicate-instance: nothing is reported where the conversion is
// valid, also where access to it depends on the scope of the declaration.
struct E { explicit operator bool() const; };
struct B { explicit operator bool() const; };
struct D : B {};
struct F { template <class T> operator T() const; };

template <class T> void q(T x) [[edg::r_pre(x)]] {}
template <class T> void cmp(T x) [[edg::r_pre(x > 0), edg::r_pre2(!x)]] {}
// Redeclared with the same predicate (RAF_MUST_MATCH).
template <class T> void again(T x) [[edg::r_pre(x)]];
template <class T> void again(T x) [[edg::r_pre(x)]] {}

class P {
  explicit operator bool() const;
  template <class T> friend void with_friend(T x) [[edg::r_pre(x)]] {}

public:
  template <class T> void member(T x) [[edg::r_pre(x)]] {}
  void call() { member(*this); with_friend(*this); }
};

template <class T> struct S {
  void m(T x) [[edg::r_pre(x)]] {}
  template <class U> void n(T x, U y) [[edg::r_pre(x), edg::r_pre2(y)]] {}
};

void g() {
  q(true);
  q(1.0);
  q(E{});
  q(D{});
  q(F{});
  cmp(1);
  again(1);
  S<double> s;
  s.m(1.0);
  s.n(2.0, 3.0f);
  S<bool> t;
  t.n(true, 1);
  P p;
  p.call();
}

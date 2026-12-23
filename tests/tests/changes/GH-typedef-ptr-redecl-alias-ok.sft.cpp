//type:fp
//options_all:--c++20
//remark:[GH #?] An alias template declared again with equivalent attributes of a function type
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
// 12/23/26  [GH #?]
//
// The same attributes in another spelling are the same, and types without
// them can be declared again as before.

typedef int F(int x) [[edg::r_tpre(x > 0)]];
typedef int H(int y) [[edg::r_tpre(y > 0)]];
template<class U> concept Any = true;
template<class U> using A1 = F *;
template<class U> using A1 = F *;
template<class U> using A2 = F *;
template<class U> using A2 = H *;
template<class U> using A3 = int (*)(U);
template<class U> using A3 = int (*)(U);
template<class U> using A4 = void (*)(U, F *);
template<class V> using A4 = void (*)(V, H *);
template<class U> using A5 = typename U::X (*)(F *);
template<class U> using A5 = typename U::X (*)(H *);
template<int N> using A6 = F *[N];
template<int M> using A6 = H *[M];
template<class U> using A7 = F U::*;
template<class U> using A7 = H U::*;
template<class U> using A8 = decltype(U()) (*)(F *);
template<class U> using A8 = decltype(U()) (*)(F *);
template<class U> requires Any<U> using A9 = F *;
template<class U> requires Any<U> using A9 = H *;
struct C {
  template<class U> using A = F *;
  template<class U> using A = H *;
};
template<class P, class Q> struct W {};
// Without attributes, as before.
template<class U> using B1 = W<U, int (*)(int)>;
template<class U> using B1 = W<U, int (*)(int)>;
A1<int> a1;
A2<int> a2;
A3<int> a3;
B1<int> b1;

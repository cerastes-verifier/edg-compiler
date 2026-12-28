//type:fp
//options:--c++20 -w
//remark:[GH #?] The search for a kept operand does not ask for a function scope
//
// A constant made in file scope is searched for a sizeof or alignof whose
// operand was kept in a function's memory region, and the function scope is
// asked for only when one is found.  It cannot be asked for in the scope of an
// alias template that is a member of a class, where this stopped with an
// internal error.
// 12/28/26  [GH #?]

template <class T> struct G {
  template <class U> using a1 = U[411];
  template <class U> using a2 = U[3][4];
  template <int N> using a3 = T[N + 3];
  template <class U> using a4 = T[sizeof(int) * 2];
  template <class U> using a5 = U (*)[3];
  template <class U> using a6 = U (&)[sizeof(U) + sizeof(int)];
  template <class... U> using a7 = int[sizeof...(U) + 1];
  template <class U> using a8 = U[sizeof(T) + 1];
  struct In {
    template <class U> using a9 = U[411];
    template <class U> using a10 = T[sizeof(int) * 2];
  };
  template <class U> struct M {
    template <class V> using a11 = V[2 + 3];
  };
};
template <class T> struct G<T *> {
  template <class U> using b1 = U[411];
};
template <> struct G<void> {
  template <class U> using c1 = U[411];
};

void use(char (&arr)[sizeof(char) + sizeof(int)]) {
  G<int>::a1<int> v1;
  G<int>::a2<char> v2;
  G<int>::a3<2> v3;
  G<char>::a4<int> v4;
  G<int>::a5<char> p5 = nullptr;
  G<int>::a6<char> r6 = arr;
  G<int>::a7<int, char> v7;
  G<int>::a8<char> v8;
  G<int>::In::a9<int> v9;
  G<int>::In::a10<int> v10;
  G<int>::M<int>::a11<int> v11;
  G<int *>::b1<int> w1;
  G<void>::c1<int> x1;
}

// The same templates, substituted where a function has local entities of which
// a sizeof keeps the operand.
void local(int n) {
  int x = 0;
  struct L {
    char g[sizeof(x)];
    G<int>::a8<L> *m;
    G<char[sizeof(n)]>::In::a10<int> h;
    G<int>::a5<char[sizeof(x)]> r = nullptr;
  } l;
  G<L>::a1<L> *p = nullptr;
  G<L>::a4<L> *q = nullptr;
  G<int>::a3<sizeof(x)> y;
  G<char[sizeof(x)]>::a8<char[sizeof(n)]> z;
  enum { E = sizeof(G<int>::a1<char[sizeof(x)]>) + sizeof(x) };
  static_assert(sizeof(G<L>::a1<L>) == 411 * sizeof(L), "");
}

template <class T> struct H {
  template <class U> using al = char[sizeof(U{}) + sizeof(T)];
  template <class U> using bl = decltype(sizeof(U{} + T{}));
  template <class U> static void f() {
    int x = 0;
    struct L {
      char g[sizeof(x)];
      al<decltype(x)> h;
      bl<decltype(x)> i;
    } l;
    typename H<decltype(l.h)>::template al<int> *p = nullptr;
    enum E : int { a = sizeof(al<decltype(x)>), b = sizeof(x) };
  }
};
void use2() {
  H<int>::f<char>();
  H<long>::al<int> a;
}

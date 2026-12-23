//type:fn
//options_all:--c++20
//remark:[GH #?] An alias template declared again with other attributes of a function type
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
//cases:12
//match_regex:(line 19: error: attribute\s+"edg::r_tpre"\s+does\s+not\s+match\s+the\s+attributes\s+of\s+an\s+earlier\s+declaration\s+the\s+other\s+declaration\s+is\s+at\s+line\s+18\b|line 23: error: attribute\s+"edg::r_tpre"\s+does\s+not\s+match\s+the\s+attributes\s+of\s+an\s+earlier\s+declaration\s+the\s+other\s+declaration\s+is\s+at\s+line\s+22\b|line 27: error: attribute\s+"edg::r_tpre"\s+does\s+not\s+match\s+the\s+attributes\s+of\s+an\s+earlier\s+declaration\s+the\s+other\s+declaration\s+is\s+at\s+line\s+26\b|line 13: error: attribute\s+"edg::r_tpre"\s+does\s+not\s+match\s+the\s+attributes\s+of\s+an\s+earlier\s+declaration\s+the\s+other\s+declaration\s+is\s+at\s+line\s+30\b|line 35: error: attribute\s+"edg::r_tpre"\s+does\s+not\s+match\s+the\s+attributes\s+of\s+an\s+earlier\s+declaration\s+the\s+other\s+declaration\s+is\s+at\s+line\s+13\b|line 39: error: attribute\s+"edg::r_tpre"\s+does\s+not\s+match\s+the\s+attributes\s+of\s+an\s+earlier\s+declaration\s+the\s+other\s+declaration\s+is\s+at\s+line\s+38\b|line 44: error: attribute\s+"edg::r_tpre"\s+does\s+not\s+match\s+the\s+attributes\s+of\s+an\s+earlier\s+declaration\s+the\s+other\s+declaration\s+is\s+at\s+line\s+42\b|line 48: error: attribute\s+"edg::r_tpre"\s+does\s+not\s+match\s+the\s+attributes\s+of\s+an\s+earlier\s+declaration\s+the\s+other\s+declaration\s+is\s+at\s+line\s+47\b|line 53: error: attribute\s+"edg::r_tpre"\s+does\s+not\s+match\s+the\s+attributes\s+of\s+an\s+earlier\s+declaration\s+the\s+other\s+declaration\s+is\s+at\s+line\s+52\b|line 59: error: attribute\s+"edg::r_tpre"\s+does\s+not\s+match\s+the\s+attributes\s+of\s+an\s+earlier\s+declaration\s+the\s+other\s+declaration\s+is\s+at\s+line\s+58\b|line 66: error: attribute\s+"edg::r_tpre"\s+does\s+not\s+match\s+the\s+attributes\s+of\s+an\s+earlier\s+declaration\s+the\s+other\s+declaration\s+is\s+at\s+line\s+65\b|line 70: error: attribute\s+"edg::r_tpre"\s+does\s+not\s+match\s+the\s+attributes\s+of\s+an\s+earlier\s+declaration\s+the\s+other\s+declaration\s+is\s+at\s+line\s+69\b)
//match_regex:^1 error detected in the compilation of
// 12/23/26  [GH #?]
//
// An alias template keeps the type of its first declaration as a typedef
// does, so the same attributes are required.

typedef int F(int x) [[edg::r_tpre(x > 0)]];
typedef int G(int x) [[edg::r_tpre(x > 1)]];

#if TEST_NUMBER == 1
// The contract comes second.
template<class U> using A = int (*)(int);
template<class U> using A = F *;
#elif TEST_NUMBER == 2
// The contract comes first.
template<class U> using A = F *;
template<class U> using A = int (*)(int);
#elif TEST_NUMBER == 3
// Both have contracts, which differ.
template<class U> using A = F *;
template<class U> using A = G *;
#elif TEST_NUMBER == 4
// Function types, the contract second: the error is at the attribute.
template<class U> using A = int(int);
template<class U> using A = F;
#elif TEST_NUMBER == 5
// Function types, the contract first: the note is at the attribute.
template<class U> using A = F;
template<class U> using A = int(int);
#elif TEST_NUMBER == 6
// Dependent types.
template<class U> using A = U (*)(F *);
template<class U> using A = U (*)(int (*)(int));
#elif TEST_NUMBER == 7
// Three declarations: the third differs from the first.
template<class U> using A = F *;
template<class U> using A = F *;
template<class U> using A = int (*)(int);
#elif TEST_NUMBER == 8
// A namespace that is opened again.
namespace N { template<class U> using A = int (*)(int); }
namespace N { template<class U> using A = F *; }
#elif TEST_NUMBER == 9
// A member alias template.
struct C {
template<class U> using A = int (*)(int);
template<class U> using A = F *;
};
#elif TEST_NUMBER == 10
// A member alias template of a class template that is instantiated.
template<class V> struct C {
template<class U> using A = int (*)(int);
template<class U> using A = F *;
};
C<int> x;
#elif TEST_NUMBER == 11
// A constrained alias template.
template<class U> concept Any = true;
template<class U> requires Any<U> using A = int (*)(int);
template<class U> requires Any<U> using A = F *;
#elif TEST_NUMBER == 12
// A non-type template parameter.
template<int N> using A = int (*[N])(int);
template<int N> using A = F *[N];
#endif

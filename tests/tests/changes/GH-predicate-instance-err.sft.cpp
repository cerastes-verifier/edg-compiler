//type:fn
//options_all:--c++20
//cases:5
//remark:[GH #?] A predicate of a registered attribute that cannot be converted to bool in the instance is a substitution error
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
//match_regex:(line 15: error: bad\s+attribute\s+argument\s+substitution|line 20: error: bad\s+attribute\s+argument\s+substitution|line 25: error: bad\s+attribute\s+argument\s+substitution|line 30: error: bad\s+attribute\s+argument\s+substitution|line 35: error: bad\s+attribute\s+argument\s+substitution)
// 12/23/26  [GH #?]
//
// See GH-predicate-instance.  A conversion to bool that fails in the instance
// is the substitution error (the front end also diagnoses the conversion
// where it declares the instance).
#if TEST_NUMBER == 1
// A class without a conversion.
struct N {};
template <class T> void q(T x) [[edg::r_pre(x)]] {}
void g() { q(N{}); }
#elif TEST_NUMBER == 2
// The address of the instance.
struct N {};
template <class T> void q(T x) [[edg::r_pre(x)]] {}
void g() { auto p = &q<N>; }
#elif TEST_NUMBER == 3
// A private conversion function.
class P { explicit operator bool() const; };
template <class T> void q(T x) [[edg::r_pre(x)]] {}
void g() { q(P{}); }
#elif TEST_NUMBER == 4
// A deleted conversion function.
struct D { operator bool() const = delete; };
template <class T> void q(T x) [[edg::r_pre(x)]] {}
void g() { q(D{}); }
#elif TEST_NUMBER == 5
// A scoped enumeration.
enum class En { a };
template <class T> void q(T x) [[edg::r_pre(x)]] {}
void g() { q(En::a); }
#endif /* TEST_NUMBER */

//type:fp
//options_all:--c++20 --il_display
//remark:[GH #?] A predicate of a registered attribute that is dependent in a template is converted to bool in the instance
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
//require:DO_IL_LOWERING 1
//match_regex:operation\.kind:\s+eok_bool_cast\s+operation\.type_kind:\s+tk_float
//match_regex:operation\.kind:\s+eok_bool_cast\s+operation\.type_kind:\s+tk_pointer
//match_regex:operation\.kind:\s+eok_bool_cast\s+operation\.type_kind:\s+tk_integer
//match_regex:is_conversion_call:\s+TRUE
// 12/23/26  [GH #?]
// An argument of a registered attribute whose parameter is a predicate (the
// "b" of the signature, as in the test attribute edg::r_pre) was scanned while
// it was dependent and so not converted to bool.  In the instance it is, as at
// an argument that was never dependent.  The IL listing shows the conversion
// of a double, a pointer, an int and a class with a conversion function (and
// no other instance has these).
struct E { explicit operator bool() const; };

template <class T> void of_double(T x) [[edg::r_pre(x)]] {}
template <class T> void of_pointer(T *x) [[edg::r_pre(x)]] {}
template <int N> int of_nontype(int x) [[edg::r_post(res, res + N)]] {
  return x;
}
template <class T> struct S {
  void m(T x) [[edg::r_pre(x)]] {}
};

void g() {
  of_double(1.0);
  int i = 0;
  of_pointer(&i);
  of_nontype<2>(1);
  S<E> s;
  s.m(E{});
}

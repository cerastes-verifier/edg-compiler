//type:fn
//options_all:--c++20
//remark:[GH #?] Spec-only code cannot be in a constexpr or consteval function or in a lambda
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
//cases:8
//match_regex:line 19: error:\s+the\s+spec\-only\s+code\s+of\s+attribute\s+"edg::r_ghost"\s+cannot\s+be\s+in\s+a\s+constexpr|line 26: error:\s+the\s+spec\-only\s+code\s+of\s+attribute\s+"edg::r_ghost"\s+cannot\s+be\s+in\s+a\s+constexpr|line 35: error:\s+the\s+spec\-only\s+code\s+of\s+attribute\s+"edg::r_ghost"\s+cannot\s+be\s+in\s+a\s+constexpr|line 43: error:\s+the\s+spec\-only\s+code\s+of\s+attribute\s+"edg::r_ghost"\s+cannot\s+be\s+in\s+a\s+constexpr|line 50: error:\s+the\s+spec\-only\s+code\s+of\s+attribute\s+"edg::r_ghost"\s+cannot\s+be\s+in\s+a\s+constexpr|line 58: error:\s+the\s+spec\-only\s+code\s+of\s+attribute\s+"edg::r_ghost"\s+cannot\s+be\s+in\s+a\s+constexpr|line 68: error:\s+the\s+spec\-only\s+code\s+of\s+attribute\s+"edg::r_ghost"\s+cannot\s+be\s+in\s+a\s+constexpr|line 78: error:\s+the\s+spec\-only\s+code\s+of\s+attribute\s+"edg::r_ghost"\s+cannot\s+be\s+in\s+a\s+constexpr
//match_regex:^1 error detected in the compilation
// 12/11/26  [GH #?]
//
// Constant evaluation executes the statements of a constexpr or consteval function, and of a lambda (its call operator
// is constexpr when it can be): the spec-only code in such a body would be executed, and change what the real code
// means (a value, a constant expression, a requires-expression), while the program that is compiled without the
// spec-only code does not have it.  Every case has its own error at its own line (the static assertions that follow
// are true of the program without the spec-only code).

#if TEST_NUMBER == 1
// A constexpr function.
constexpr int cf1(int x) {
  [[edg::r_ghost(x = 5)]]; //!re the\s+spec\-only\s+code\s+of\s+attribute\s+"edg::r_ghost"\s+cannot\s+be\s+in\s+a\s+constexpr
  return x;
}
static_assert(cf1(1) == 1);
#elif TEST_NUMBER == 2
// A consteval function.
consteval int cf2(int x) {
  [[edg::r_ghost(x = 5)]]; //!re the\s+spec\-only\s+code\s+of\s+attribute\s+"edg::r_ghost"\s+cannot\s+be\s+in\s+a\s+constexpr
  return x;
}
constexpr int r2 = cf2(1);
static_assert(r2 == 1);
#elif TEST_NUMBER == 3
// A constexpr member function.
struct S3 {
  constexpr int m(int y) {
    [[edg::r_ghost(y = 5)]]; //!re the\s+spec\-only\s+code\s+of\s+attribute\s+"edg::r_ghost"\s+cannot\s+be\s+in\s+a\s+constexpr
    return y;
  }
};
static_assert(S3().m(1) == 1);
#elif TEST_NUMBER == 4
// A lambda: its call operator is implicitly constexpr.
constexpr auto l4 = [](int x) {
  [[edg::r_ghost(x = 5)]]; //!re the\s+spec\-only\s+code\s+of\s+attribute\s+"edg::r_ghost"\s+cannot\s+be\s+in\s+a\s+constexpr
  return x;
};
static_assert(l4(1) == 1);
#elif TEST_NUMBER == 5
// A lambda with constexpr.
constexpr auto l5 = [](int x) constexpr {
  [[edg::r_ghost(x = 5)]]; //!re the\s+spec\-only\s+code\s+of\s+attribute\s+"edg::r_ghost"\s+cannot\s+be\s+in\s+a\s+constexpr
  return x;
};
static_assert(l5(1) == 1);
#elif TEST_NUMBER == 6
// A lambda in a function that is not constexpr.
int f6(int x) {
  auto l = [&]() {
    [[edg::r_ghost(x = 5)]]; //!re the\s+spec\-only\s+code\s+of\s+attribute\s+"edg::r_ghost"\s+cannot\s+be\s+in\s+a\s+constexpr
    return x;
  };
  return l();
}
#elif TEST_NUMBER == 7
// A member function of a local class of a constexpr function.
constexpr int f7(int x) {
  struct L {
    constexpr int m(int y) {
      [[edg::r_ghost(y = 5)]]; //!re the\s+spec\-only\s+code\s+of\s+attribute\s+"edg::r_ghost"\s+cannot\s+be\s+in\s+a\s+constexpr
      return y;
    }
  };
  return L().m(x);
}
static_assert(f7(1) == 1);
#elif TEST_NUMBER == 8
// A lemma that is constexpr: the code in its body is still not allowed (the body is executed by constant evaluation).
[[edg::r_ghost(constexpr void lem8(int x) {
  [[edg::r_ghost(x = 5)]]; //!re the\s+spec\-only\s+code\s+of\s+attribute\s+"edg::r_ghost"\s+cannot\s+be\s+in\s+a\s+constexpr
})]];
#endif

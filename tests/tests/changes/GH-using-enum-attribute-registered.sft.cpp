//type:fn
//options_all:--c++20
//options: :--g++:--clang
//remark:[GH #?] A registered attribute before a using-enum-declaration in a class is an error
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
//cases:3
//match_regex:line 17: error:
// 12/27/26  [GH #?]
//
// An attribute that an embedding program registers must not disappear without
// a diagnostic: before a using-enum-declaration in a class it was an internal
// error, and an error must remain.  See GH-using-enum-attribute.

enum class E { a };

struct S {
  [[edg::r_first]] using enum E;                        // error
};

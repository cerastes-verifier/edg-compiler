//type:fp
//options_all:--c++20 --clang_version=210108 --no_parse_templates
//remark:[GH #?] A registered attribute that has to be on the first declaration of a function (RAF_FIRST_DECLARATION)
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
//cases:2
//match_regex:\A(?![\s\S]*error)
// 12/23/26  [GH #?]
//
// The two cases of GH-first-decl that are accepted when the body of a function
// template is not scanned where the template is defined (here because the
// option says not to parse templates).  The body is scanned where it is
// instantiated: nothing in it has been evaluated or referenced before the
// declaration with the attribute, which is then on the function when the body
// is scanned.  An instantiation before that declaration would make it the
// error.  GH-first-decl-clang-nodefer has the same texts with the body scanned
// at the definition.
#if TEST_NUMBER == 1
template<class T> void t(T);
template<class U> void g(U) { t<int>(1); }
template<> [[edg::r_first]] void t<int>(int);
#elif TEST_NUMBER == 2
template<class T> void h() { void k(); k(); }
[[edg::r_first]] void k();
#endif /* TEST_NUMBER */

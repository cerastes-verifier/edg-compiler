//type:fp
//options_all:--c++20 --clang_version=210108
//remark:[GH #?] A registered attribute that has to be on the first declaration of a function (RAF_FIRST_DECLARATION)
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
//require:FUNCTION_PROTOTYPE_INSTANTIATION_DEFERRAL_ALLOWED 1
//cases:2
//match_regex:\A(?![\s\S]*error)
// 12/23/26  [GH #?]
//
// In clang mode the prototype instantiation of a function template is
// deferred, that of a variadic template too: its body is not scanned where it
// is defined, so these declarations with the attribute are accepted (see
// GH-first-decl-clang-nodefer).
#if TEST_NUMBER == 1
template<class T> void t(T);
template<class... U> void g(U...) { t<int>(1); }
template<> [[edg::r_first]] void t<int>(int);
#elif TEST_NUMBER == 2
template<class... T> void h(T...) { void k(); k(); }
[[edg::r_first]] void k();
#endif /* TEST_NUMBER */

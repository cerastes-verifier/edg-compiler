//type:fn
//options:--c++20:--g++ --c++20
//remark:[GH #?] An attribute before a using-enum-declaration outside a class
//match_regex:line 13: error: attributes are not allowed here
//match_regex:line 15: error: attributes are not allowed here
//match_regex:2 errors detected
// 12/26/26  [GH #?]
//
// See GH-using-enum-attribute.  Outside Clang mode an attribute before a
// using-enum-declaration is an error, as before a using-declaration.

enum class E { a };
[[maybe_unused]] using enum E;                         // error
enum class F { b };
void f() { [[maybe_unused]] using enum F; }            // error

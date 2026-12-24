//type:fn
//options:--c++20:--c++17:--c++23:--c++26
//options_all:--clang_version=210108
//remark:[GH #?] A structured binding cannot be declared by spec-only code, at file or namespace scope either
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
//match_regex:line 23: error:\s+spec\-only\s+code\s+must\s+be\s+a\s+declaration\s+of\s+variables,\s+an\s+expression\s+or\s+a\s+function\s+definition
//match_regex:line 24: error:\s+spec\-only\s+code\s+must\s+be\s+a\s+declaration\s+of\s+variables,\s+an\s+expression\s+or\s+a\s+function\s+definition
//match_regex:line 25: error:\s+spec\-only\s+code\s+must\s+be\s+a\s+declaration\s+of\s+variables,\s+an\s+expression\s+or\s+a\s+function\s+definition
//match_regex:line 26: error:\s+spec\-only\s+code\s+must\s+be\s+a\s+declaration\s+of\s+variables,\s+an\s+expression\s+or\s+a\s+function\s+definition
//match_regex:line 28: error:\s+spec\-only\s+code\s+must\s+be\s+a\s+declaration\s+of\s+variables,\s+an\s+expression\s+or\s+a\s+function\s+definition
//match_regex:line 32: error:\s+spec\-only\s+code\s+must\s+be\s+a\s+declaration\s+of\s+variables,\s+an\s+expression\s+or\s+a\s+function\s+definition
//match_regex:line 35: error:\s+spec\-only\s+code\s+must\s+be\s+a\s+declaration\s+of\s+variables,\s+an\s+expression\s+or\s+a\s+function\s+definition
//match_regex:^7 errors detected in the compilation
// 12/23/26  [GH #?]
//
// The mark of spec-only code is attached to one variable.  The names of a structured binding are not marked: real code
// could name them.  In N the real function g would return the spec-only c, where a compiler that reads the spec-only
// code as nothing returns ::c.
//
int arr[2] = {1, 2};
struct P { int a; int b; };
int c = 1;
[[edg::r_ghost(auto [f1, f2] = arr)]]; //!re spec\-only\s+code\s+must\s+be\s+a\s+declaration\s+of\s+variables,\s+an\s+expression\s+or\s+a\s+function\s+definition
[[edg::r_ghost(const auto& [r1, r2] = arr)]]; //!re spec\-only\s+code\s+must\s+be\s+a\s+declaration\s+of\s+variables,\s+an\s+expression\s+or\s+a\s+function\s+definition
[[edg::r_ghost(auto&& [s1, s2] = arr)]]; //!re spec\-only\s+code\s+must\s+be\s+a\s+declaration\s+of\s+variables,\s+an\s+expression\s+or\s+a\s+function\s+definition
[[edg::r_ghost(auto [m1, m2] = P{1, 2})]]; //!re spec\-only\s+code\s+must\s+be\s+a\s+declaration\s+of\s+variables,\s+an\s+expression\s+or\s+a\s+function\s+definition
namespace N {
[[edg::r_ghost(auto [c, d] = arr)]]; //!re spec\-only\s+code\s+must\s+be\s+a\s+declaration\s+of\s+variables,\s+an\s+expression\s+or\s+a\s+function\s+definition
int g() { return c; }
}
extern "C++" {
[[edg::r_ghost(auto [l1, l2] = arr)]]; //!re spec\-only\s+code\s+must\s+be\s+a\s+declaration\s+of\s+variables,\s+an\s+expression\s+or\s+a\s+function\s+definition
}
#define BIND(x, y) [[edg::r_ghost(auto [x, y] = arr)]];
BIND(q1, q2)

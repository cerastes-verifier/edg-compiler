//type:fn
//options_all:--c++20
//remark:[GH #?] Errors in naming the result of the function type of a typedef
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
//cases:8
//match_regex:(line 15: error: attribute\s+"edg::r_tpost"\s+cannot\s+name\s+the\s+result\s+of\s+a\s+function\s+that\s+returns\s+void|line 18: error: declaration\s+of\s+"x"\s+hides\s+function\s+parameter|line 21: error: attribute\s+"edg::r_tpost"\s+cannot\s+name\s+the\s+result\s+of\s+a\s+function\s+whose\s+return\s+type\s+is\s+deduced\s+or\s+is\s+a\s+trailing\s+return\s+type|line 24: error: attribute\s+"edg::r_post"\s+can\s+name\s+the\s+result\s+only\s+after\s+the\s+parameter\s+list\s+of\s+a\s+function\s+declaration|line 27: error: attribute\s+"edg::r_tpost"\s+can\s+name\s+the\s+result\s+only\s+after\s+the\s+parameter\s+list\s+of\s+a\s+function\s+declaration|line 30: error: attribute\s+"edg::r_tpost"\s+can\s+name\s+the\s+result\s+only\s+after\s+the\s+parameter\s+list\s+of\s+a\s+function\s+declaration|line 33: error: attribute\s+"edg::r_tpost"\s+can\s+name\s+the\s+result\s+only\s+after\s+the\s+parameter\s+list\s+of\s+a\s+function\s+declaration|line 36: error: attribute\s+"edg::r_tpost"\s+does\s+not\s+apply\s+here)
// 12/21/26  [GH #?]
//
// The errors of naming the result of the function type of a typedef are those
// of GH-result-name-err, and an attribute without the flag
// RAF_TYPEDEF_FUNCTION_TYPE cannot name it.

#if TEST_NUMBER == 1
// The function returns void.
typedef void F1(int x) [[edg::r_tpost(r, r > x)]];
#elif TEST_NUMBER == 2
// The name of the result is that of a parameter.
typedef int F2(int x) [[edg::r_tpost(x, x > 0)]];
#elif TEST_NUMBER == 3
// A trailing return type.
typedef auto F3(int x) [[edg::r_tpost(r, r > x)]] -> int;
#elif TEST_NUMBER == 4
// An attribute without the flag.
typedef int F4(int x) [[edg::r_post(r, r > x)]];
#elif TEST_NUMBER == 5
// A pointer to function.
typedef int (*pf5)(int x) [[edg::r_tpost(r, r > x)]];
#elif TEST_NUMBER == 6
// A member typedef.
struct S6 { typedef int F6(int x) [[edg::r_tpost(r, r > x)]]; };
#elif TEST_NUMBER == 7
// The name is in parentheses.
typedef int (F7)(int x) [[edg::r_tpost(r, r > x)]];
#elif TEST_NUMBER == 8
// Two names (the name of the result is scanned before the comma is seen).
typedef int F8(int x) [[edg::r_tpost(r, r > x)]], G8(int);
#endif

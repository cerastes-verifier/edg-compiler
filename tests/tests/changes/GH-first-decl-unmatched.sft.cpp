//type:fn
//options_all:--c++20 --microsoft_bugs --microsoft_version=1930
//remark:[GH #?] A registered attribute that has to be on the first declaration of a function (RAF_FIRST_DECLARATION)
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
//require:MICROSOFT_EXTENSIONS_ALLOWED 1
//cases:2
//match_regex:(line 15: error: attribute\s+"edg::r_first"\s+did\s+not\s+appear\s+on\s+original\s+declaration|line 20: error: attribute\s+"edg::r_first_noconst"\s+did\s+not\s+appear\s+on\s+original\s+declaration)
//match_regex:^1 error detected
// 12/23/26  [GH #?]
//
// The same in Microsoft bugs mode, in which a second definition of a function
// with C language linkage, in another namespace, is only a warning.
#if TEST_NUMBER == 1
namespace N { extern "C" void e() {} }
namespace M { extern "C" [[edg::r_first]] void e() {} }
#elif TEST_NUMBER == 2
// The function was evaluated before the attribute.
namespace N { extern "C" constexpr int e() { return 1; } }
static_assert(N::e() == 1, "");
namespace M { extern "C" [[edg::r_first_noconst]] constexpr int e() { return 2; } }
#endif /* TEST_NUMBER */

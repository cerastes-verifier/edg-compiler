//type:fp
//options_all:--c++20 --microsoft_bugs --microsoft_version=1930
//remark:[GH #?] A registered attribute that has to be on the first declaration of a function (RAF_FIRST_DECLARATION)
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
//require:MICROSOFT_EXTENSIONS_ALLOWED 1
//cases:1
//match_regex:\A(?![\s\S]*error)
// 12/23/26  [GH #?]
//
// The second routines of GH-first-decl-unmatched that are accepted: the first
// declaration has the attribute.
#if TEST_NUMBER == 1
namespace N { extern "C" [[edg::r_first]] void e() {} }
namespace M { extern "C" [[edg::r_first]] void e() {} }
namespace N { extern "C" [[edg::r_first]] void h() {} }
namespace M { extern "C" void h() {} }
#endif /* TEST_NUMBER */

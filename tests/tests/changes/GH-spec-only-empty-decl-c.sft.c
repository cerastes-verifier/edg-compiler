//type:fn
//options_all:--c23
//remark:[GH #?] An attribute-declaration without spec-only code is as before in C23
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
//options:;fp:;fn:;fp
//cases:3
//match_regex:(line 16:\s+warning:\s+unknown\s+attribute\s+"gnu::foo"|line 20: error:\s+attribute\s+does\s+not\s+apply\s+to\s+any\s+entity|line 16:\s+warning:\s+expected\s+a\s+declaration|line 23:\s+warning:\s+expected\s+a\s+declaration)
// 12/10/26  [GH #?]
//
// The attribute-declaration at file scope that C23 diagnoses ("expected a declaration") is taken over only for an
// attribute that has spec-only code (GH-spec-only-file-c); any other attribute on an empty declaration behaves as
// before (in the configuration that regenerates the code, case 1 has the other warning), as before the code.

#if TEST_NUMBER == 1
// An attribute that is not a spec-only one on an empty declaration at file scope is as before: a warning.
[[gnu::foo]];
int v1;
#elif TEST_NUMBER == 2
// A registered attribute without code on an empty declaration is as before: the warning and the error.
[[edg::r_fn]];
#elif TEST_NUMBER == 3
// An empty attribute list on an empty declaration is as before: the warning.
[[]];
#endif

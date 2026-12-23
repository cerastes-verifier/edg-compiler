//type:fp
//options_all:--c++20 --clang_version=210108
//remark:[GH #?] Attribute events: nothing is listed unless it is asked for
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
// 12/23/26  [GH #?]
//
// Without the request, unregistered attributes are diagnosed as they were and nothing else is written.
//match_regex:\A(?![\s\S]*preprocessing event)
//
[[nosuch::attr(1)]];
int x __attribute__((unused)) = 0;
using T = int * alignas(16);

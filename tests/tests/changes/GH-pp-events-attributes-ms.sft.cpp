//type:fp
//options_all:--c++20 --microsoft --list_preprocessing_events
//remark:[GH #?] Attribute events: the Microsoft __declspec
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
// 12/23/26  [GH #?]
//
// A __declspec attribute is one too.  (The "[...]" attribute blocks of the Microsoft mode are no attributes of this
// kind and raise no event.)
//match_regex:\A(?:(?!preprocessing event:)[\s\S])*preprocessing event: __declspec attribute dllimport at line 11 column 12\npreprocessing event: __declspec attribute selectany at line 12 column 12\n(?![\s\S]*preprocessing event:)
//
__declspec(dllimport) int e;
__declspec(selectany) int s = 1;

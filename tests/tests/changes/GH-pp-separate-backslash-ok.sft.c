//type:fp
//options_all:--c23 -E --separate_pp_tokens
//remark:[GH #?] Preprocessing output with white space between all the tokens of an expansion (--separate_pp_tokens)
//match_regex:\A(?![\s\S]*error)
// 12/23/26  [GH #?]
//
// The companion of GH-pp-separate-backslash.sft.c.

#define ID(x) x
#define S(x) #x

char const *a = ID("\\");
char b = ID('\\');
char const *c = S(\n) ID("a\\b");
int ID(d) \
  = 1;
int ID(e); // ends in a backslash: ID(\)
int \u00e9 = ID(\u00e9);
int f = sizeof ID(\u00e9)ID(a);

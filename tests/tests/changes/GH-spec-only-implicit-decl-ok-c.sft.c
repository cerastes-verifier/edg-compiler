//type:fp
//options:--c23 --clang_version=210108:--c23 --gcc:--c17 --gcc --gnu_version=140000:--c23 --gcc --gnu_version=30300
//remark:[GH #?] Spec-only declarations of names that no other declaration with linkage holds are accepted
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
// 12/23/26  [GH #?]
//
// Accepted: lemmas that name earlier lemmas and follow spec-only code that does; an implicit declaration of another
// name; a lemma named like the library function of a builtin that code calls by its __builtin_ name, or like an asm
// label; and names that code gives only to entities without linkage (a parameter, a local, a static local, a tag).
//
[[edg::r_ghost(void l1(int x) { })]];
[[edg::r_ghost(void l2(int x) { l1(x); })]];
[[edg::r_ghost(void l3(void) { })]];

int r1(int x) { return other1(x) + (int)sizeof(other1(x)); }
void r2(void) [[edg::r_pre(other2() == 0)]] { }
[[edg::r_ghost(void l4(int x) { other3(x); })]];
int r3(void) { return other3(1); }

void r4(char *d, const char *s) { __builtin_memcpy(d, s, 4); (void)__builtin_strlen(s); }
[[edg::r_ghost(void memcpy(int x) { })]];
[[edg::r_ghost(void strlen(int x) { })]];
[[edg::r_ghost(void abs(int x) { })]];
int r5(int x) { return __builtin_abs(x); }

int c(void) __asm__("l5");
int r6(void) { return c(); }
[[edg::r_ghost(void l5(int x) { })]];

void r7(int l6) { int l7 = l6; (void)l7; }
[[edg::r_ghost(void l6(int x) { })]];
[[edg::r_ghost(void l7(int x) { })]];
void r8(void) { static int l8; l8 = 0; }
[[edg::r_ghost(void l8(int x) { })]];
struct l9 { int m; };
[[edg::r_ghost(void l9(int x) { })]];
[[edg::r_ghost(int l10 = 0)]];

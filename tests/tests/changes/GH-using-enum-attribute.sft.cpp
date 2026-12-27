//type:fp
//options_all:--clang --c++20
//remark:[GH #?] An attribute before a using-enum-declaration (clang mode)
//match_regex:line 23: warning: attributes are not allowed here
//match_regex:line 24: warning: attributes are not allowed here
//match_regex:line 26: warning: attributes are not allowed here
//match_regex:line 28: warning: attributes are not allowed here
//match_regex:\A(?![\s\S]*line (?!(?:23|24|26|28)\b)\d+: (?:warning|error))
// 12/26/26  [GH #?]
//
// An attribute before a using-enum-declaration in a class was an internal
// error, and elsewhere it was dropped without a diagnostic.  No attribute
// appertains to a using-enum-declaration; as for a using-declaration, the
// front end accepts one in Clang mode with a warning, and the declaration
// keeps its meaning.

enum class E { a };
enum class F { b };
enum class G { c };
enum class H { d };

struct S {
  [[maybe_unused]] using enum E;                       // warning
  __attribute__((unused)) using enum F;                // warning
};
[[maybe_unused]] using enum G;                         // warning
void f() {
  [[maybe_unused]] using enum H;                       // warning
  (void)d;
}
static_assert(int(S::a) == 0 && int(S::b) == 0, "");
int v = int(c);

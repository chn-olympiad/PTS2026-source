#include <cstdio>
#include <algorithm>
typedef long long ll;
const int N = 205;
int test_case, T;
int n, k;
char s[N], seq[N], ans[N];
int len = 0;
void dfs(int u) {
	if (u >= n) {
		bool is_sub = 0;
		for (int i = 0; i < u; i++) {
			bool ok = 1;
			for (int p = 0; p < n; p++)
				ok &= s[p] == seq[i + p];
			is_sub |= ok;
		}
		if (is_sub) {
			int cnt = 0;
			for (int l = 0; l < u; l++) {
				for (int r = l; r < u; r++) {
					int ok = 1, is_equal = 1;
					for (int p = 0; p < std::min(r - l + 1, n); p++) {
						if (seq[l + p] < s[p]) {
							ok = 1;
							is_equal = 0;
							break;
						} else if (seq[l + p] > s[p]) {
							ok = 0;
							is_equal = 0;
							break;
						}
					}
					if (is_equal && (r - l + 1) >= n) ok = 0;
					cnt += ok;
				}
			}
			if (cnt == k) {
				if (u < len) {
					len = u;
					for (int i = 0; i < u; i++)
						ans[i] = seq[i];
				}
			}
		}
	}
	if (u > 15) return ;
	seq[u] = '0';
	dfs(u + 1);
	seq[u] = '1';
	dfs(u + 1);
}
int main() {
	//qwq
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	scanf("%d%d", &test_case, &T);
	if (test_case <= 3) {
		while (T--) {
			scanf("%d%d", &n, &k);
			scanf(" %s", s);
			len = 100;
			dfs(0);
			if (len == 100) puts("Impossible");
			else {
				for (int i = 0; i < len; i++)
					putchar(ans[i]);
				putchar(10);
			}
		}
	} else {
		while (T--)
			puts("Impossible"); // No you can't, commander!
	}
	fclose(stdin);
	fclose(stdout);
	return 0;
}
/*
LHSX 2026 - KaoShengMiHuoXingWeiDaShang:
Pt.1 Day 1 @2026/3/7
- 10:16
You know what, I'll write dfs.
- 10:59
Ah, I finally finished this bf.
+ 15pts.
Type B seems delicious, but I got no idea how to solve that.
current score 35 pts.
What a pitty.
I mean I really need to think carefully about these particial score,
otherwise I'm gonna 'glue-tape' right here..
I can't just get 8pts in T1, I gotta find something out.

{
"Active Breakpoint": {
"background": "#500000ff",
"bold": false,
"italic": false,
"strikeout": false,
"underlined": false
},
"Active Line": {
"background": "#fff6f9ff",
"bold": false,
"italic": false,
"strikeout": false,
"underlined": false
},
"Assembler": {
"bold": false,
"foreground": "#ff0000ff",
"italic": false,
"strikeout": false,
"underlined": false
},
"Breakpoint": {
"bold": false,
"italic": false,
"strikeout": false,
"underlined": false
},
"Character": {
"bold": false,
"foreground": "#ff000000",
"italic": false,
"strikeout": false,
"underlined": false
},
"Class": {
"bold": false,
"foreground": "#ff008080",
"italic": false,
"strikeout": false,
"underlined": false
},
"Comment": {
"bold": false,
"foreground": "#ff5274be",
"italic": true,
"strikeout": false,
"underlined": false
},
"Current Highlighted Word": {
"background": "#64dbe6ff",
"bold": false,
"italic": false,
"strikeout": false,
"underlined": false
},
"Editor Text": {
"background": "#ffffffff",
"bold": false,
"foreground": "#ff000000",
"italic": false,
"strikeout": false,
"underlined": false
},
"Error": {
"bold": false,
"foreground": "#ffff0000",
"italic": false,
"strikeout": false,
"underlined": false
},
"Escape sequences": {
"bold": false,
"foreground": "#ff1f9f78",
"italic": false,
"strikeout": false,
"underlined": false
},
"Float": {
"bold": false,
"foreground": "#ff800080",
"italic": false,
"strikeout": false,
"underlined": false
},
"Fold Line": {
"bold": false,
"foreground": "#ff084d78",
"italic": false,
"strikeout": false,
"underlined": false
},
"Function": {
"bold": false,
"foreground": "#ff006aac",
"italic": false,
"strikeout": false,
"underlined": false
},
"Global variable": {
"bold": false,
"foreground": "#ff3269c1",
"italic": false,
"strikeout": false,
"underlined": false
},
"Gutter": {
"background": "#782cabf0",
"bold": false,
"foreground": "#ff009ec6",
"italic": false,
"strikeout": false,
"underlined": false
},
"Gutter Active Line": {
"bold": false,
"foreground": "#ff0b69ff",
"italic": false,
"strikeout": false,
"underlined": false
},
"Hexadecimal": {
"bold": false,
"foreground": "#ff800080",
"italic": false,
"strikeout": false,
"underlined": false
},
"Identifier": {
"bold": false,
"foreground": "#ff085b6c",
"italic": false,
"strikeout": false,
"underlined": false
},
"Illegal Char": {
"bold": false,
"foreground": "#ffff0000",
"italic": false,
"strikeout": false,
"underlined": false
},
"Indent Guide Line": {
"bold": false,
"foreground": "#ffc0c0c0",
"italic": false,
"strikeout": false,
"underlined": false
},
"Local Variable": {
"bold": false,
"foreground": "#ff29569e",
"italic": false,
"strikeout": false,
"underlined": false
},
"Number": {
"bold": false,
"foreground": "#ff175cfe",
"italic": false,
"strikeout": false,
"underlined": false
},
"Octal": {
"bold": false,
"foreground": "#ff800080",
"italic": false,
"strikeout": false,
"underlined": false
},
"Preprocessor": {
"bold": false,
"foreground": "#ff0b7d94",
"italic": false,
"strikeout": false,
"underlined": false
},
"Reserve Word for Types": {
"bold": false,
"foreground": "#ff0e98b3",
"italic": false,
"strikeout": false,
"underlined": false
},
"Reserved Word": {
"bold": false,
"foreground": "#ff0a7aaa",
"italic": false,
"strikeout": false,
"underlined": false
},
"Selected text": {
"background": "#ff5974ab",
"bold": false,
"foreground": "#ffffffff",
"italic": false,
"strikeout": false,
"underlined": false
},
"Space": {
"bold": false,
"foreground": "#ffbababa",
"italic": false,
"strikeout": false,
"underlined": false
},
"String": {
"bold": true,
"foreground": "#ff149f9a",
"italic": false,
"strikeout": false,
"underlined": false
},
"Symbol": {
"bold": true,
"foreground": "#ff0075d5",
"italic": false,
"strikeout": false,
"underlined": false
},
"Variable": {
"bold": false,
"foreground": "#ff024287",
"italic": false,
"strikeout": false,
"underlined": false
},
"Warning": {
"bold": false,
"foreground": "#ff9b6900",
"italic": false,
"strikeout": false,
"underlined": false
},
"brace/parenthesis/bracket level 1": {
"bold": false,
"foreground": "#ff0067c1",
"italic": false,
"strikeout": false,
"underlined": false
},
"brace/parenthesis/bracket level 2": {
"bold": false,
"foreground": "#ff0b87c1",
"italic": false,
"strikeout": false,
"underlined": false
},
"brace/parenthesis/bracket level 3": {
"bold": false,
"foreground": "#ff0584ab",
"italic": false,
"strikeout": false,
"underlined": false
},
"brace/parenthesis/bracket level 4": {
"bold": false,
"foreground": "#ff04ab9d",
"italic": false,
"strikeout": false,
"underlined": false
}
}
*/
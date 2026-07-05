//GZ-015	遵义市第四中学	蒋晨阳
#include <bits/stdc++.h>
using i8 = signed char;
using u8 = unsigned char;
using i16 = short;
using u16 = unsigned short;
using i32 = int;
using u32 = unsigned;
using i64 = long long;
using u64 = unsigned long long;
#define a2pow32(x)	(31 - __builtin_clz(x))
//debug
#ifdef _DEBUG
#else
#endif
//debug_end
void solve1() {
	u32 n, k;
	std::string s;
	std::vector<u32> a(n + 1), b(16);
	std::cin >> n >> k >> s;
	for (u32 i = 0; i < n; ++i)	arr[i] = s[i] - '0';
	a[n] = 2;
	for (u32 m = n; m <= 15; ++m) {
		for (u32 mask = 0; mask < 1u << m; ++mask) {
			for (u32 i = 0; i < m; ++i)	b[i] = mask >> i & 1;
			//there must be a str eq
			u32 j = 0;
			for (u32 j = 0; j < m; ++j) {
				u32 l = 0;
				for (u32 l = 0; l < n; ++l) {
					if (a[l] != b[j + l])	break;
				}
				if (l == n)	break;
			}
			if (j == m)	continue;
			//
			b[n] = 2;
			u32 cnt = 0;
			for (u32 i = 0; i < n; ++i) {
				for (u32 j = 0; j < m; ++j) {
				}
			}
		}
	}
}
void solve4() {
	u32 n, k;
	std::cin >> n >> k;
}
int main() {
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	std::cin.tie(0)->sync_with_stdio(0);
	u32 c, t;
	std::cin >> c >> t;
	if (1 <= c && c <= 3);
	if (4 <= c && c <= 6);
}

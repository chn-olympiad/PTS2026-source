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
bool check(std::deque<u32> a, std::deque<u32> b, u32 mask) {
	u32 l = a.size() - b.size();
	for (u32 i = 0; i < l; ++i) {
		if ((mask >> i) & 1) {
			u32 x, y;
			x = a.front(), a.pop_front();
			y = a.front(), a.pop_front();
			a.push_back(x ^ y);
		} else {
			u32 x, y;
			x = a.back(), a.pop_back();
			y = a.back(), a.pop_back();
			a.push_front(x ^ y);
		}
	}
	u32 i = 0;
	for (i = 0; i < b.size(); ++i) {
		if (a[i] != b[i])	break;
	}
	return i == b.size();
}
int main() {
	std::cin.tie(0)->sync_with_stdio(0);
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	u32 c, t;
	std::cin >> c >> t;
	while (t--) {
		u32 n, m;
		std::cin >> n >> m;
		std::deque<u32> a(n), b(m);
		for (auto&t : a)	std::cin >> t;
		for (auto&t : b)	std::cin >> t;
		if (m == 1) {
			u32 sum = 0;
			for (auto t : a)	sum ^= t;
			if (sum == b[0]) {
				std::cout << "Yes\n";
				for (u32 i = 0; i < n - m; ++i) {
					std::cout << "1 ";
				}
				std::cout << '\n';
			} else {
				std::cout << "No\n";
			}
			return 0;
		}
		u32 mask = 0;
		for (mask = 0; mask < 1u << (n - m); ++mask) {
			if (check(a, b, mask))	break;
		}
		if (mask != (1u << (n - m))) {
			std::cout << "Yes\n";
			for (u32 i = 0; i < n - m; ++i)
				std::cout << (mask >> i & 1 ? '1' : '2') << ' ';
			std::cout << '\n';
			//0: delete left and add right
		} else {
			std::cout << "No\n";
		}
	}
}

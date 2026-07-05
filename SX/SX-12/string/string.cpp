#include <bits/stdc++.h>
#define file(name, suf) ""#name"."#suf""
#define input(name) freopen(file(name, in), "r", stdin)
#define output(name) freopen(file(name, out), "w", stdout)
#define mp std::make_pair
template<typename T1, typename T2, typename = std::enable_if_t<!std::is_pointer<T1>::value && !std::is_pointer<T2>::value>>
std::ostream& operator << (std::ostream& out, const std::pair<T1, T2>& a) {
    return out << "(" << a.first << ", " << a.second << ")";
}
template<typename T, typename = decltype(std::declval<T>().begin()), typename = std::enable_if_t<!std::is_same<std::decay<T>, std::string>::value>>
std::ostream& operator << (std::ostream& out, const T& a) {
    auto n = a.size();
    out << "{";
    for (auto& x : a) out << x << (--n ? ", " : "");
    return out << "}";
}
template<typename T, typename = std::enable_if_t<std::is_pointer<T>::value>>
std::ostream& operator << (std::ostream& out, const std::pair<T, T>& a) {
    out << "{";
    for (auto i = a.first; a.second - i > 0; i++) out << *i << (a.second - i > 1 ? ", " : "");
    return out << "}";
}
void print(auto &&...arg) {
    bool fr = true;
    ((std::cerr << (fr ? "" : ", ") << arg, fr = false), ...);
}
#define Debug(...) std::cerr << "@" << __LINE__ << " : [" << #__VA_ARGS__ << "] = {", print(__VA_ARGS__), std::cerr << "}\n";

int c, n, k;
std::string s;

void solve() {
	std::cin >> n >> k >> s;
	if (c >= 1 && c <= 3) {
		int val = 0;
		for (auto& x : s) val = val * 2 + x - '0';
		for (int len = n; len <= 15; len++) {
			for (int t = 0; t < (1 << len); t++) {
				bool son = false;
				for (int i = 0; i + n - 1 < len; i++) {
					int v = 0;
					for (int j = i; j <= i + n - 1; j++) {
						v = v * 2 + (t >> j & 1);
					}
					if (v == val) {
						son = true;
						break;
					}
				}
				if (!son) continue;
//				Debug(len, t);
				int cnt = 0;
				for (int l = 0; l < len; l++) for (int r = l; r < len; r++) {
					bool les = (r - l + 1 < n);
					for (int k = l, x = 0; x < n && k <= r; k++, x++) {
						if ((t >> k & 1) < s[x] - '0') {
							les = true;
							break;
						} else if ((t >> k & 1) > s[x] - '0') {
							les = false;
							break;
						}
					}
//					Debug(l, r, les);
					cnt += les;
				}
//				Debug(cnt);
				if (cnt == k) {
					for (int i = 0; i < len; i++) std::cout << (t >> i & 1);
					std::cout << '\n';
					return;
				}
			}
		}
		std::cout << "Impossible\n";
		return;
	}
	if (c >= 4 && c <= 6) {
		int l = n--;
		for (; ; l++) {
			if ((l - n + 1) * n + (n - 1) * n / 2 > k) {
				break;
			}
		}
		if (l == n + 1) return std::cout << "Impossible\n", void();
		--l;
		static int m, pw[210];
		pw[0] = 0;
		for (m = 1; m <= n; m++) {
			pw[m] = pw[m - 1] + m;
			if (pw[m] > k) break;
		}
		--m;
		int ans = 1e9, p = -1;
		for (int i = n; i <= l; i++) {
			int t = k - (i - n + 1) * n - (n - 1) * n / 2;
			if (t > pw[n]) continue;
			int c = 0;
			for (int j = n; j > 1; j--) {
				if (t > pw[j]) c += j + 1, t -= pw[j];
			}
			if (t == 1) c += 2;
			else if (t == 2) c += 4;
			if (c + i < ans) ans = c + i, p = i;
		}
		for (int i = 1; i <= p; i++) std::cout << "0";
		int t = k - (p - n + 1) * n - (n - 1) * n / 2;
		for (int j = n; j > 1; j--) {
			if (t > pw[j]) {
				std::cout << "1";
				for (int k = 1; k <= j; k++) std::cout << "0";
				t -= pw[j];
			}
		}
		if (t == 1) std::cout << "10";
		else if (t == 2) std::cout << "1010";
		std::cout << '\n';
		return;
	}
}

int main() {
	input(string), output(string);
	std::cin.tie(nullptr)->sync_with_stdio(false);
	int _ = 1;
	std::cin >> c >> _;
	while (_--) solve();
	return 0;
}
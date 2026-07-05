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

constexpr int N = 260;
int c, n, m, a[N], b[N];

void solve() {
	std::cin >> n >> m;
	int s = 0;
	for (int i = 1; i <= n; i++) std::cin >> a[i], s ^= a[i];
	for (int i = 1; i <= m; i++) std::cin >> b[i], s ^= b[i];
	if (s) return std::cout << "No\n", void();
	else {
		if (n - m <= 16) {
			for (int s = 0; s < 1 << (n - m); s++) {
				std::deque<int> q;
				for (int i = 1; i <= n; i++) q.push_back(a[i]);
				for (int i = 0; i < n - m; i++) {
					if (s >> i & 1) {
						int x = q.back();
						q.pop_back();
						int y = q.back();
						q.pop_back();
						q.push_front(x ^ y);
					} else {
						int x = q.front();
						q.pop_front();
						int y = q.front();
						q.pop_front();
						q.push_back(x ^ y);
					}
				}
				bool flag = true;
				for (int i = 1; i <= m; i++) {
					int x = q.front();
					q.pop_front();
					if (x != b[i]) {
						flag = false;
						break;
					}
				}
				if (flag) {
					std::cout << "Yes\n";
					for (int i = 0; i < n - m; i++) std::cout << (s >> i & 1) + 1 << " ";
					std::cout << "\n";
					return;
				}
			}
			std::cout << "No\n";
			return;
		}
		std::cout << "Yes\n";
		for (int i = 0; i < n - m; i++) std::cout << "1 ";
		std::cout << "\n";
	}
}

int main() {
	input(night);
	output(night);
	std::cin.tie(nullptr)->sync_with_stdio(false);
	int _ = 1;
	std::cin >> c >> _;
	while (_--) solve();
	return 0;
}
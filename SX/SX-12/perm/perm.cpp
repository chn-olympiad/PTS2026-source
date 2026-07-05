#include <bits/stdc++.h>
#include "perm.h"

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
	for (auto i = a.first; a.second - a.first > 0; i++) out << *i << (a.second - a.first > 1 ? ", " : "");
	return out << "}";
}
void print(auto &&...arg) {
	bool fr = true;
	((std::cerr << (fr ? "" : ", ") << arg, fr = false), ...);
}
#define Debug(...) std::cerr << "@" << __LINE__ << " : [" << #__VA_ARGS__ << "] = {", print(__VA_ARGS__), std::cerr << "}\n";

int query(int l, int r);

void init(int c, int t) {

}

std::vector<int> perm(int n) {
	std::vector<int> p(n, -1);
	std::vector<bool> vis(n, false);
	int cur = n, pos = n;
	for (int i = n - 2; i >= 0; i--) {
		int q = query(0, i);
		if (q == cur) continue;
		p[i + 1] = cur = q;
		if (!cur) {
			pos = i + 1;
			break;
		}
	}
	cur = n;
	for (int i = 1; i < pos + 1; i++) {
		int q = query(i, n - 1);
		if (q == cur) continue;
		p[i - 1] = cur = q;
		if (!cur) break;
	}
	for (int i = 0; i < n; i++) if (p[i] != -1) vis[p[i]] = true;
	std::set<int> lst;
	for (int i = 0; i < n; i++) if (!vis[i]) lst.insert(i);
	cur = p[n - 1];
	for (int i = n - 2; i >= 0; i--) {
		if (!cur) break;
		if (p[i] != -1) cur = p[i];
		else p[i] = *lst.upper_bound(cur), lst.erase(lst.upper_bound(cur));
	}
	cur = p[0];
	for (int i = 1; i < n; i++) {
		if (!cur) break;
		if (p[i] != -1) cur = p[i];
		else p[i] = *lst.upper_bound(cur), lst.erase(lst.upper_bound(cur));
	}
	return p;
}
#include <bits/stdc++.h>
using namespace std;
const int N = 205;
int c, t;
// char str[N];
string a, out, ans;
int n, k;
ifstream ina("string.in"), inb("string.out"), inc("string.ans");
inline bool cmp(string a, string b) {
	for (int i = 0; i < min(a.size(), b.size()); i++)
		if (a[i] != b[i]) return a[i] < b[i];
	return a.size() < b.size();
}

inline void work() {
	ina >> n >> k >> a;
	inb >> out;
	inc >> ans;
	if (ans == "Impossible") {
		if (out == "Impossible") return;
		cout << "WA:" << "ans is Impossible but out is not" << endl;
		return;
	}
	if (out == "Impossible") {
		cout << "WA:" << "out is Impossible but ans is not" << endl;
		return;
	}
	if (out.size() != ans.size()) {
		cout << "WA:" << "out.size() != ans.size()" << ' ' << out.size() << ' ' << ans.size() << endl;
		return;
	}
	if (out.find(a) == -1) {
		cout << "WA:" << "cant find a in out" << endl;
		return;
	}
	int res = 0;
	for (int i = 0; i < out.size(); i++)
		for (int j = i + 1; j <= out.size(); j++) 
			res += cmp(out.substr(i, j - i), a);
	if (res != k) {
		cout << "WA:" << "k is not correct" << ' ' << k << ' ' << res << endl;
		return;
	}
	cout << "AC" << endl;
}
int main() {
	cerr << cmp("b", "aa") << ' ' << ("b"s).find("aa") << endl;
	// ios::sync_with_stdio(0);
	// cin >> c >> t;
	ina >> c >> t;
	while (t--) work();
	return 0;
}
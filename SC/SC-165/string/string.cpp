#include <iostream>
#include <set>
//#define endl '\n'

using namespace std;

namespace task1 {
	int n, k;
	string s;
	set<string> st;

	int lim;

	int calc(const string& cur) {
		int m = cur.size(), res = 0;
		for (int i = 0; i < m; i++)
			for (int j = i; j < m; j++)
				if (cur.substr(i, j - i + 1) < s)
					res++;
		return res;
	}

	bool check(const string& cur) {
		return cur.find(s) != string::npos && !st.count(cur);
	}

	bool dfs(string& cur) {
		if ((int) cur.size() == lim)
			return check(cur) && calc(cur) == k;
		cur.push_back('0');
		if (dfs(cur)) return true;
		cur.back() = '1';
		if (dfs(cur)) return true;
		cur.pop_back();
		return false;
	}

	void solve() {
		cin >> n >> k >> s;
		st.clear();
		string cur;
		for (lim = n; lim <= 15 && !dfs(cur); lim++);
		if (lim == 16) cout << "Impossible" << endl;
		else {
			cout << cur << endl, st.insert(cur), cur = "";
			while (dfs(cur))
				cout << cur << endl, st.insert(cur), cur = "";
		}
	}
}

namespace task2 {
	int n, k;
	string s, ans;

	void solve() {
		cin >> n >> k >> s;
		k -= n * (n + 1) / 2 - 1;
		ans = "";
		if (k < 0) cout << "Impossible" << endl;
		else {
			do {
				int tk = k; string ts = s;
				while (tk) {
					ts.push_back('1');
					for (int i = 1; tk >= i; tk -= min(i++, n - 1)) ts.push_back('0');
				}
				if (ans.empty() || ts.size() <= ans.size()) ans = ts;
				s.push_back('0'), k -= n - 1;
			} while (k >= 0);
			cout << ans << endl;
		}
	}
}

int main() {
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int kase, T;
	cin >> kase >> T;
	auto func = kase == 0 ? task1::solve :
				kase <= 3 ? task1::solve :
				kase <= 6 ? task2::solve :
				task1::solve;
	while (T --> 0) func();
	return 0;
}

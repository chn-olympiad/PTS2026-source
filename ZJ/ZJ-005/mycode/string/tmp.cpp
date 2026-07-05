#include <bits/stdc++.h>
using namespace std;
const int N = 105, K = 2005, M = 1e4 + 10;
using ll = long long;
int cid, T, n, k, z[N << 1];
inline void exkmp(string s) {
	z[0] = s.size();
	for (int i = 1, l = -1, r = -1; i < s.size(); i++) {
		if (l <= i && i <= r) z[i] = min(r - i + 1, z[i - l]);
		else z[i] = 0;
		while (i + z[i] < s.size() && s[i + z[i]] == s[z[i]]) ++z[i];
		if (i + z[i] - 1 >= r) l = i, r = i + z[i] - 1;
	}
}
string str;
inline int calc(string c) {
	// c = 
	string et = str + "#" + c;
	exkmp(et);
	int res = 0;
	for (int i = str.size() + 1; i < et.size(); i++) {
		// cerr << i << ' ' << z[i] << endl;
		if (z[i] != n && i + z[i] < et.size() && et[i + z[i]] == '0') res += et.size() - (i + z[i]);
		res += min(z[i], n - 1);
	}
	return res;
}
map<string, int> mp;
int nex[M][2], ez[N];
// bitset<K> f[K][M];
vector<bitset<K> > vec[K];
int cnt = 0;
pair<int, int> sum[M];
inline void clear(vector<bitset<K> > &t) {
	vector<bitset<K> > x;
	swap(x, t);
}
inline void create(string e) {
	if (!mp.count(e)) {
		mp[e] = ++cnt;
		int pos = 0;
		while (e.size() > pos && e[pos] == str[pos]) ++pos;
		ez[cnt] = pos;
		sum[cnt] = {};
		if (ez[cnt] != n && ez[cnt] < e.size() && e[ez[cnt]] == '0') sum[cnt].first++, sum[cnt].second -= ez[cnt];
		sum[cnt].second += min(ez[cnt], n - 1);
	}
}
inline void work() {
	cin >> n >> k >> str;
	if (str == "0" && k != 0) {
		cout << "Impossible" << endl;
		return;
	}
	for (int i = 0; i <= K; i++) clear(vec[i]);
	cnt = 0;
	exkmp(str);
	int res = 0;
	for (int i = 0; i < n; i++) {
		// cerr << z[i] << ' ';
		if (z[i] != n && i + z[i] < n && str[i + z[i]] == '0') res += n - (i + z[i]);
		res += min(z[i], n - 1);
	}
	if (res > k) {
		cout << "Impossible" << endl;
		return;
	}
	mp.clear();
	create("");
	for (int i = 0; i < n; i++)
		for (int j = i + 1; j <= n; j++)
			for (char p = '0'; p <= '1'; p++) create(str.substr(i, j - i) + p);
	for (auto [v, id] : mp) {
		for (char c = '0'; c <= '1'; c++) {
			// string et = c + v;
			string et = v;
			et.insert(et.begin(), c);
			int l = 1, r = int(et.size()), ans = 0;
			while (l <= r) {
				int mid = l + r >> 1;
				if (mp.count(et.substr(0, mid))) ans = mid, l = mid + 1;
				else r = mid - 1;
			}
			if (ans == 0) nex[id][c - '0'] = 0;
			else nex[id][c - '0'] = mp.count(et.substr(0, ans));
		}
	}
	// f[0][0] = 1;
	vec[0].resize(cnt + 1);
	for (int cur = 1; ; cur++) {
		vec[cur].resize(cnt + 1);
		for (int i = 0; i <= cnt; i++)
			if (vec[cur - 1][i].test(k)) {
				// cout <<
				cerr << "find len:" << cur - 1 << endl;
				return;
			}
		for (int i = 0; i <= cnt; i++)
			if (vec[cur - 1][i].any()) {
				for (int c = 0; c < 2; c++) {
					int state = nex[i][c], res = sum[state].first * cur + sum[state].second;
					vec[cur][state] |= vec[cur - 1][i] << res;
				}
			}
	}

}
int main() {
	// freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	ios::sync_with_stdio(0), cin.tie(0);
	cin >> cid >> T;
	while (T--) work();
	return 0;
}
/*
0 5
1 1
1
1 1
0
3 9
101
4 17
1100
4 20
1100


0 1
4 20
1100


0 5
1 1
1
1 1
0
3 9
101
4 17
1100
4 20
1100

0 1
3 9
101
*/
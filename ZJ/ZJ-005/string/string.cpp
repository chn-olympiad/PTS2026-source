#include <bits/stdc++.h>
using namespace std;
const int N = 505, K = 2005, M = 5e4 + 10;
using ll = long long;
bool o1;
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
int nex[M][2], ez[M];
bitset<K> cz[5500000];
int cnt = 0;
pair<int, int> sum[M];
inline void create(string e) {
	if (!mp.count(e)) {
		mp[e] = ++cnt;
		int pos = 0;
		while (e.size() > pos && n > pos && e[pos] == str[pos]) ++pos;
		ez[cnt] = pos;
		sum[cnt] = {};
		if (ez[cnt] != n && ez[cnt] < e.size() && e[ez[cnt]] == '0') sum[cnt].first++, sum[cnt].second -= ez[cnt];
		sum[cnt].second += min(ez[cnt], n - 1);
		// cerr << "find sumxxx:" << cnt << ' ' << sum[cnt].first << ' ' << sum[cnt].second  << ' ' << str << ' ' << e << ' ' << pos << endl;
	}
}
inline int pos(int x, int type, int y) { return 2 * x * cnt + type * cnt + y; } 
bool o2;
inline void work() {
	// cerr << (&o2 - &o1) / 1048576. << endl;
	cin >> n >> k >> str;
	if (str == "0" && k != 0) {
		cout << "Impossible" << endl;
		return;
	}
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
	create(""), create("0"), create("1");
	for (int i = 0; i < n; i++)
		for (int j = i + 1; j <= n; j++) {
			for (char p = '0'; p <= '1'; p++) create(str.substr(i, j - i) + p);
				create(str.substr(i, j - i));
		}
	// for (auto [v, id] : mp) {
	for (auto it = mp.begin(); it != mp.end(); it++) {
		string v = it->first;
		int id = it->second;
		for (char c = '0'; c <= '1'; c++) {
			// string et = c + v;
			string et = v;
			et.insert(et.begin(), c);
			// cerr << "find et:" << et << endl;
			int l = 1, r = int(et.size()), ans = 0;
			while (l <= r) {
				int mid = l + r >> 1;
				if (mp.count(et.substr(0, mid))) ans = mid, l = mid + 1;
				else r = mid - 1;
			}
			nex[id][c - '0'] = mp[et.substr(0, ans)];
		}
		// cerr << v << ' ' << id << ' ' << nex[id][0] << ' ' << nex[id][1] << endl;
	}
	for (int i = 0; i <= pos(0, 1, cnt); i++) cz[i].reset();
	cz[pos(0, 0, mp[""])] = 1;
	// return;
	int resa, resb, resc, resk;
	for (int cur = 1; ; cur++) {
		for (int i = pos(cur - 1, 1, cnt) + 1; i <= pos(cur, 1, cnt); i++) cz[i].reset();
		// break;
		// cerr << "find cur:" << cur << endl;
		// vec[cur].resize(cnt + 1);
		for (int pel = 1; pel <= cnt; pel++)
			if (cz[pos(cur - 1, 1, pel)].test(k)) {
				resa = cur - 1, resb = 1, resc = pel, resk = k;
				// cerr << "find k:" << cur - 1 << ' ' << 1 << ' ' << pel << ' ' << resk << endl;
				// return;
				string ans;
				while (resa) {
					bool tl = 0;
					for (int i = 1; !tl && i <= cnt; i++)
						for (int type = 0; !tl && type <= 1; type++)
							for (int c = 0; !tl && c < 2; c++) {
								int state = nex[i][c], res = sum[state].first * (resa) + sum[state].second;
								if ((type | (ez[state] >= n)) == resb && state == resc && res <= resk && cz[pos(resa - 1, type, i)].test(resk - res)) {
									--resa, resb = type, resc = i, resk -= res, ans += char(c + '0');
									// cerr << resa << ' ' << resb << ' ' << resc << ' ' << resk << endl;
									tl = 1;
									break;
								}
								// cz[pos(cur, type | ez[state] >= n, state)] |= cz[pos(cur - 1, type, i)] << res;
							}
				}
				// reverse(ans.begin(), ans.end());
				cout << ans << '\n';
				// for (int i = 1; i <= cur - 1; i++) cout << "0";
				// cout << endl;
				// cerr << "find len:" << cur - 1 << endl;
				return;
			}
		for (int i = 1; i <= cnt; i++)
			for (int type = 0; type <= 1; type++)
				if (cz[pos(cur - 1, type, i)].any()) {
					for (int c = 0; c < 2; c++) {
						int state = nex[i][c], res = sum[state].first * cur + sum[state].second;
						cz[pos(cur, type | (ez[state] >= n), state)] |= cz[pos(cur - 1, type, i)] << res;
					}
				}
	}
}
int main() {
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	ios::sync_with_stdio(0), cin.tie(0);
	cin >> cid >> T;
	while (T--) work();
	return 0;
}
/*
0 1
1 1
1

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
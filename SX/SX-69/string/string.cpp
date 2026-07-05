#include<bits/stdc++.h>

#define endl '\n'

#define ll long long
#define int ll
#define ull unsigned ll
#define ld long double

#define PII pair<int, int>
#define vi vector<int>
#define vvi vector<vi>
#define vP vector<PII>
#define fi first
#define se second

using namespace std;

int c;
int n, k;
string s;
int pre[100010];

void init() {    // 4, 5, 6
	int l = 0;
	for(int i = 1;i <= 100005;i ++) {
		if(i < 7) pre[i] = i * (i + 1) / 2;
		if(i == 7) {
			pre[i] = i * (i + 1) / 2 - 1;
			l = i * (i + 1) / 2 - 1;
		}
		if(i > 7) {
			pre[i] = l + n - 1;
			l = l + n - 1;
		}
	}
}

bool check(string t) {     // 1, 2, 3
	int siz = t.size();
	int cnt = 0;
	for(int len = 1;len <= siz;len ++) {
		for(int l = 0;l < siz - len + 1;l ++) {
			string zt = t.substr(l, len);
			cnt += (zt < s);
		}
	}
	return cnt == k;
}

void solve() {
	cin >> n >> k;
	cin >> s;

	if(c == 1 || c == 2 || c == 3) {
		queue<string> q;
		map<string, int> mp;
		q.push(s);
		mp[s] = 1;

		while(! q.empty()) {
			string t = q.front(); q.pop();
			// cout << t << endl;
			if(check(t)) {
				cout << t << endl;
				return ;
			}
			string aa, bb, cc, dd;
			aa = t + "0";
			bb = t + "1";
			cc = "0" + t;
			dd = "1" + t;
			if(mp[aa] == 0 && aa.size() <= 15) {
				q.push(aa);
				mp[aa] = 1;
			}
			if(mp[bb] == 0 && bb.size() <= 15) {
				q.push(bb);
				mp[bb] = 1;
			}
			if(mp[cc] == 0 && cc.size() <= 15) {
				q.push(cc);
				mp[cc] = 1;
			}
			if(mp[dd] == 0 && dd.size() <= 15) {
				q.push(dd);
				mp[dd] = 1;
			}
		}
		cout << "Impossible" << endl;
	}

	if(c == 4 || c == 5 || c == 6) {

		int qqq = n * (n + 1) / 2 - 1;
		if(k <= qqq) {
			cout << "Impossible" << endl;
			return ;
		}
		string t = "";
		int kk = k;    // 还需要的k

		int id = 0;
		for(int i = 1;i <= 100000;i ++) {
			if(pre[i] > kk) {
				id = i - 1;
				break;
			}
		}
		kk -= pre[id];
		for(int i = 1;i <= id;i ++) t = t + "0";

		while(kk != 0) {
			int id = 0;
			for(int i = 1;i <= 100000;i ++) {
				if(pre[i] > kk) {
					id = i - 1;
					break;
				}
			}
			kk -= pre[id];
			t = t + "1";
			for(int i = 1;i <= id;i ++) t = t + "0";
		}
		cout << t << endl;
	}

	if(c == 7 || c == 8 || c == 9) {
		if(k < n * (n + 1) / 2) {
			cout << "Impossible" << endl;
			return ;
		}
		k -= n * (n + 1) / 2 - 1;
		cout << k << endl;
		int id = 0;
		for(int i = 1; ;i ++) {
			if(i * n >= k) {
				id = i;
				break;
			}
		}
		cout << id << endl;
		string t = s;
		int a0 = id * n - k;
		int a1 = id - a0;
		for(int i = 1;i <= a1;i ++) t += "1";
		for(int i = 1;i <= a0;i ++) t += "0";

		cout << t << endl;
	}
}

signed main(){
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);

	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);

	int t; cin >> c >> t;
	while(t --) solve();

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


0 5
7 2000
0000000
46 964
0000000000000000000000000000000000000000000000
6 2000
000000
47 296
00000000000000000000000000000000000000000000000
46 459
0000000000000000000000000000000000000000000000


0 5
7 1997
1111111
48 1592
111111111111111111111111111111111111111111111111
1 1997
1
47 560
11111111111111111111111111111111111111111111111
9 1202
111111111
*/
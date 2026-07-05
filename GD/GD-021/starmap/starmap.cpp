#include "starmap.h"
#include <bits/stdc++.h>
using namespace std;
const int maxn = 505;
const int ide = 1;
int C;
void init(int c, int t) {
	C = c;
    return;
}
int use[maxn][maxn], nw, id[maxn][maxn], tot = 0, k;
void do_opt(vector<int> s, int &nw) {
	sort(s.begin(), s.end());
	for (int i = 0; i < s.size(); i++)
		for (int j = i + 1; j < s.size(); j++)
			use[s[i]][s[j]] ^= 1, use[s[j]][s[i]] ^= 1, nw ^= (ide << id[s[i]][s[j]]);
}
vector<vector<int> > opt, res;
vector<int> Tr[maxn];
map<int, int> mp;
int ans, n;
int trans[maxn];
vector<int> t;
void get_trans(int d, int s) {
	if(s == k) {
		trans[++tot] = 0;
		do_opt(t, trans[tot]);
		Tr[tot] = t;
//		cout << tot << endl;
//		for (int i = 1; i <= n; i++)
//			for (int j = i + 1; j <= n; j++)
//				cout << (trans[tot] >> id[i][j] & 1) << " ";
//		cout << trans[tot] << endl;
//		cout << endl;
	//	cout << trans[tot] << endl;
		return ;
	}
	if(d > n)
		return ;
//	cout << d << " " << s << endl; 
	get_trans(d + 1, s);
	t.push_back(d);
	get_trans(d + 1, s + 1);
	t.pop_back();
}
int dx[maxn];
vector<int> px[maxn];
int cnt;
void clr() {
	cnt = 0;
	for (int i = 0; i <= n * (n - 1) / 2; i++)
		dx[i] = 0, px[i].clear();
}
void insert(int x, int pos) {
	vector<int> t; t.push_back(pos);
	for (int i = n * (n - 1) / 2; i >= 1; i--) {
		if((x >> i) & 1) {
			if(dx[i]) {
				x ^= dx[i];
				for (int j = 0; j < px[i].size(); j++)
					t.push_back(px[i][j]); 
			}
			else {
				px[i] = t;
				dx[i] = x;
				cnt++;
				break;
			}
			sort(t.begin(), t.end());
			vector<int> r;
			for (int i = 0; i < t.size(); i++) {
				if(r.size() && r[r.size() - 1] == t[i])
					r.pop_back();
				else
					r.push_back(t[i]);
			}
			t = r;
		}
	}	
}
int ansp, anspt;
void dfs(int d, int s, int K) {
	if(d > n * (n - 1) / 2) {
		if(ans < __builtin_popcount(s)) {
			ans = __builtin_popcount(s), ansp = K, anspt = s;
		//	cout << s << endl;
		}
		return ;
	}
	dfs(d + 1, s, K);
	if(dx[d])
		dfs(d + 1, s ^ dx[d], K | (1 << d));
}
void starmap(int N, int m, int K, int p, std::vector<int> u, std::vector<int> v) {
	n = N, k = K;
	for (int i = 1; i <= n; i++)
		for (int j = 1; j <= n; j++)
			use[i][j] = 0;
	for (int i = 0; i < m; i++)
		use[u[i]][v[i]] = use[v[i]][u[i]] = 1;
	tot = 0; nw = 0;
	for (int i = 1; i <= n; i++)
		for (int j = i + 1; j <= n; j++)
			id[i][j] = ++tot, nw += (1 << id[i][j]) * use[i][j];
//	if(k == 2) {
//		report(n * (n - 1) / 2);
//	//	cout << "adsf" << endl;
//		for (int i = 1; i <= n; i++)
//			for (int j = i + 1; j <= n; j++)
//				if(!use[i][j]) {
//					vector<int> t; t.push_back(i), t.push_back(j);
//					invert(t);
//				}
//		return ;
//	}
	if(n <= 18) {
		mp.clear();
		opt.clear();
		tot = 0; ans = 0;
		t.clear();
		get_trans(1, 0);
		clr();
		for (int i = 1; i <= tot; i++)
			insert(trans[i], i);
		ans = 0;
		if(cnt <= 28)
			dfs(1, nw, 0);
		report(ans);
		//cout << anspt << " " << nw << endl;
		for (int i = 1; i <= n * (n - 1) / 2; i++)
			if(ansp >> i & 1) {
				for (int j = 0; j < px[i].size(); j++)
					invert(Tr[px[i][j]]), nw ^= trans[px[i][j]];
			}
	//	cout << nw << endl;
	}
}

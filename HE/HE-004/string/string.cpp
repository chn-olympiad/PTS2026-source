#include<bits/stdc++.h>

using namespace std;

const int N = 520 , M = 3010;
bool beg;
int n , k;
bitset<M> f[520][520];
string OI , ss;
/*

0 1
1 1
1

*/
int cnt;
string g[1 << 16];
bool ed;
void dfs(int x , string S) {
	g[++ cnt] = S;
	if(x == 15) return ;
	dfs(x + 1 , S + '0');
	dfs(x + 1 , S + '1');
}
bool cmp(string x , string y) { return x.size() < y.size(); }
bool check(string s) {
	int tot = 0;
	bool ok = 0;
	for(int i = 0;i < s.size();i ++) {
		string tmp = "";
		for(int j = i;j < s.size();j ++) {
			tmp += s[j];
			tot += (tmp < OI);
			ok |= (tmp == OI);
		}
	}
	return ((tot == k) && ok);
}
bitset<M> h[2010];
vector<int> ans;
int F(int x) {
	if(x < n) return x * (x + 1) / 2;
	return n * (n - 1) / 2 + (x - n + 1) * (n - 1);
}

signed main() {
	cerr << (&ed - &beg) * 1.0 / 1024 / 1024 << "\n";
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0); cout.tie(0);
	int c , T; cin >> c >> T;
	while(T --) {
		cin >> n >> k >> OI;
		if(c <= 3) {
			cnt = 0;
			dfs(0 , "");
			sort(g + 1 , g + cnt + 1 , cmp);
			bool ok = 0;
			for(int i = 1;i <= cnt;i ++) {
				if(check(g[i])) { ok = 1; cout << g[i] << "\n"; break; }
			}
			if(!ok) cout << "Impossible\n";
			continue;
		}
		bool f1 = 1;
		for(int i = 1;i <= n;i ++) if(OI[i - 1] == '1') f1 = 0;
		if(f1) {
			ans.clear();
			for(int i = 1;i <= 2000;i ++) h[i].reset();
			h[0][0] = 1;
			for(int i = n;i <= 2000;i ++) if(F(i) <= k) h[i][F(i)] = 1;
			for(int i = n;i <= 2000;i ++) {
				if(h[i][k]) {
					int p = i;
					while(i) {
						if(i >= n && F(i) == k) { ans.push_back(i); break; }
						for(int j = 1;j < i;j ++)
							if(h[i - j - 1][k - F(j)])
								{ ans.push_back(j); i = i - j - 1; k -= F(j); break; }
					}
					break;
				}
				for(int j = 1;j + i + 1 <= 2000;j ++) {
					if(F(j) <= k) h[i + j + 1] |= (h[i] << F(j));
				}
			}
			if(!ans.size()) cout << "Impossible\n";
			else {
				for(int i = 0;i < ans.size();i ++) {
					for(int j = 1;j <= ans[i];j ++) cout << 0;
					if(i + 1 != ans.size()) cout << 1;
				}
				cout << "\n";
			}
			continue;
		}
		cnt = 0;
		dfs(0 , "");
		sort(g + 1 , g + cnt + 1 , cmp);
		bool ok = 0;
		for(int i = 1;i <= cnt;i ++) {
			if(check(g[i])) { ok = 1; cout << g[i] << "\n"; break; }
		}
		if(!ok) cout << "Impossible\n";
//		ss = "";
//		f[0][0][0] = 1;
//		for(int i = 0;i <= 100;i ++) {//
//			int mi = M;
//			for(int j = 0 , w;j <= i;j ++) {
//				w = f[i][0]._Find_first();
//				mi = min(mi , w);
//			}
//			if(mi > k) { cout << "Impossible\n"; break; }
//			bool pp = 0;
//			for(int j = 0;j <= i;j ++) {
//				if(f[i][j][k] && i * (i - 1) / 2 != k) {
//					pp = 1;
//					int L = j , R = k;
//					for(int o = i - 1 , fg;o >= 0;o --) { fg = 0;
//						for(int p = 0;p <= o && !fg;p ++)
//							for(int q = 0;q <= k && !fg;q ++)
//							if(f[o][p][q]) {
//								if(q + ((p + 1 >= n) ? n - 1 : o + 1) == R && p + 1 == L)
//									{ fg = 1 , ss += '1'; break; }
//								if(q + o + 1 == R && !L) { fg = 1; ss += '0'; break; }
//							}
//					}
//					cout << ss << "\n";
//					break;
//				}
//			}
//			if(pp) break;
//			for(int j = 0;j <= i;j ++)
//				for(int o = 0;o <= k;o ++)
//					if(f[i][j][o]) {
//						if(o + ((j + 1 >= n) ? n - 1 : i + 1) <= k)
//							f[i + 1][j + 1][o + ((j + 1 >= n) ? n - 1 : i + 1)] = 1;
//						if(o + i + 1 <= k)
//							f[i + 1][j][o + i + 1] = 1;
//					}
//		}
	}
	return 0;
} 

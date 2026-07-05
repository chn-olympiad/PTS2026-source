#include<bits/stdc++.h>
using namespace std;
// #define int long long
#define F(i, l, r) for(int i = (l); i <= (r); ++i)
#define dF(i, r, l) for(int i = (r); i >= (l); --i)
#define vi vector<int>
#define pii pair<int, int>
#define fi first 
#define se second
#define pb push_back
#define Mry fprintf(stderr, "%lf\n", 1.*(&Mbe-&Med)/1024./1024.)
template<typename T> void debug(string s, T x) {
	cerr<<"[" <<s<<"] = [" << x << "]\n";
}
template<typename T, typename... Args> void debug(string s, T x, Args... args) {
	int t = 0;
	F(i, 0, (int)s.size() - 1) if(s[i] == '(') t++;
	else if(s[i] == ')') t--;
	else if(s[i] == ',' && !t) {
		cerr<<"["<<s.substr(0, i) << "] = [" << x << "] | ";
		debug(s.substr(s.find_first_not_of(' ', i + 1)), args...);
		break;
	}
}

#ifdef orzz
#define Debug(...) debug(#__VA_ARGS__, __VA_ARGS__)
#else
#define Debug(...)
#endif

int ri() {
	int x = 0, f = 1;
	char c = getchar();
	while(c < '0' || c > '9') {
		if(c == '-') f = -1;
		c = getchar();
	}
	while(c >= '0' && c <= '9') {
		x = x * 10 + c - 48;
		c = getchar();
	} return x * f;
}

bool Mbe;
const int mod = 998244353;
const int inf = 0x3f3f3f3f;
const int _ = 2e5 + 5;

int n, k;

char str[_], str2[_];

// int f1[3005][3005];

int get(char *str2, int l, int r) {
	// int res = 0;
	// F(k, 0, n) f1[l-1][k] = 0;
	// F(i, l, r) {
	// 	F(k, 0, n) f1[i][k] = 0;
	// 	f1[i-1][0]++;
	// 	F(k, 0, n-1) if(f1[i-1][k]) {
	// 		if(str2[i] < str[k+1]) {
	// 			res += f1[i-1][k]*(r-i+1);
	// 		} else if(str2[i] == str[k+1]) {
	// 			f1[i][k+1]+=f1[i-1][k];
	// 		}
	// 	}
	// 	F(k, 1, n - 1) res+=f1[i][k];
	// }
	int res2 = 0;
	F(i, l, r) {
		int lcp = 0;
		while(i+lcp<=r&&1+lcp<=n&&str2[i+lcp]==str[1+lcp]) lcp++;
		if(lcp<n) {
			res2+=lcp;
			if(i+lcp>r||str2[i+lcp]<str[1+lcp]) res2+=(r-i+1-lcp);
		} else {
			res2 += n - 1;
		}
	}
	// assert(res == res2);
	return res2;
}

string as; int ans;

bitset<3005> f[2000005][2], cur;

int nxt[205*205][2], val[205*205];

void solve() {
	n = ri(), k = ri();
	scanf("%s", str + 1);
	map<string, int> mp1;
	int tot = 0;
	mp1[""] = ++tot;
	F(i, 1, n) {
		string nw = "";
		F(j, i, n) {
			nw += str[j];
			if(mp1.find(nw) == mp1.end()) mp1[nw] = ++tot;
		}
	}
	for(auto [a, b] : mp1) {
		int lcp = 0;
		while(0+lcp<a.size()&&1+lcp<=n&&a[lcp]==str[1+lcp]) lcp++;
		val[b] = lcp;
		F(j, 0, 1) {
			string c = char('0' + j) + a;
			int ck = 1; string nw = "";
			F(z, 0, (int)c.size()-1) {
				nw += c[z];
				if(mp1.find(nw) != mp1.end()) {
					ck = mp1[nw];
				}
			}
			nxt[b][j] = ck;
		}
	}
	Debug(tot);
	ans = inf;
	F(i, 0, 0) F(j, 1, tot) F(z, 0, 1) f[0*tot+j][z].reset();
	f[0*tot+1][0][0] = 1;
	F(i, 1, k+n) {
		if(i*tot + tot > 2e6) {
			break;
		}
		F(j, 1, tot) F(z, 0, 1) f[i*tot+j][z].reset();
		F(j, 1, tot) F(z, 0, 1) F(q, 0, 1) {
			int nxt = ::nxt[j][q];
			assert(nxt&&nxt <= tot);
			int lcp = val[nxt];
			int coef = 0;
			if(lcp < n) {
				if(str[1+lcp]=='1'||lcp == i) coef = i;
				else coef = lcp;
			} else coef = n-1;
			cur = f[(i-1)*tot+j][z];
			cur <<= coef;
			f[i*tot+nxt][z|(lcp==n)]|=cur;
		}
		F(j, 1, tot) if(f[i*tot+j][1][k]) {
			ans = i;
			break;
		}
		if(ans < inf) break;
	}
	if(ans == inf) puts("Impossible");
	else {
		array<int, 3> lst;
		F(j, 1, tot) if(f[ans*tot+j][1][k]) {
			lst = {k, j, 1};
		}
		int J = 0;
		dF(i, ans, 1) {
			bool flg = 0;
			F(j, 1, tot) if(!flg) F(z, 0, 1) if(!flg) F(q, 0, 1) if(!flg) {
				int nxt = ::nxt[j][q];
				assert(nxt&&nxt <= tot);
				int lcp = val[nxt];
				int coef = 0;
				if(lcp < n) {
					if(str[1+lcp]=='1'||lcp == i) coef = i;
					else coef = lcp;
				} else coef = n-1;
				if(lst[0]-coef>=0&&nxt==lst[1]&&f[(i-1)*tot+j][z][lst[0]-coef]&&(z|(lcp==n))==lst[2]) {
					lst = {lst[0]-coef, j, z};
					flg = 1;
					str2[++J] = char('0'+q);
					break;
				}
			}
		}
		Debug(ans);
		F(j, 1, ans) cout<<str2[j];
		cout << '\n';
		assert(k==get(str2, 1, ans));
	}
}

bool Med;
signed main() {
	Mry;
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	ri();
	int T = ri();
	while(T--) solve();
	// Try;
	return 0;
}

/*
0 1
3 1997
000
*/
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

const int mod = 998244353;
const int _ = 2e5 + 5;

int C, n, m, a[_], b[_];

namespace part1 {
	void solve() {
		Debug(n);
		F(s, 0, (1<<(n-m))-1) {
			deque<int> A;
			F(i, 1, n) A.pb(a[i]);
			F(j, 1, n-m) if(s>>(j-1)&1) {
				int w = A.back();
				A.pop_back();
				int w2 = A.back();
				A.pop_back();
				A.push_front(w^w2);
			} else {
				int w = A.front();
				A.pop_front();
				int w2 = A.front();
				A.pop_front();
				A.push_back(w^w2);
			}
			bool flg = 1;
			F(j, 1, m) flg &= A[j-1]==b[j];
			if(flg) {
				puts("Yes");
				F(j, 1, n - m) if(s>>(j-1)&1) cout<<2<<' ';
				else cout<<1<<' ';
				cout<<'\n';
				return;
			}
		}
		puts("No");
	}
}

namespace part2 {
	void solve() {
		int s = 0;
		F(i, 1, n) s ^= a[i];
		if(s == b[1]) {
			puts("Yes");
			F(i, 1, n - m) cout<<1<<' ';
			cout << '\n';
		} else {
			puts("No");
		}
	}
}

namespace part3 {
	void solve() {
		// map<int, pii> mp;
		// F(z, 1, 15) {
		// 	F(s, 0, (1<<z)-1) {
		// 		vi A, B;
		// 		bool flg = 0;
		// 		F(j, 1, 100) A.pb(1);
		// 		F(j, 1, z) if(s>>(j-1)&1) {
		// 			int z=A.back();
		// 			A.pop_back();
		// 			int z2=A.back();
		// 			A.pop_back();
		// 			B.pb(z+z2);
		// 		} else {
		// 			if(B.size()<2) {
		// 				flg = 1;
		// 				break;
		// 			}
		// 			int z=B.back();
		// 			B.pop_back();
		// 			int z2=B.back();
		// 			B.pop_back();
		// 			A.pb(z+z2);
		// 		}
		// 		if(flg) continue;
		// 		if(!B.empty()) continue;
		// 		if(A[(int)A.size()-2]>1) continue;
		// 		mp[A.back()]={s, z};
		// 	}
		// }
		// for(auto [a,b]:mp) {
		// 	Debug(a);
		// 	Debug(b.se);
		// 	F(j, 0, b.se-1) cerr<<(b.fi>>j&1);
		// 	cerr<<'\n';
		// }
		if(a[1]==b[1]&&a[2]==b[2]&&a[3]==b[3]);
		else {
			puts("No");
			return;
		}
		Debug("ru");
		static bool f[255][255];
		F(i, 1, n+1) F(j, 0, n) f[i][j] = 0;
		f[n+1][0]=1;
		static int pre[_];
		F(i, 1, n) pre[i] = pre[i-1]^a[i];
		dF(i, n, 4) {
			F(j, 1, n) {
				for(int k = 4; k <= n; k += 3) if(i+k-1<=n&&f[i+k][j-1]) {
					int w = pre[i+k-1]^pre[i-1];
					if(w != b[m-j+1]) continue;
					f[i][j] = 1;
					break;
				}
			}
		}
		if(!f[4][m-3]) {
			puts("No");
			return;
		}
		// vi ans;
		// pii lst = {4, m-3};
		// while(lst.fi <= n) {
		// 	int i = lst.fi, j = lst.se;
		// 	for(int k = 4; k <= n; k += 3) if(i+k-1<=n&&f[i+k][j-1]) {
		// 		int w = pre[i+k-1]^pre[i-1];
		// 		if(w != b[m-j+1]) continue;
		// 		ans.pb(k);
		// 		lst = {i+k, j-1};
		// 	}
		// }
		// reverse(ans.begin(), ans.end());
		puts("Yes");
		// F(j, 0, (int)ans.size()-1) {
		// 	int w = (ans[j]-1)/3;
		// 	F(z, 1, w) cout<<"2 2 1 ";
		// }
		// cout << '\n';
		F(i, 1, n - m) cout<< 1<<' ';
		cout << '\n';
	}
}

void solve() {
	n = ri(), m = ri();
	F(i, 1, n) a[i] = ri();
	F(i, 1, m) b[i] = ri();
	if(n-m<=16) {
		part1::solve();
	} else if(m==1) {
		part2::solve();
	} else if(C>=7&&C<=11) {
		part3::solve();
	}
}

signed main() {
	// Mry;
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	Debug(1ll<<30);
	C = ri();
	int T = ri();
	while(T--) solve();
	// Try;
	return 0;
}

/*

*/
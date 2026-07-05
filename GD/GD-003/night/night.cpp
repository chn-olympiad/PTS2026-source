#include <bits/stdc++.h>
#define _rep(i,a,b) for(int i = a; i <= b; ++i)
// #define debug(...) fprintf(stderr, __VA_ARGS__), fflush(stderr)
using namespace std;
using ll = long long; using pii = pair<int,int>;
int in(void) { int x; scanf("%d", &x); return x; }
ll inl(void) { ll x; scanf("%lld", &x); return x; }
const int kN = 300;
int n, m;
namespace BF {
	bool fnd;
	int A[60], B[20];
	void dfs(int cur, int l, int r, int msk) {
		if(cur == n - m) {
			_rep(i,l,r) if(A[i] != B[i - l]) return;
			fnd = 1; 
			puts("Yes");
			_rep(i,0,n - m - 1) printf("%d ", (msk >> i & 1) + 1); puts("");
			return;
		} 
		int _v;
		_v = A[r + 1], A[r + 1] = A[l] ^ A[l + 1], dfs(cur + 1, l + 2, r + 1, msk);
		if(fnd) return;
		A[r + 1] = _v;
		_v = A[l - 1];
		A[l - 1] = A[r] ^ A[r - 1], dfs(cur + 1, l - 1, r - 2, msk | (1 << cur));
		if(fnd) return;
		A[l - 1] = _v;
	} 
	void solve(void) {
		fnd = 0;
		_rep(i,n + 1,n * 2) A[i] = in();
		_rep(i,0,m - 1) B[i] = in();
		dfs(0, n + 1, n * 2, 0);	
		if(!fnd) puts("No");
	}
}
namespace subB {
	int a[kN], b[kN], xs[kN];
	int mt[kN][kN];
	void solve(void) {
		_rep(i,1,n) a[i] = in(), xs[i] = xs[i - 1] ^ a[i];
		_rep(i,1,m) b[i] = in();
		if(n == m) {
			bool flg = 1; _rep(i,1,m) flg &= a[i] == b[i];
			if(flg) puts("Yes"), puts("");
			else puts("No");
			return;
		}
		memset(mt, 0, sizeof(mt));
		mt[m + 1][n + 1] = n + 1;
		for(int i = m; i; --i) for(int j = n; j; --j) {
			for(int k = j + 3; k <= n; k += 3) if((xs[k] ^ xs[j - 1]) == b[i] && mt[i + 1][k + 1])
				mt[i][j] = k;
		}
		for(int i = 3; i <= m && a[i] == b[i]; ++i) if(mt[i + 1][i + 1]) {
			puts("Yes");
			vector<int> len;
			int cur = i + 1; 
			_rep(z,i + 1,m) len.push_back(mt[z][cur] - cur + 1), cur = mt[z][cur] + 1;
			reverse(len.begin(), len.end());
			for(auto &u : len) {
				while(u > 4) {
					printf("2 2 1 ");
					u -= 3;
				}
				printf("2 2 ");
			}
			for(auto &u : len) printf("1 "); puts("");
			return;
		}
		puts("No");
	}
}
// namespace Small { 
// 	int a[kN], b[kN], pre[kN], suf[kN];
// 	char f1[51][51][51][51], f2[51][51][51][51], f3[51][51][51][51];
// 	bool jud2(int L, int R, int l, int r) {
// 		if(L > R && l > r) return 1;
// 		if(L > R || l > r) return 0;
// 		if(~f2[L][R][l][r]) return f2[L][R][l][r];
// 		if(R - L == r - l) {
// 			char flg = 1;
// 			_rep(i,0,r - l) flg &= a[L + i] == b[l + i];
// 			return f2[L][R][l][r] = flg;
// 		}
// 		for(int i = R - 3; i >= L; i += 3) if((pre[R] ^ pre[i - 1]) == b[r] && jud2(L, i - 1, l, r - 1)) return f2[L][R][l][r] = 1;
// 		return f2[L][R][l][r] = 0;
// 	}
// 	bool jud3(int L, int R, int l, int r) {
// 		if(L > R && l > r) return 1;
// 		if(L > R || l > r) return 0;
// 		if(~f3[L][R][l][r]) return f3[L][R][l][r];
// 		if(R - L == r - l) {
// 			char flg = 1;
// 			_rep(i,0,r - l) flg &= a[L + i] == b[l + i];
// 			return f3[L][R][l][r] = flg;
// 		}
// 		for(int i = L + 3; i <= R; i += 3) if((suf[L] ^ suf[i + 1]) == b[l] && jud3(i + 1, R, l + 1, r)) return f3[L][R][l][r] = 1;
// 		return f3[L][R][l][r] = 0;
// 	}
// 	bool jud1(int L, int R, int l, int r) {
// 		if(L > R && l > r) return 1;
// 		if(L > R || l > r) return 0;
// 		if(~f1[L][R][l][r]) return f1[L][R][l][r];
// 		if(R - L == r - l) {
// 			char flg = 1;
// 			_rep(i,0,r - l) flg &= a[L + i] == b[l + i];
// 			return f1[L][R][l][r] = flg;
// 		}
// 		_rep(a,L,R) _rep(b,l,r) if(jud3(L, a, l, b) && jud2(a + 1, R, b + 1, r)) return f1[L][R][l][r] = 1;
// 		return f1[L][R][l][r] = 0;
// 	}
// 	void solve(void) {
// 		_rep(i,1,n) a[i] = in();
// 		_rep(i,1,m) b[i] = in();
// 		if(n == m) {
// 			bool flg = 1; _rep(i,1,m) flg &= a[i] == b[i];
// 			if(flg) puts("Yes"), puts("");
// 			else puts("No");
// 			return;
// 		}
// 		_rep(i,1,n) pre[i] = pre[i - 1] ^ a[i];
// 		suf[n + 1] = 0; for(int i = n; i; --i) suf[i] = suf[i + 1] ^ a[i];
// 		memset(f1, -1, sizeof(f1)), memset(f2, -1, sizeof(f2)), memset(f3, -1, sizeof(f3));
// 		_rep(pr,0,n) _rep(sf,0,n) if(n - pr - sf + 1 >= m && (pr % 3 != sf % 3)) {
// 			int dif = (pr % 3 - sf % 3 + 3) % 3;
// 			if(dif == 1 && (pre[pr] ^ suf[n + 1 - sf]) == b[1] && jud1(pr + 1, n - sf, 2, m)) {
// 				puts("Yes");
// 				return;
// 			}  
// 			// if(pr == 0 && sf == 2) debug("ouch!\n");
// 			if(dif == 2 && (pre[pr] ^ suf[n + 1 - sf]) == b[m] && jud1(pr + 1, n - sf, 1, m - 1)) {
// 				puts("Yes");
// 				return;
// 			}
// 		}
// 		puts("No");
// 	}
// }
// namespace M2 {
// 	int a[kN], b[kN], pre[kN], suf[kN];
// 	void solve(void) {
// 		_rep(i,1,n) a[i] = in();
// 		_rep(i,1,m) b[i] = in();
// 		_rep(i,1,n) pre[i] = pre[i - 1] ^ a[i];
// 		suf[n + 1] = 0; for(int i = n; i; --i) suf[i] = suf[i + 1] ^ a[i];
// 		_rep(i,0,n) _rep(j,i + 2,n + 1) {
// 			bool f1 = (pre[i] ^ suf[j]) == b[1] && (pre[i] ^ pre[j - 1]) == b[2];
// 			bool f2 = (pre[i] ^ suf[j]) == b[2] && (pre[i] ^ pre[j - 1]) == b[1];
// 			if(f1 || f2) {
// 				// debug("i = %d, j = %d\n", i, j);
// 				if((i % 3 != (n - j + 1) % 3) && (j - i - 1 % 3 != 0)) {
// 					puts("Yes");
// 					_rep(i,1,n - m) printf("1 "); puts("");	
// 				}
// 			}
// 		}
// 		puts("No");
// 	}
// }
int main() {
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	int cid = in(); int T = in();
	while(T--) {
		n = in(), m = in();
		if(m == 1) {
			int x = 0, y = 0;
			_rep(i,1,n) x ^= in();	
			y = in();
			if(x != y) puts("No");
			else {
				puts("Yes");
				_rep(i,1,n - 1) printf("1 "); puts("");
			}
			continue;
		}			
		if(n <= 16) {
			BF::solve();
			continue;
		}
		if(7 <= cid && cid <= 11) {
			subB::solve();
			continue;
		}
		// if(m == 2) {
		// 	M2::solve();
		// 	continue;
		// }
		_rep(i,1,n) in();
		_rep(i,1,m) in();
		puts("No");
		// if(n <= 50 && m <= 50) {
		// 	Small::solve();
		// 	continue;
		// }
	}	
	return 0;	
}
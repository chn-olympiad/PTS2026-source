#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/hash_policy.hpp>
using namespace __gnu_pbds;
#define _rep(i,a,b) for(int i = a; i <= b; ++i)
#define debug(...) fprintf(stderr, __VA_ARGS__), fflush(stderr)
using namespace std;
using ll = long long; using pii = pair<int,int>;
int in(void) { int x; scanf("%d", &x); return x; }
ll inl(void) { ll x; scanf("%lld", &x); return x; }
// auto TST = chrono::system_clock::now();
int n, k;
const int kN = 205;
char s[kN]; int b[kN], B[kN];
gp_hash_table<int, int> f[2][kN][1550];
pii trans[kN][2];
struct Node {
	int J, l, cnt, tot;
	// void print(void) {
	// 	debug("(%d %d %d %d)\n", J, l, cnt, tot);
	// }
};
inline int encode(Node x) {
	return x.J + x.l * 2 + x.cnt * 2 * (n + 1) + x.tot * 2 * (n + 1) * (k / 2 + 1);
}
inline Node decode(int x) {
	Node res;
	res.J = x % 2, x /= 2;
	res.l = x % (n + 1), x /= n + 1;
	res.cnt = x % (k / 2 + 1), x /= k / 2 + 1;
	res.tot = x;
	return res;
}
Node operator + (Node a, int c) {
	auto [x, y] = trans[a.l][c];
	a.l = x, a.cnt += y, a.tot += a.cnt + B[a.l], a.J |= a.l == n;
	return a;
}
bool operator == (const Node &a, const Node &b) { return a.J == b.J && a.l == b.l && a.cnt == b.cnt && a.tot == b.tot; }
int main() {
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	in(); int T = in();
	while(T--) {
		n = in(), k = in();
		scanf("%s", s + 1);
		if(n == 1 && s[1] == '0') {
			puts("Impossible");
			continue;
		}
		b[0] = -1;
		_rep(i,2,n) {
			b[i] = b[i - 1];
			while(b[i] && s[i] != s[b[i] + 1]) b[i] = b[b[i]];
			if(s[i] == s[b[i] + 1]) ++b[i];	
		}
		_rep(i,1,n) B[i] = (i < n) + B[b[i]];
		_rep(i,0,n) _rep(t,0,1) {
			int L = 0, cur = i, cnt = 0;
			while(~cur) {
				if(s[cur + 1] == t + '0') L = max(L, cur + 1);
				else cnt += (t + '0') < s[cur + 1];
				cur = b[cur];
			}
			trans[i][t] = pii{L, cnt};
		}
		// Node x=Node{0,0,0,0};
		// x =	x + 0; x.print();
		// x = x + 1; x.print();
		// x = x + 1; x.print();
		// x = x + 1; x.print();
		// x =	x + 0; x.print();
		// x =	x + 0; x.print();
		// continue;
		vector<Node> Q[2]; int cur = 0;
		Q[0].push_back(Node{0, 0, 0, 0}); f[0][0][0][0] = -1;
		bool fnd = 0;
		int STCNT = 0;
		while(1) {
			Q[cur ^ 1].clear();
			if(Q[cur].empty()) break;
			for(auto &a : Q[cur]) _rep(o,0,1) {
				// debug("Get node(%d %d %d %d), o = %d\n", a.J, a.l, a.cnt, a.tot, o);
				Node b = a + o;
				// debug("-> (%d %d %d %d)\n", b.J, b.l, b.cnt, b.tot);
				if(b.tot == k && b.J) {
					// debug("FOUND!\n");
					static char stk[10050]; int top = 0;
					stk[++top] = o + '0';
					b = a;
					while(1) {
						int prv = f[b.J][b.l][b.cnt][b.tot];
						if(prv == -1) break;
						Node pre = decode(prv);
						// debug("Get pre (%d %d %d %d)\n", pre.J, pre.l, pre.cnt, pre.tot);
						stk[++top] = ((pre + 1) == b) + '0';
						b = pre;
					}
					for(int i = top; i; --i) putchar(stk[i]); puts("");
					fnd = 1;
					goto end;
				}
				if(!b.J && b.tot + b.cnt * (n - b.l) > k) continue;
				if(b.cnt <= k / 2 && b.tot <= k && f[b.J][b.l][b.cnt].find(b.tot) == f[b.J][b.l][b.cnt].end()) {
					f[b.J][b.l][b.cnt][b.tot] = encode(a);
					++STCNT;
					Q[cur ^ 1].push_back(b);
				}
			}
			cur ^= 1;
			// debug("STCNT = %d\n", STCNT);
		}
		end: 
		if(!fnd) puts("Impossible");
		_rep(a,0,1) _rep(j,0,n) _rep(_,0,k / 2) gp_hash_table<int,int>().swap(f[a][j][_]);
		// _rep(a,0,1) _rep(j,0,n) _rep(_,0,k / 2) f[a][j][_].clear();
		// debug("state count = %d\n", STCNT);
	}
	// chrono::duration<double> tot = chrono::system_clock::now() - TST;
	// debug("Time used = %.6lf\n", tot.count());
	return 0;	
}
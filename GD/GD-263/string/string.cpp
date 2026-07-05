#include <bits/stdc++.h>
using namespace std;
#define eb emplace_back
#define ep emplace
#define fi first
#define se second
#define lbd lower_bound
#define ubd upper_bound
#define all(a) (a).begin(), (a).end()
template <typename T, typename U> T ckmx(T &x, const U &y) { return x = max(x, (T)y); }
template <typename T, typename U> T ckmn(T &x, const U &y) { return x = min(x, (T)y); }

#define file(a) freopen(#a ".in", "r", stdin), freopen(#a ".out", "w", stdout)

const int N = 3005;
int n, k;
char s[N], t[N];

void solve1() {
	fill(s, s + N, s[N - 1]), fill(t, t + N, s[N - 1]);
	cin >> n >> k >> (s + 1);
	for(int len = n; len <= 15; len++) for(int l = 1, r = n; r <= len; l++, r++) {
		copy(s + 1, s + n + 1, t + l);
		for(int st = 0; st < 1 << l - 1; st++) {
			for(int stj = 0; stj < l - 1; stj++) t[stj + 1] = !!(st & 1 << stj) + '0';
//			bool flag = len == 6 && t[1] == '0' && t[2] == '1' && t[3] == '1' && t[4] == '1' && t[5] == '0' && t[6] == '0';
			for(int ts = 0; ts < 1 << len - r; ts++) {
				for(int tsj = 0; tsj < len - r; tsj++) t[len - tsj] = !!(ts & 1 << tsj) + '0';
				int res = 0;
				for(int j = 1; j <= len; j++) {
					int p = 1, q = j;
					while(s[p] == t[q] && (s[p] != s[N - 1] || t[q] != s[N - 1])) p++, q++;
//					if(flag) cout << "(j, p, q) = " << j << ' ' << p << ' ' << q << endl;
					if(s[p] > t[q]) {
						res += len - j + 1;
//						if(flag) cout << "get: " << len - j + 1 << endl;
					}
					else if(s[p] < t[q]) {
						res += p - 1 - (p >= n);
//						if(flag) cout << "get: " << p - 1 << endl;
					} 
					else {
						res += len - j; 
//						if(flag) cout << "get: " << len - j << endl;
					}
				}
//				if(flag) cout << "res = " << res << endl; 
				if(res == k) {
					for(int j = 1; j <= len; j++) cout << t[j]; cout << '\n';
					return;
				}
			}
		}
	} cout << "Impossible\n";
}

int f[N]; pair<int, int> g[N];

void solve2()  {
	
}

void solve3()  {
	
}


int main() {
	file(string);
	ios::sync_with_stdio(false), cin.tie(0), cout.tie(0);
	for(int Sub = 0, Cas = 0, i = (cin >> Sub >> Cas, 1); i <= Cas; i++) Sub <= 3 ? solve1() : Sub <= 6 ? solve2() : solve3();
	cout << flush;
	return 0;
}


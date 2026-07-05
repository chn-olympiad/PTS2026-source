#include <bits/stdc++.h>

#define fir first
#define sec second

#define L(i, j, k) for (int i = (j); i <= (k); ++i)
#define R(i, j, k) for (int i = (j); i >= (k); --i)

#define mkp make_pair
#define epb emplace_back
#define sz(a) (int)(a.size())
#define All(a) begin(a), end(a)
#define mem(a, x) memset(a, x, sizeof(a))

using namespace std;

using ui = unsigned int;
using ll = long long;
using ull = unsigned long long;
using lll = __int128;
using ulll = unsigned __int128;

template<typename T>
void chkmax(T &x, T y) {
	if (x < y) x = y;
}
template<typename T>
void chkmin(T &x, T y) {
	if (x > y) x = y;
}

const int kN = 155;
const int kK = 2305;

int C, T;

int n, k;
int L;

string s;

int nxt[kN], dep[kN];

pair<int, int> trans[kN][2]; // <to, delta>

struct Bitset {

	vector<ull> v;

	Bitset(int len = 0) {
		v.resize((len >> 6) + 2);
		fill(All(v), 0);
	}
	
	void upd(int x) {
		if (0 <= (x >> 6) && (x >> 6) < sz(v))
			v[x >> 6] |= 1ull << (x & 63);
	}
	
	int qry(int x) {
		if (0 <= (x >> 6) && (x >> 6) < sz(v))
			return (v[x >> 6] >> (x & 63)) & 1;
		else
			return 0;
	}
};

void work(Bitset &fr, Bitset &to, int d) {
	L(i, d >> 6, sz(fr.v) - 1) {
		int L = (i << 6) - d, R = ((i + 1) << 6) - 1 - d;
		if ((R >> 6) > sz(to.v) - 1) break;
		if (L < 0) {
			to.v[0] |= fr.v[i] >> -L;
		} else {
			to.v[L >> 6] |= fr.v[i] << (L & 63);
			to.v[R >> 6] |= fr.v[i] >> (63 - (R & 63));
		}
	}
	/*
	L(i, d, k) {
		if (fr.qry(i)) {
			to.upd(i - d);
		}
	}
	*/
}

vector<Bitset> f[kK][2][kN];

int main() {
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);

	ios::sync_with_stdio(false);
	cin.tie(0), cout.tie(0);
	
	cin >> C >> T;
	while (T--) {
		cin >> n >> k;
		L = k + n * 2;
		cin >> s; s = " " + s;
		L(l, 0, L) {
			L(t, 0, 1) {
				L(x, 0, n) {
					if (!l) f[l][t][x].resize(k + 1);
					else f[l][t][x].resize(k / l + 1);
					int lim = !l ? k : k / l;
					L(y, 0, lim) {
						f[l][t][x][y] = Bitset(k - l * y);
					}
					/*
					for (auto &it : f[l][t][x]) {
						// it.reset();
						it = Bitset(k - );
					}
					*/
				}
			}
		}
		mem(nxt, 0), mem(dep, 0);
		L(i, 2, n) {
			int cur = nxt[i - 1];
			while (cur && s[cur + 1] != s[i]) cur = nxt[cur];
			if (s[cur + 1] == s[i]) ++cur;
			nxt[i] = cur;
			// cerr << "nxt : " << i << ' ' << nxt[i] << '\n';
		}
		L(i, 1, n) {
			dep[i] = dep[nxt[i]] + 1;
		}
		L(i, 0, n) {
			L(t, 0, 1) {
				trans[i][t] = mkp(0, 0);
				int cur = i;
				if (cur == n) cur = nxt[cur];
				while (cur && s[cur + 1] != t + '0') {
					cur = nxt[cur];
				}
				if (s[cur + 1] == t + '0') ++cur;
				trans[i][t].fir = cur;
				cur = i;
				if (cur == n) cur = nxt[cur];
				while (1) {
					if (s[cur + 1] > t + '0') ++trans[i][t].sec;
					if (!cur) break;
					cur = nxt[cur];
				}
				// cerr << "trans : " << i << ' ' << t << ' ' << trans[i][t].fir << ' ' << trans[i][t].sec << '\n';
			}
		}
		L(l, 0, 0) {
			L(t, 1, 1) {
				L(x, 0, n) {
					int lim = !l ? k : k / l;
					L(y, 0, lim) {
						f[l][t][x][y].upd(k);
					}
				}
			}
		}
		bool ok = false;
		L(l, 1, L) {
			L(t, 0, 1) {
				L(x, 0, n) {
					int lim = !l ? k : k / l;
					L(y, 0, lim) {
						L(a, 0, 1) {
							int to_x = trans[x][a].fir;
							int to_y = y + trans[x][a].sec;
							int to_t = t | (to_x == n);
							int lim_to_y = !(l - 1) ? k : k / (l - 1);
							int delta = to_y + dep[to_x];
							if (to_x == n) --delta;
							if (to_y <= lim_to_y)
								work(f[l - 1][to_t][to_x][to_y], f[l][t][x][y], delta);
						}
						/*
						cout << "f " << l << ' ' << t << ' ' << x << ' ' << y << ": ";
						L(i, 0, k) {
							if (f[l][t][x][y].qry(i))
								cout << i << ' ';
						} 
						cout << '\n';
						*/
					}
				}
			}
			if (f[l][0][0][0].qry(0)) {
				ok = true;
				// cout << l << '\n';
				int t = 0, x = 0, y = 0, z = 0;
				string ans;
				R(i, l, 1) {
					L(a, 0, 1) {
						int to_x = trans[x][a].fir;
						int to_y = y + trans[x][a].sec;
						int to_t = t | (to_x == n);
						int lim_to_y = !(i - 1) ? k : k / (i - 1);
						int delta = to_y + dep[to_x];
						if (to_x == n) --delta;
						if (to_y <= lim_to_y && f[i - 1][to_t][to_x][to_y].qry(z + delta)) {
							ans += (char)(a + '0');
							t = to_t, x = to_x, y = to_y, z += delta;
							break;
						}
					}
				}
				cout << ans << '\n';
				break;
			}
		}
		if (!ok) cout << "Impossible\n";
	}
	return 0;
}

#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long ULL;

int c, cT, n, K, to[205][2], nw[205], val[205][2], tot, vis[205], is[205][205][2]; // nw: if already in i, new positions included  val: new prefix
unordered_map<ULL, int> mp;
char s[205], t[3005];
ULL id(int x, int y, int z, int w) { return x * (1ll << 48) + y * (1ll << 32) + z * (1ll << 16) + w; }

bool cmp(char *S, char *T, int N, int M) {
	for (int i = 1; i <= min(N, M); i++) if (S[i] != T[i]) return S[i] < T[i];
	return 0;
}

void prework() {
	memset(is, 0, sizeof is);
	// calc new prefix
	for (int i = 0; i <= n; i++) {
		val[i][0] = val[i][1] = to[i][0] = to[i][1] = 0;
		for (int o : {0, 1}) {
			t[i + 1] = o + '0';
			for (int j = 1; j <= i + 1; j++) {
				int flg = 1;
				for (int k = j; k <= i + 1; k++) flg &= (t[k] == s[k - j + 1]);
				if (flg) val[i][o] += (is[i][j][o] = (i - j + 2 != n)), to[i][o] = max(to[i][o], i - j + 2);
			}
		} t[i + 1] = s[i + 1];
	}
	// calc poop
	memset(vis, 0, sizeof vis);
	for (int i = 0; i <= n; i++) {
		nw[i] = 0, t[i + 1] = '0';
		for (int j = 1; j <= i + 1; j++) if (!vis[j] && cmp(t + j - 1, s, i - j + 2, n)) vis[j] = (s[i + 1] == '0'), nw[i]++;
		t[i + 1] = s[i + 1];
	}
//	for (int i = 0; i <= n; i++) printf("%d %d %d %d %d\n", to[i][0], to[i][1], nw[i], val[i][0], val[i][1]);
}

struct Bitset {
	vector<ULL> r; int len;
	void init(int l) { r.assign((len = (l >> 6) + 2), 0); }
	ULL test(int x) { return !!(r[x >> 6] & (1ull << (x & 63))); }
	void set(int x) { r[x >> 6] |= (1ull << (x & 63)); }
	void clear() { vector<ULL>().swap(r), len = 0; }
	bool empty() { bool flg = true; for (int i = 0; i < len; i++) flg &= !r[i]; return flg; }
	friend void operator|= (Bitset &x, Bitset y) { for (int i = 0; i < x.len; i++) x.r[i] |= y.r[i]; }
} f[6000005], ret;
Bitset operator<< (Bitset &x, int y) {
	ret.init(K);
	for (int i = ret.len - 1; ~i; i--) {
		if (i >= (y >> 6)) ret.r[i] = (x.r[i - (y >> 6)] << (y & 63)) | (i > (y >> 6) && (y % 64 != 0) ? (x.r[i - (y >> 6) - 1] >> (64 - (y & 63))) : 0);
		else ret.r[i] = 0;
	}
	return ret;
}

void trns(int d, int i, int j, int k, int o, int lev) {
//	printf("[%d %d %d %d %d %d]\n", d, i, j, k, o, lev);
	if (mp.find(id(i, j, k, o)) == mp.end()) mp[id(i, j, k, o)] = ++tot, f[tot].init(K);
	int tmp = mp[id(i, j, k, o)];
	f[tmp] |= f[d] << lev;
}

void calc(int pos, int J, int L, int O, int now) {
	for (int i = pos; i; i--) {
//		printf("[%d %d %d %d %d]\n", pos, J, L, O, now);
		for (int j = 0; j <= min(i - 1, n); j++) {
			for (int k = 0; k <= i - 1; k++) {
				for (int o : {0, 1}) if (mp.find(id(i - 1, j, k, o)) != mp.end()) {
					int tmp = mp[id(i - 1, j, k, o)];
					for (int o1 : {0, 1}) if (to[j][o1] == J && k + (!o1) * nw[j] == L && (o || to[j][o1] == n) == O && now >= val[j][o1] + k + (!o1) * nw[j] && f[tmp].test(now - (val[j][o1] + k + (!o1) * nw[j]))) {
						t[i] = o1 + '0', J = j, L = k, O = o, now -= val[j][o1] + k + (!o1) * nw[j];
						goto die;
					}
				}
			}
		}
		die:;
	}
	for (int i = 1; i <= pos; i++) putchar(t[i]);
	puts("");
}

void work() {
	scanf("%d %d %s", &n, &K, s + 1);
	if (n == 1 && s[1] == '0') return puts("Impossible"), void();
	if (n == 2 && s[1] == '0' && s[2] == '0') {
		if (K == 1) puts("Impossible");
		else {
			for (int i = 1; i <= K; i++) putchar('0');
			puts("");
		}
		return;
	}
	prework(), f[mp[id(0, 0, 0, 0)] = ++tot].init(K), f[1].set(0);
	for (int i = 1; ; i++) {
		bool flg = true;
		for (int j = 0; j <= min(i - 1, n); j++) {
			for (int k = 0; k <= i - 1; k++) {
				for (int o : {0, 1}) if (mp.find(id(i - 1, j, k, o)) != mp.end()) {
					int tmp = mp[id(i - 1, j, k, o)];
					if (f[tmp].empty()) continue;
					flg = false;
					for (int o1 : {0, 1}) trns(tmp, i, to[j][o1], k + (!o1) * nw[j], o || (to[j][o1] == n), val[j][o1] + k + (!o1) * nw[j]);
				}
			}
		}
		for (int j = 0; j <= min(i, n); j++) {
			for (int k = 0; k <= i; k++) {
				if (mp.find(id(i, j, k, 1)) != mp.end()) {
					if (f[mp[id(i, j, k, 1)]].test(K)) {
						return calc(i, j, k, 1, K);
					}
				}
			}
		}
		if (flg) break;
	}
	puts("Impossible");
}

void clr() {
//	cerr << tot << endl;
	for (int i = 1; i <= tot; i++) f[i].clear();
	unordered_map<ULL, int>().swap(mp), tot = 0;
}

int main() {
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	scanf("%d %d", &c, &cT);
	while (cT--) work(), clr();
	return 0;
}

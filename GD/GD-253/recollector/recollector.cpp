#include <iostream>
#include <cstdio>
#include <algorithm>
#include <cstring>
#include <vector>
#define mems(x, v) memset((x), (v), sizeof (x))
#define mcpy(x, y) memcpy((x), (y), sizeof (x))
using namespace std;
typedef pair <int, int> pii;
typedef long long ll;
typedef unsigned long long ull;
typedef long double wisdom;

const int N = 5005, mod = 998244353;
inline int qpow(int x, int y) {int t = 1; while (y) {if (y & 1) t = 1ll * t * x % mod; x = 1ll * x * x % mod, y >>= 1;} return t;}

struct Edge {int now, nxt;} e[N << 1]; int head[N], cur;
void add(int u, int v) {e[++cur].now = v, e[cur].nxt = head[u], head[u] = cur;}
int n, fat[N], le[N], dp[N][N], inv[N], temp[N], sakuraba[N][N], fsl[N], w[N];
vector <int> T; int S[N], sl;
void ins(int u) {
	sl += le[u];
	for (int i = 0; i <= sl; i++) temp[i] = 0;
	for (int i = 0; i <= sl - le[u]; i++) if (S[i]) for (int l = 1; l <= le[u]; l++) if (dp[u][l]) temp[i + l] = (temp[i + l] + 1ll * S[i] * dp[u][l]) % mod;
	for (int i = 0; i <= sl; i++) S[i] = temp[i];
}
void dvd(int l, int r) {
	if (l == r) {
		int u = T[l]; fsl[u] = sl; for (int i = 0; i <= sl; i++) sakuraba[u][i] = S[i];
		return;
	}
	vector <int> ord(sl + 1); int nwsl = sl;
	for (int i = 0; i <= sl; i++) ord[i] = S[i];
	
	int mid = (l + r) >> 1;
	for (int i = mid + 1; i <= r; i++) ins(T[i]);
	dvd(l, mid);
	sl = nwsl; for (int i = 0; i <= sl; i++) S[i] = ord[i];
	
	for (int i = l; i <= mid; i++) ins(T[i]);
	dvd(mid + 1, r);
	sl = nwsl; for (int i = 0; i <= sl; i++) S[i] = ord[i];
	ord.clear(), ord.shrink_to_fit();
}
void dfs(int u, int fa) {
	fat[u] = fa, le[u] = 1; vector <int> son;
	for (int i = head[u], v; i; i = e[i].nxt) if ((v = e[i].now) != fa) dfs(v, u), le[u] = max(le[u], le[v] + 1), son.push_back(v);
	if (son.empty()) {dp[u][1] = 1; return;}
	T = son; sl = 0; mems(S, 0), S[0] = 1; dvd(0, son.size() - 1);
	for (int v : son) {
		w[v] = 0;
		for (int l = 1; l <= le[v]; l++) {
			int tot = 0;
			for (int i = 0; i <= fsl[v]; i++) tot = (tot + 1ll * l * inv[i + l] % mod * sakuraba[v][i] % mod * dp[v][l]) % mod;
			(dp[u][l + 1] += tot) %= mod, (w[v] += tot) %= mod;
		}
	}
}
void solve() {
	int ans = 0; scanf("%d", &n), cur = 0;
	inv[1] = 1; for (int i = 2; i <= n; i++) inv[i] = 1ll * inv[mod % i] * (mod - mod / i) % mod;
	for (int i = 1; i <= n; i++) {head[i] = 0; for (int j = 0; j <= n; j++) dp[i][j] = 0;}
	for (int i = 1, u, v; i < n; i++) scanf("%d%d", &u, &v), add(u, v), add(v, u);
	dfs(1, 0);
	for (int i = 2; i <= n; i++) w[i] = (mod + 1 - w[i]) % mod;
	for (int u = 1; u <= n; u++) for (int i = u; i != 1; i = fat[i]) (ans += w[i]) %= mod;
	printf("%d\n", ans);
}
int main() {
	freopen("recollector.in", "r", stdin); freopen("recollector.out", "w", stdout);
	int T; scanf("%*d%d", &T); while (T--) solve();
	return 0;
}

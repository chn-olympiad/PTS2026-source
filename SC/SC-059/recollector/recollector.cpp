#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int tc, T;

const int N = 5005, P = 998244353;

int qpow(int a, int b) {
	int c = 1;
	while (b) {
		if (b & 1) c = 1ll * c * a % P;
		a = 1ll * a * a % P, b >>= 1;
	}
	return c;
}
int Inv(int a) {return qpow(a, P - 2);}

int n;
vector<int> e[N];

int inv[N];
int siz[N], mxdep[N], sumdep[N], prob[N][N], spre[N][N], spost[N][N], sspr[N], sspo[N], tmp[N], ssp[N];
int label[N];
int ans;

void dfs1(int u, int f) {
	mxdep[u] = 0, siz[u] = 1;
	for (int v : e[u]) if (v ^ f) {
		dfs1(v, u);
		siz[u] += siz[v];
		mxdep[u] = max(mxdep[u], mxdep[v]);
	}
	mxdep[u] ++;
}

void dfs2(int u, int f) {
	
	if (mxdep[u] == 1) {
		prob[u][1] = 1;
		sumdep[u] = 1;
		return;
	}
	
	sort(e[u].begin(), e[u].end(), [=](int i, int j) {
		return mxdep[i] < mxdep[j];
	});
	for (int v : e[u]) if (v ^ f) dfs2(v, u);
	
	int now = 0;
	for (int i = 0; i <= n; i ++) spre[0][i] = 1;
	sspr[0] = 0;
	
	sumdep[u] = 0;
	for (int v : e[u]) if (v ^ f) {
		label[v] = ++ now;
		for (int i = 0; i <= sumdep[u] + mxdep[v]; i ++) tmp[i] = 0;
		for (int i = 0; i <= sumdep[u]; i ++)
			for (int j = 1; j <= mxdep[v]; j ++)
				tmp[i + j] = (tmp[i + j] + 1ll * spre[label[v] - 1][i] * prob[v][j]) % P;
				
		for (int i = 0; i <= sumdep[u] + mxdep[v]; i ++) spre[label[v]][i] = tmp[i];
		sspr[label[v]] = (sumdep[u] += mxdep[v]);
	}
	sumdep[u] = 0;
	
	for (int i = 0; i <= n; i ++) spost[now + 1][i] = 1;
	sspo[now + 1] = 0;
	
	reverse(e[u].begin(), e[u].end());
	for (int v : e[u]) if (v ^ f) {
		for (int i = 0; i <= sumdep[u] + mxdep[v]; i ++) tmp[i] = 0;
		for (int i = 0; i <= sumdep[u]; i ++)
			for (int j = 1; j <= mxdep[v]; j ++)
				tmp[i + j] = (tmp[i + j] + 1ll * spost[label[v] + 1][i] * prob[v][j]) % P;
				
		for (int i = 0; i <= sumdep[u] + mxdep[v]; i ++) spost[label[v]][i] = tmp[i];
		sspo[label[v]] = (sumdep[u] += mxdep[v]);
	}
	
	for (int i = 0; i <= mxdep[u]; i ++) prob[u][i] = 0;
	
	for (int v : e[u]) if (v ^ f) {
		int pre = label[v] - 1, post = label[v] + 1;
		for (int i = 0; i <= sspr[pre] + sspo[post]; i ++) ssp[i] = 0;
		for (int s1 = 0; s1 <= sspr[pre]; s1 ++)
			for (int s2 = 0; s2 <= sspo[post]; s2 ++)
				ssp[s1 + s2] = (ssp[s1 + s2] + 1ll * spre[pre][s1] * spost[post][s2] % P) % P;
		int pans = 0;
		for (int i = 1; i <= mxdep[v]; i ++) {
			for (int ss = 0; ss <= sspr[pre] + sspo[post]; ss ++) {
				int nans = 1ll * prob[v][i] * ssp[ss] % P * i % P * inv[ss + i] % P;
				(pans += nans) %= P;
				prob[u][i + 1] = (prob[u][i + 1] + nans) % P;
			}
		}
		ans = (ans + 1ll * (1 - pans + P) * siz[v]) % P;
	}
	
}

void process() {
	
	cin >> n, ans = 0;
	
	for (int i = 1; i <= n; i ++) e[i].clear();
	for (int i = 1; i < n; i ++) {
		int u, v; cin >> u >> v;
		e[u].push_back(v), e[v].push_back(u);
	}
	
	dfs1(1, 0);
	dfs2(1, 0);
		
	cout << ans << "\n";
	
}

int main() {
	
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	ios::sync_with_stdio(0), cin.tie(0);
	
	for (int i = 1; i <= 5000; i ++) inv[i] = Inv(i);
	
	cin >> tc >> T;
	while (T --) process();
	
	return 0;
} // last dance
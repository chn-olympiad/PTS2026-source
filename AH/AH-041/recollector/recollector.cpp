#include<iostream>
#include<cstring>
//#include<bits/extc++.h>
using namespace std;
#define int long long
#define MOD (998244353)
const int N = 5005;
struct Edge {
	int To, Next;
} E[4 * N];
int Cnt, H[2 * N];
void Add(int u, int v) {
	E[++Cnt].To = v; E[Cnt].Next = H[u];
	H[u] = Cnt;
	return ;
}
int c, t, n;
int Gcd(int a, int b) {
	return  b == 0 ? a : Gcd(b, a % b);
}
int Qpow(int a, int b) {
	if (b == 0) return 1;
	if (b == 1) return a % MOD;
	int t = Qpow(a, b / 2);
	return t * t % MOD * (b % 2 ? a : 1) % MOD;
}
int Inv(int a) {
	return Qpow(a, MOD - 2);
}
int MarkEdge[2 * N], AllME[2 * N], Childs[2 * N];
void Dfs(int Idx, int Fa) {
	int Count = 0;
	for (int i = H[Idx]; i; i = E[i].Next) {
		int j = E[i].To;
		if (j == Fa) continue;
		Dfs(j, Idx);
		Count = max(Count, MarkEdge[j]);
		AllME[Idx] += MarkEdge[j];
		//Childs[Idx] += (Childs[j]);//New
	}
	//Childs[Idx] += 1;
	MarkEdge[Idx] = Count + 1;
	return ;
}
int Expect[2 * N];
int Ans = 0;
void Dfs2(int Idx, int Fa) {
	Ans += Expect[Idx];
	Ans %= MOD;
	for (int i = H[Idx]; i; i = E[i].Next) {
		int j = E[i].To;
		if (j == Fa) continue;
		Expect[j] = (Expect[Idx] + (AllME[Idx] - MarkEdge[j])  % MOD * Inv(AllME[Idx]) % MOD) % MOD;
		//Ans = (Ans + Childs[j] * (AllME[Idx] - MarkEdge[j]) % MOD * Inv(AllME[Idx])) % MOD;
		Dfs2(j, Idx);
	}
	return ;
}
signed main() {
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	ios::sync_with_stdio(false);
	//cout << (57 * Inv(10)) % MOD;
	cin >> c >> t;
	while (t--) {
		Ans = 0;
		memset(H, 0, sizeof H);
		memset(AllME, 0, sizeof AllME);
		Cnt = 0;
		cin >> n;
		for (int i = 1; i < n; ++i) {
			int u, v;
			cin >> u >> v;
			Add(u, v);
			Add(v, u);
		}
		Dfs(1, 0);
		//for (int i = 1; i <= n; i++) cout << MarkEdge[i] << ' ';
		//cout << '\n';
		Dfs2(1, 0);
		
		cout << Ans << '\n';
	}
	return 0;
}
//8pts

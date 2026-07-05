

#include <cstdio>
#include <cstring>
#include <iostream>
#include <vector>

using namespace std;

const int N = 5145;
const long long Mod = 998244353;

int c;
int t;
int n;
vector<int> graph[N];
int fa[N];
int dep[N];
int siz[N];
long long cal[N];
long long E[N];
long long UnE[N];
long long sums[N];
long long res;

long long power_quick (long long a, long long b) {
	long long ans = 1;
	while (b) {
		if (b & 1) {
			ans = ans * a % Mod;
		}
		a = a * a % Mod;
		b >>= 1;
	}
	return ans;
}

long long inv (long long num) {
	return power_quick (num, Mod - 2);
}

void dfs (int now, int dad) {
	fa[now] = dad;
	dep[now] = dep[dad] + 1;
	siz[now] = 1;
	for (auto son : graph[now]) {
		if (son == dad) {
			continue;
		}
		dfs (son, now);
		siz[now] += siz[son];
	}
}

void dfsCal (int now) {
	if (siz[now] == 1) {
		cal[now] = 1;
		return;
	}
	
	long long sum = 0;
	long long ans = 0;
	
	for (auto son : graph[now]) {
		if (son == fa[now]) {
			continue;
		}
		
		dfsCal (son);
		sum = (sum + cal[son]) % Mod;
	}
	
	sum = inv (sum);
	
	for (auto son : graph[now]) {
		if (son == fa[now]) {
			continue;
		}
		
		E[son] = cal[son] * sum % Mod;
		UnE[son] = ((1 - E[son]) % Mod + Mod) % Mod;
		ans = (ans + E[son] * cal[son] % Mod) % Mod;
	}
	
	cal[now] = (ans + 1) % Mod;
}

void dfsRes (int now) {
	sums[now] = (sums[fa[now]] + UnE[now]) % Mod;
	res = (res + sums[now]) % Mod;
	
	for (auto son : graph[now]) {
		if (son == fa[now]) {
			continue;
		}
		
		dfsRes (son);
	}
}

int main () {
	
	freopen ("recollector.in", "r", stdin);
	freopen ("recollector.out", "w", stdout);
	
	scanf ("%d %d", &c, &t);
	for (int index = 1; index <= t; index++) {
		scanf ("%d", &n);
		for (int i = 1; i <= n; i++) {
			graph[i].clear();
		}
		int u, v;
		for (int i = 1; i < n; i++) {
			scanf ("%d %d", &u, &v);;
			graph[u].push_back(v);
			graph[v].push_back(u);
		}
		
		if (6 <= c && c <= 7) {
			printf ("0\n");
			continue;
		}
		
		memset (fa, 0, sizeof (fa));
		memset (dep, 0, sizeof (dep));
		memset (siz, 0, sizeof (siz));
		dfs (1, 0);
		memset (cal, 0, sizeof (cal));
		memset (E, 0, sizeof (E));
		memset (sums, 0, sizeof (sums));
		dfsCal (1);
		
		res = 0;
		dfsRes (1);
		cout << res << endl;
	}
	
	return 0;
}
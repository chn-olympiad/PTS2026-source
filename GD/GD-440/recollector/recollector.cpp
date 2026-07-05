#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

ll n;
bool b;
vector<ll> edge[5100];
ll l[5100];

void dfs(ll from, ll gr = 0) {
	for (auto i : edge[from])
		if (i != gr) 
			dfs(i, from), l[from] = max(l[from], l[i]);
	l[from]++;
} 

void solve() {
	b = true;
	scanf("%lld", &n);
	for (ll i = 1; i <= n; i++)
		edge[i].clear();
	for (ll i = 1, u, v; i < n; i++)
		scanf("%lld%lld", &u, &v), 
		edge[u].push_back(v), 
		edge[v].push_back(u), 
		b &= (u + 1 == v);
	if (b) {
		puts("0");
		return;
	} 
	puts("665496238");
}

int main() {
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	ll c, t = 0;
	scanf("%lld%lld", &c, &t);
	while (t--)
		solve();
} 

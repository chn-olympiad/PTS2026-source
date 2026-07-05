#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const int N = 5005;
const ll M = 998244353;
ll n;
vector<ll> son[N];
ll dep[N], ans[N], answer, fa[N];

ll inv(ll x, ll y) {
	ll z = 1;
	while(y){
		if(y & 1)z = (z * x) % M;
		x = (x * x) % M;
		y >>= 1;
	}
	return z;
}

void dfs(int x) {
	ll sum = 0;
	
	for (int i : son[x]) {
		if(i == fa[x])continue;
		fa[i] = x;
		dfs(i);
		sum += dep[i];
		sum %= M;
	}
	ll as = sum;
	sum = inv(sum, M - 2);
	for (int i : son[x]) {
		if(i == fa[x])continue;
		dep[x] = (dep[x] + (dep[i] * dep[i] % M) * sum % M) % M;
		ll gt = ((as - dep[i]) % M + M) % M;
		ans[i] = (sum * gt) % M;
	}
	dep[x] = (dep[x] + 1) % M;
}

void dfs2(int x, ll c) {
	answer += c;
	answer %= M;
	for (int i : son[x]) {
		if(i == fa[x])continue ;
		dfs2(i, (c + ans[i]) % M);
	}
}

void work() {
	scanf("%lld", &n);
	for (int i = 0; i <= n; i++)son[i].clear(), dep[i] = ans[i] = fa[i] = 0;
	for (int i = 1; i < n; i++) {
		int a, b;
		scanf("%d%d", &a, &b);
		son[a].push_back(b);
		son[b].push_back(a);
	}
	answer = 0;
	dfs(1);
	dfs2(1, 0);
	printf("%lld\n", answer);
	return ;
}

int main() {
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	int c, t;
	scanf("%d%d", &c, &t);
	while(t --) {
		work();
	}
	return 0;
}
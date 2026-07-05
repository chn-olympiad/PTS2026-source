//SN-0067 齐君豪  西安市含光中学 
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
#define x first
#define y second

const int P = 998244353;
const int N = 5010;

ll qsm(int x, int k) {
	ll sum = 1, t = x;
	while(k) {
		if(k & 1) sum *= t, sum %= P;
		t *= t;
		t %= P;
		k >>= 1;
	}
	return sum;
}

int c, t;
int n;
vector<int> edge[N];

void solve() {
	scanf("%d", &n);
	bool flag = true;
	for(int i = 1; i <= n; i++)
		edge[i].clear();
	for(int i = 1, u, v; i < n; i++) {
		scanf("%d%d", &u, &v);
		if(v != u + 1) flag = false;
		edge[u].push_back(v);
		edge[v].push_back(u);
	}
	if(flag) {
		printf("0\n");
		return;
	}
}

int main() {
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	scanf("%d%d", &c, &t);
	while(t--)
		solve();
	return 0;
}


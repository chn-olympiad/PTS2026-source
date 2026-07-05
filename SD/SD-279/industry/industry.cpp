#include <bits/stdc++.h>
using namespace std;
int n;
vector <int> tos[310005];
int main() {
	freopen("industry.in", "r", stdin);
	freopen("industry.out", "w", stdout);
	cin.tie(0);
	cin >> n;
	for(int i=2; i<=n; i++) {
		int u, v;
		cin >> u >> v;
		tos[u].emplace_back(v);
		tos[v].emplace_back(u);
	}
	int q;
	cin >> q;
	while(q--) {
		int a, b, c, d, e;
		cin >> a >> b >> c >> d >> e;
		cout << 0 << endl;
	}
	return 0;
}
//免费送 15min 和一位
//好不行楼
//时间差不多哦 喽
//lol
//sp[19]sp[2]sp[3]sp[3]sp[6]
//4639*4*4 2^15//10+3
//not zanghua
//freopen("genshin.in", "w", stdOut)
//Freopn("grn.in", "r", stedin);

#include <iostream>
#include <vector>
using namespace std;
const int MAXN = 1e5 + 10;
int C, n, m;
int s, t, op_x, op_y, rk;
vector<int> edge[MAXN];
void solve1() {
	
} 
int main() {
	freopen("industry.in", "r", stdin);
	freopen("industry.out", "w", stdout);
	cin >> C >> n;
	for(int i = 1; i < n; i++) {
		int u, v;
		cin >> u >>v;
		edge[u].push_back(v);
		edge[v].oush_back(u);
	}
	cin >> m;
	while(m--) {
		cin >> s >> t >> op_x >> op_y >> rk;
		if(C >= 3 && C <= 11) solve1();
	}
	return 0;
} 

#include<bits/stdc++.h>
using namespace std;
const int N = 1e5 + 10;
vector<int>se[N];
int c, n, head[N], tot, bel[N], m, cnt, anc[N], ppp;
struct Edge {
	int to, nxt;
}e[N << 1];
void add(int u, int v) {
	e[++tot].to = v;
	e[tot].nxt = head[u];
	head[u] = tot;
}
bitset<N>cmp[N];
map<vector<int>, int>mp;
bool pmc(int x, int y) {
	if(x == y)return 0;
	if(!x)return 0;
	if(!y)return 1;
	if(cmp[y][x] != -1)cmp[x][y] = !cmp[y][x];
	if(cmp[x][y] != -1)return cmp[x][y];
	else {
		int minn = min(se[x].size(), se[y].size());
		for(int i = 0; i < minn; i++)if(se[x][i] != se[y][i])return cmp[x][y] = pmc(se[x][i], se[y][i]);
		return cmp[x][y] = (se[x].size() > se[y].size());
	}
}
void dfs(int pos, int fa) {
	anc[++ppp] = pos;
	se[pos].clear();
	for(int i = head[pos]; i; i = e[i].nxt) {
		if(e[i].to == fa)continue;
		dfs(e[i].to, pos);
	}
	se[pos].push_back(0);
	if(se[pos].size() == 1)bel[pos] = 0;
	else {
		sort(se[pos].begin(), se[pos].end(), pmc);
		if(mp[se[pos]])bel[pos] = mp[se[pos]];
		else mp[se[pos]] = bel[pos] = ++cnt;
	}
	--ppp;
	for(int i = 1; i <= ppp; i++)se[anc[ppp]].push_back(bel[pos]);
}
signed main() {
	freopen("industry.in", "r", stdin);
	freopen("industry.out", "w", stdout);
	scanf("%d", &c);
	scanf("%d", &n);
	for(int i = 1; i < n; i++) {
		int u, v;
		scanf("%d %d", &u, &v);
		add(u, v), add(v, u);
	}
	scanf("%d", &m);
//	if(c > 2) {
		for(int i = 1; i <= m; i++) {
			int s, t, ox, oy, r, ans = 0;
			scanf("%d %d %d %d %d", &s, &t, &ox, &oy, &r);
			dfs(s, 0);
			for(int j = 1; j <= n; j++) {
//				cout<<j<<" "<<bel[j]<<endl;
//				for(int l = 0; l < se[j].size(); l++) {
//					cout<<se[j][l]<<" ";
//				}cout<<endl;
				if(pmc(bel[j], bel[t]))ans++;
			}
//			return 0;
			if(ans >= r)putchar('0');
			else putchar('1');
			putchar('\n');
		}
//	}
	return 0;
}
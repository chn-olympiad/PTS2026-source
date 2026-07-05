#include<bits/stdc++.h>
using namespace std;
#define int long long
const int mod = 998244353;
struct hsu{
	int to, w, nxt;
}edge[10010];

int head[5010], h = 0;
void add(int u, int v, int w){
	h++;
	edge[h].to = v;
	edge[h].w = w;
	edge[h].nxt = head[u];
	head[u] = h;
}

int siz[5010], dep[5010], hson[5010], fa[5010], len[5010];
void dfs(int x, int f){
	dep[x] = dep[f] + 1;
	fa[x] = f;
	hson[x] = 0;
	len[x] = 1;
	siz[x] = 1;
	int maxx = INT_MIN;
	for(int i = head[x]; i; i = edge[i].nxt){
		int y = edge[i].to;
		dfs(y, x);
		siz[x] += siz[y];
		maxx = max(len[y]);
		if(siz[y] > siz[hson[x]] || hson[x] == 0){
			hson[x] = y;
		}
	}
	len[x] += maxx;
}

void dfs2(int x, int f){
	for(int i = head[x]; i; i = edge[i].nxt){
		int y = edge[i].to;
		dfs2(y, i);
		if()
	}
}

signed main(){
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	int c, T;
	cin>>c>>T;
	while(T--){
		int n;
		cin>>n;
		for(int i = 1; i < n; i++){
			int u, v;
			cin>>u>>v;
			add(u, v, 1);
		}
		dfs(1, 0);
		dfs2(1, 0);
	}
	return 0;
}
//no最终被逆元打败...
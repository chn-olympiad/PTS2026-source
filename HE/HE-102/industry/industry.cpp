#include<bits/stdc++.h>
#define int long long
using namespace std;
int c, n, m, s, t, o_x, o_y, r, tem;
int dis[100007], fa[100007];
struct node{
	int to, next;
}ma[200007];
int head[100007], tot = 0;
void add(int x, int y){
	ma[++tot].to = y;
	ma[tot].next = head[x];
	head[x] = tot;
}
int dfs(int u, int f){
	fa[u] = f;
	for(int i = head[u];i;i = ma[i].next){
		int v = ma[i].to;
		if(v == f){
			continue;
		}
		int x = dfs(v, u);
		dis[u] += x == 0 ? 1 : x;
	}
	for(int i = f;i;i = fa[i]){
		dis[i] += dis[u];
	}
//	dis[s] += dis[u];
	return dis[u];
}
int cmp(int x, int y){
	return x > y;
}
void sol(){
	for(int i = 1;i <= 100000;++i){
		dis[i] = 0;
	}
	memset(fa, 0, sizeof(fa));
	dis[s] = dfs(s, 0);
	tem = dis[t];
	sort(dis + 1, dis + n + 1, cmp);
}
signed main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	cin >> c;
	cin >> n;
	for(int i = 1;i <= n - 1;++i){
		int u, v;
		cin >> u >> v;
		add(u, v);
		add(v, u);
	}
	cin >> m;
	for(int i = 1;i <= m;++i){
		cin >> s >> t >> o_x >> o_y >> r;
		sol();
		int ans = 0;
		for(int i = 1;i <= n;++i){
			if(dis[i] == tem){
				if(i <= r){
					ans++;
				}
				break;
			}
			if(i > r){
				break;
			}
		}
		cout << ans << endl;
	}
	return 0;
}

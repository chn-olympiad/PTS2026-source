#include<bits/stdc++.h>
#define ll long long
#define ull unsigned long long
#define lowbit(x) (x&-x)
#define N 100010
#define INF 0x3f3f3f3f
#define ls(x) (x<<1)
#define rs(x) (x<<1|1)
using namespace std;
namespace graph{int head[N],nxt[N<<1],to[N<<1],cnt_edge;
	void connect(int x,int y){
		++cnt_edge;
		nxt[cnt_edge] = head[x],to[cnt_edge] = y,head[x] = cnt_edge;
	}
}using namespace graph;
int _,n,dag[N],q;

namespace A_xingzhi{
	int vx[10],lvx,vy[10],lvy;
	void solve(){
		int my = 0;
		for(int i = 1;i <= n;++i){
			if(dag[i] > dag[my])my = i;
		}
//		printf("my = %d\n",my);
		cin >> q;
		while(q--){int s,t,ox,oy,r;cin >> s >> t >> ox >> oy >> r;
			lvx = lvy = 0;
			if(ox == 1){
				if(s == t)vx[++lvx] = s;
				else{
					vx[++lvx] = my;
					if(s != my)vx[++lvx] = s;
					if(t != my)vx[++lvx] = t;
				}
			}else vx[++lvx] = s;
			if(oy == 1){
				if(s == t)vy[++lvy] = s;
				else{
					vy[++lvy] = my;
					if(s != my)vy[++lvy] = s;if(t != my)vy[++lvy] = t;
				}
			}else vy[++lvy] = t;
			
			// 暴力便利
			int ans = 0;
			for(int i = 1;i <= lvx;++i){int x = vx[i];
				for(int j = 1;j <= lvy;++j){int y = vy[j],prs;
					if(x == y)prs = 1;
					else if(x == my)prs = 2;
					else if(y == my)prs = 2;
					else prs = 3;
					ans += (prs <= r);
				}
			} 
			cout << ans << '\n';
		}
	}
}
void dfs(int x,int dad);
int find(int x,int y);
int f[N][20],dep[N];
namespace lca_it{
	void solve(){
		cin >> q;
		while(q--){int s,t,ox,oy,r;cin >> s >> t >> ox >> oy >> r;
			if(ox == 1 && oy == 1){
				int up = find(s,t);
				cout << dep[s] + dep[t] - (dep[up]<<1) + 1 << '\n';
			}else if(ox || oy)cout << "1\n";
			else if(s == t)cout << "1\n";
			else cout << "0\n";
		}
	}
}
// 求出倍增数组
void dfs(int x,int dad){
	f[x][0] = dad;dep[x] = dep[dad] + 1;
	for(int i = 1;i <= 19;++i)f[x][i] = f[f[x][i-1]][i-1];
	for(int edg = head[x];edg;edg = nxt[edg]){int v = to[edg];if(v == dad)continue;dfs(v,x);}
} 
int find(int x,int y){
	if(dep[x] < dep[y])swap(x,y);
	for(int i = 19;i >= 0;--i)if(dep[f[x][i]] >= dep[y])x = f[x][i];
	if(x == y)return x;
	for(int i = 19;i >= 0;--i)if(f[x][i] != f[y][i])x = f[x][i],y = f[y][i];
	return f[x][0];
}

int main(){
	freopen("industry.in","r",stdin),freopen("industry.out","w",stdout);
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	cin >> _ >> n;
	for(int i = 1;i < n;++i){int u,v;cin >> u >> v;connect(u,v),connect(v,u);++dag[u],++dag[v];}
	dfs(1,0);
	if(_ == 1){
		A_xingzhi::solve();
	}else if(_ == 2){
		lca_it::solve();
	}
	return 0;
}
/*
47585 36964 1 1 1
*/


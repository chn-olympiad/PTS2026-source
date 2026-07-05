#include<bits/stdc++.h>
#define int long long
#define F(i,l,r) for(int i=l; i<=r; ++i)
using namespace std;
const int N=5050,M=3000,INF=0x3f3f3f3f3f3f3f3f;
const int mod=998244353;

bool stst;
int C,T,n,ans;
int fa[N];
int ss[N];//子树大小
int p[N][N];//p[u][i] 表示以点 u 为父亲的所有子节点的重链总长度为 i 的概率
int f[N][N];//f[u][i] 表示以点 u 为根的重链长度为 i 的概率 
int P[N];	//P[u] 表示点 u 是其父亲的重儿子的概率 
vector<int> g[N];
bool eded;

inline int fpm(int x,int p){
	int res=1;
	for(; p; x=x*x%mod,p>>=1) if(p&1) res=res*x%mod;
	return res;
}
void DFS(int u,int fat){
	fa[u]=fat, ss[u]=1;
	for(int v:g[u]){
		if(v==fat) continue;
		DFS(v,u);
		ss[u]+=ss[v];
	}
}
void DFS2(int u){
	f[u][1]=p[u][0]=1;		//默认单独一个节点的重链长度为 1
	if(ss[u]==1) return;
	for(int v:g[u]) if(v!=fa[u]) DFS2(v);
	int tmp[ss[u]+5];
	for(int v:g[u]){
		if(v==fa[u]) continue;
		F(i,1,ss[u]) p[u][i]=0;
		p[u][0]=1;
		if(g[u].size()==2-(u==1)){
			F(i,1,ss[v]){
				if(!f[v][i]) continue;
//				cout<<v<<' '<<i<<' '<<f[v][i]<<'\n';
				int t=f[v][i];
				(f[u][i+1]+=t)%=mod;
			}
			P[v]=1;
			break;
		}
		for(int v1:g[u]){
			if(v1==fa[u]||v1==v) continue;
//			if(u==2) cout<<v1<<"  ";
			F(i,0,ss[u]-ss[v]) tmp[i]=0;
			F(i,0,ss[u]-ss[v1]-ss[v]-1){
				if(!p[u][i]) continue;
				F(j,1,ss[v1]){
					if(!f[v1][j]) continue;
//					cout<<i<<' '<<j<<"  ";
					(tmp[i+j]+=p[u][i]*f[v1][j])%=mod;
				}
			}
			F(i,0,ss[u]-ss[v]) p[u][i]=tmp[i];
//			cout<<'\n';
		}		//得出除去 v 之后的各总重链长度概率
		F(i,1,ss[v]){
			if(!f[v][i]) continue;
//			if(u==2) cout<<v<<' '<<i<<' '<<f[v][i]<<'\n';
			F(j,1,ss[u]-ss[v]) if(p[u][j]){
//				if(u==2) cout<<j<<'\n';
				int t = f[v][i] * p[u][j]%mod * i%mod * fpm(i+j,mod-2)%mod;
//				cout<<t<<' ';
				(f[u][i+1] += t)%=mod;
				(P[v] += t)%=mod;
			}
		}
//		cout<<P[v]*2%mod<<'\n';
	}
	f[u][1]=0;
//	cout<<'\n';
//	F(i,1,ss[u]) cout<<f[u][i]<<' ';
//	cout<<"\n\n";
}
void sol(int u,int c){
	if(u!=1){
		c += (1-P[u]+mod)%mod;
		(ans += c)%=mod;
	}
	for(int v:g[u]) if(v!=fa[u]) sol(v,c);
}
void init(){
	ans=0;
	F(i,1,n) g[i].clear();
	memset(p,0,sizeof p); memset(f,0,sizeof f);
	F(i,1,n) P[i]=fa[i]=ss[i]=0;
}

signed main(){
	ios::sync_with_stdio(false);
	cin.tie(0),cout.tie(0);
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	
	cin>>C>>T;
//	if(C==6||C==7){
//		F(i,1,T) cout<<"0\n";
//		return 0;
//	}
	F(cas,1,T){
		cin>>n;
		init();
		F(i,2,n){
			int u,v; cin>>u>>v;
			g[u].push_back(v),g[v].push_back(u);
		}
		DFS(1,0);
		DFS2(1);
//		F(i,1,n) cout<<P[i]%mod<<' ';
		sol(1,0);
		cout<<ans<<'\n';
//		cout<<'\n';
//		F(i,1,n){
//			F(j,1,ss[i]) cout<<f[i][j]*6%mod<<' ';
//			cout<<'\n';
//		}
	}
	
	return 0;
}
/*
0 2
5
1 2
1 3
2 4
2 5
8
1 2
1 3
2 4
2 5
2 6
5 7
3 8
*/

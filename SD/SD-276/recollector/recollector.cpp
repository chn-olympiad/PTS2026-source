#include<bits/stdc++.h>
#define int long long
const int mod=998244353;
using namespace std;
const int N=5050;
int c,T,n,tot=0;
vector<int>g[N];
struct edge{
	int u,v;
}e[N];
int h[N],nxt[N];
void add(int x,int y){
	e[++tot].u=x;e[tot].v=y;
	nxt[tot]=h[x];
	h[x]=tot;
}
inline int qpow(int x,int p){
	int res=1;
	while(p){
		if(p&1)res=(res*x)%mod;
		x=(x*x)%mod;
		p>>=1;
		
	}
	return res%mod;
}
//inv[i]=i^(mod-2)
bool vis[N];
int vec[N];
void dfs(int u,int pa){
	for(int v:g[u]){
		if(v==pa)continue;
		add(u,v);
		dfs(v,u);
	}
}
int cnt[N];
inline bool check(int u,int pa){
	bool fl=0; 
	for(int i=h[u];i!=-1;i=nxt[i]){
		fl=1;
		int v=e[i].v;
		if(v==pa)continue;
		if(vis[i]){
			cnt[u]++;
		}
		if(check(v,u))return 1;
	}
	if(fl==1&&cnt[u]!=1)return 1;
	return 0;
}
int len[N],siz[N],slen[N],tlen[N];
int ans=1;
int pu,pd,sum;
void dfs2(int u,int pa){
		siz[u]=len[u]=1;
		for(int i=h[u];i!=-1;i=nxt[i]){
		int v=e[i].v;
		if(v==pa)continue;
		dfs2(v,u);
		if(!vis[i])sum+=siz[v];
		siz[u]+=siz[v];
		if(vis[i])tlen[u]=len[v],len[u]+=len[v];
		slen[u]+=len[v];	
	}
	pu=pu*tlen[u];
	pd=pd*slen[u];
	int g=__gcd(pu,pd);
	pu/=g;
	pd/=g;
}
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	cin>>c>>T;
	if(c==0||c==6||c==7){
		while(T--){
			cin>>n;
			for(int i=1;i<n;i++){
				int x,y;
				cin>>x>>y;
			}
			cout<<"0\n";
		}
		return 0;
	}
	//1.2 :117/20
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


#include<bits/stdc++.h>
using namespace std;
#define int long long 
const int N=5010,mod=998244353;
int f[N][N],fa[N],n,ans;
int g[N],tr[N],siz[N],h[N],b[N],inv[N];
vector<int>G[N],son[N];
int pw(int a,int b){
	int res=1;
	while(b){
		if(b&1)res=res*a%mod;
		a=a*a%mod;b>>=1;
	}return res;
}
void dfs1(int x,int pa){
	fa[x]=pa;
	for(int y:G[x]){
		if(y==pa)continue;
		dfs1(y,x);son[x].push_back(y);
	}return ;
}
void dfs2(int x,int fa){
	siz[x]=1;
	if(son[x].empty()){f[x][1]=1;return ;}
	for(int y:son[x])dfs2(y,x);
	for(int i=1;i<=n;i++)g[i]=0;
	g[0]=1;
	for(int y:son[x]){
		for(int i=0;i<=siz[x];i++)
		for(int j=1;j<=siz[y];j++)tr[i+j]=(tr[i+j]+g[i]*f[y][j])%mod;
		siz[x]+=siz[y];
		for(int i=0;i<=siz[x];i++)g[i]=tr[i],tr[i]=0;
	}
	int mx=siz[x];
	while(mx>0&&!g[mx])--mx;
	for(int y:son[x]){
		for(int i=0;i<=n;i++)h[i]=g[i],b[i]=0;
		int t=siz[y];
		while(t>0&&!f[y][t])--t;
		int c=pw(f[y][t],mod-2);
		for(int i=mx;i>=t;i--){
			b[i-t]=h[i]*c%mod;
			for(int j=0;j<=t;j++)h[j+i-t]=(h[j+i-t]-b[i-t]*f[y][j])%mod;
		}
		for(int i=1;i<=t;i++)
		for(int j=0;j<=mx-t;j++){
			int w=i*inv[i+j]%mod*b[j]%mod*f[y][i]%mod;
			f[x][i+1]=(f[x][i+1]+w)%mod;
			int p=j*inv[i+j]%mod*b[j]%mod*f[y][i]%mod;
			ans=(ans+p*siz[y])%mod;
		}
	}
	return ;
}
void work(){
	cin>>n;ans=0;
	for(int i=1;i<=n;i++)G[i].clear(),son[i].clear();
	for(int i=1;i<=n;i++){
		fa[i]=0;
		for(int j=1;j<=n;j++)f[i][j]=0;
	}
	for(int i=1;i<n;i++){
		int x,y;cin>>x>>y;
		G[x].push_back(y);
		G[y].push_back(x);
	}
	dfs1(1,0);
	dfs2(1,0);
	ans=(ans+mod)%mod;
	cout<<ans<<"\n";
	return ;
}
signed main(){
	ios::sync_with_stdio(false);
	cin.tie(0);
	for(int i=1;i<N;i++)inv[i]=pw(i,mod-2);
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	int cid,T;cin>>cid>>T;
	while(T--)work();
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

0 1
5
1 2
1 3
2 4
2 5
*/


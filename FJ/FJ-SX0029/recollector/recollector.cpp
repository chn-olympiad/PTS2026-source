#include<bits/stdc++.h>
using namespace std;
const int N=5e3+100,mod=998244353;
vector<int > e[N];
int g[N],f[N][N];
int gg[N];
int len[N];
int dfn[N],Time;
int S[N];
int ans[N];
int inv[N];
void pre(int x,int fa){
	len[x]=1,S[x]=1;
	dfn[x]=++Time;
	for(int v:e[x]){
		if(v==fa)continue;
		pre(v,x);
		S[x]+=S[v];
		len[x]=max(len[v]+1,len[x]);
	}
}
void add(int l,int r,int x){
	ans[l]+=x;
	if(ans[l]>=mod)ans[l]-=mod;
	if(ans[l]<0)ans[l]+=mod;
	ans[r+1]-=x;
	if(ans[r+1]<0)ans[r+1]+=mod;
	if(ans[r+1]>=mod)ans[r+1]-=mod;
}
void dfs(int x,int fa){
	int siz=0;
	for(int v:e[x]){
		if(v==fa)continue;
		dfs(v,x);
		siz+=len[v];
	}
	if(!siz){
		f[x][1]=1;
		return ;
	}
	for(int u:e[x]){
		if(u==fa)continue;
		g[0]=1;
		for(int i=1;i<=siz;i++)g[i]=0;
		int now=0;
		for(int v:e[x]){
			if(v==fa||v==u)continue;
			for(int i=0;i<=now;i++)gg[i]=g[i],g[i]=0;
			for(int i=0;i<=now;i++){
				for(int j=1;j<=len[v];j++){
					g[i+j]+=1ll*f[v][j]*gg[i]%mod;
					if(g[i+j]>=mod)g[i+j]-=mod;
				}
			}
			now+=len[v];
		}
		for(int i=0;i<=now;i++){
			for(int j=1;j<=len[u];j++){
				int num=1ll*g[i]*f[u][j]%mod*inv[i+j]%mod*j%mod;
				f[x][j+1]+=num;
				if(f[x][j+1]>=mod)f[x][j+1]-=mod;
				add(dfn[x]+1,dfn[x]+S[x]-1,num);
				add(dfn[u],dfn[u]+S[u]-1,-num);
			}
		}
	}
}
void work(){
	int n;
	cin>>n;
	memset(f,0,sizeof(f));
	memset(ans,0,sizeof(ans));
	Time=0;
	memset(dfn,0,sizeof(dfn));
	for(int i=1;i<=n;i++)e[i].clear();
	for(int i=1,x,y;i<n;i++){
		scanf("%d%d",&x,&y);
		e[x].push_back(y);
		e[y].push_back(x);
	}
	pre(1,0);
	dfs(1,0);
	int num=0;
	for(int i=1;i<=n;i++){
		ans[i]+=ans[i-1];
		if(ans[i]>=mod)ans[i]-=mod;
		if(ans[i]<0)ans[i]+=mod;
		num+=ans[i];
		if(num>=mod)num-=mod;
		if(num<0)num+=mod;
	}
	cout<<num<<endl;

}
void init(){
	inv[0]=inv[1]=1;
	for(int i=2;i<N;i++)
		inv[i]=1ll*(mod-mod/i)*inv[mod%i]%mod;
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	init();
	int c,T;
	cin>>c>>T;
	while(T--)work();
}
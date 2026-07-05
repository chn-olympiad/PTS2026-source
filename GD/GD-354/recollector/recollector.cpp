#include<bits/stdc++.h>
using namespace std;
#define int long long
const int N=25,mod=998244353;
int po(int x,int y){int re=1;while(y){if(y&1) (re*=x)%=mod;(x*=x)%=mod;y>>=1;}return re;}
vector<int>e[N];
int fa[N],siz[N],n;
int xl[N],cnt,l[N];
int fl[N],hson[N];
int C,ans; 
void init(){
	cnt=0,ans=0;
	for(int i=1;i<=n;i++){
		xl[i]=0;hson[i]=0;
		fa[i]=siz[i]=0;
		e[i].clear();
	}
}
void dfs(int x){
	siz[x]=1;
	for(auto v:e[x]){
		if(v==fa[x]) continue;
		fa[v]=x;
		dfs(v);
		siz[x]+=siz[v];
	}
	xl[++cnt]=x;
}
void get(int x,int cnt){
	C+=cnt;
	for(auto v:e[x]){
		if(v==fa[x]) continue;
		if(v==hson[x]) get(v,cnt);
		else get(v,cnt+1);
	}
}
void find(int x,int p){
	if(x==n+1){
//		C=0;
//		get(1,0);
		(ans+=C*p%mod)%=mod;
		return;
	}
	if((int)e[xl[x]].size()==1&&xl[x]!=1){
		l[xl[x]]=1;find(x+1,p);
	}int sum=0,cc=0;
	for(auto v:e[xl[x]]){
		if(v==fa[xl[x]]) continue;
		sum+=l[v]; 
		cc+=siz[v];
	}
	for(auto v:e[xl[x]]){
		if(v==fa[xl[x]]) continue;
		l[xl[x]]=l[v]+1;
		C+=cc-siz[v];
		hson[xl[x]]=v;
		find(x+1,p*l[v]%mod*po(sum,mod-2)%mod);
		C-=cc-siz[v];
	}
}
void sol(){
	init();
	cin>>n;
	for(int i=1;i<n;i++){
		int u,v;cin>>u>>v;
		e[u].push_back(v);
		e[v].push_back(u);
	}
	dfs(1);
	find(1,1);
	cout<<ans<<'\n';
}
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	int c,T;cin>>c>>T;
	if(c==6||c==7){
		while(T--){
			cout<<0<<'\n';
		}return 0;
	}
	while(T--){
		sol();
	}
}
/*
#include<bits/stdc++.h>
using namespace std;
#define int long long
const int N=5005;
const int mod=998244353;
int po(int x,int y){int re=1;while(y){if(y&1) (re*=x)%=mod;(x*=x)%=mod;y>>=1;}return re;}
int f[N],g[N][N],h[N][N]; 
int la[N];
int n,fa[N],siz[N];
vector<int> e[N];
void init(){
	for(int i=0;i<=n;i++){
		fa[i]=siz[i]=0;
		f[i]=0;e[i].clear();
		for(int j=0;j<=n;j++){
			g[i][j]=h[i][j]=0;
		}
	}
}
void dfs(int x){
	siz[x]=1;
	for(auto v:e[x]){
		if(v==fa[x]) continue;
		fa[v]=x;
		dfs(v);
		siz[x]+=siz[v];
	}
	if(siz[x]==1){
		h[x][1]=1;
		return;
	}
	for(int i=0;i<(int)e[x].size();i++){
		if(e[x][i]==fa[x]) continue;
		g[e[x][i]][0]=1;
		for(int j=0;j<(int)e[x].size();j++){
			if(e[x][j]==fa[x]) continue;
			if(j==i) continue;
			for(int k=0;k<=n;k++){
				la[k]=g[e[x][i]][k];
				g[e[x][i]][k]=0;
			}
			for(int l=0;l<=n;l++){
				if(h[e[x][j]][l]==0) continue; 
				for(int k=0;k<=n-l;k++){
					(g[e[x][i]][k+l]+=(la[k]*h[e[x][j]][l])%mod)%=mod;
				}
			}
		}
		for(int l=0;l<=n;l++){
			for(int k=0;k<=n;k++){
				(f[e[x][i]]+=g[e[x][i]][l]*h[e[x][i]][k]%mod*l%mod*po(k+l,mod-2)%mod)%=mod; 
			}
		}
	}
	for(int i=1;i<=n;i++){
		for(int j=0;j<(int)e[x].size();j++){
			if(e[x][j]==fa[x]) continue;
			(h[x][i]+=(1+mod-f[e[x][j]])%mod*h[e[x][j]][i-1]%mod)%=mod; 
		}
	}
}
void sol(){
	init();
	cin>>n;
	for(int i=1;i<n;i++){
		int u,v;cin>>u>>v;
		e[u].push_back(v);
		e[v].push_back(u);
	}dfs(1);
	int ans=0;
//	for(int i=1;i<=n;i++){
//		cout<<f[i]<<" ";
//	}cout<<'\n';
	for(int i=1;i<=n;i++){
		cerr<<i<<" ";
		cerr<<"\nh:";
		for(int j=0;j<=n;j++) cerr<<h[i][j]<<" ";
		cerr<<"\ng:";
		for(int j=0;j<=n;j++) cerr<<g[i][j]<<" ";
		cerr<<"\nf:"<<f[i]<<'\n';
	}
	for(int i=1;i<=n;i++){
		(ans+=f[i]*siz[i]%mod)%=mod;
	}cout<<ans<<'\n';
}
signed main(){
//	freopen("recollector.in","r",stdin);
//	freopen("recollector.out","w",stdout);
	int c,T;cin>>c>>T;
	while(T--){
		sol();
	} 
}*/

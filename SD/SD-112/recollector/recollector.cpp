#include<iostream>
#include<cstdio>
#include<vector>
#include<cstring>
#define mod 998244353
using namespace std;
using ll=long long;
const int N=5005;
bool ST;
int ID,T,n;vector<int>gr[N];
inline ll qpow(ll a,int p){
	ll ret=1;
	while(p){
		if(p&1)(ret*=a)%=mod;
		(a*=a)%=mod,p>>=1;
	}
	return ret; 
}
ll inv[N*4];
int sz[N],dep[N];ll f[N][N],g[N][N],h[N][N],tmp[N],ans;
inline void add(ll&x,ll y){x+=y;x>=mod?x-=mod:0;}
int s[N];
void dfs(int p,int fa){
	sz[p]=1,dep[p]=1;
	for(int i=0;i<=n;i++)f[p][i]=0;
	for(auto to:gr[p]){
		if(to==fa)continue;
		dfs(to,p),sz[p]+=sz[to];
		dep[p]=max(dep[p],dep[to]+1);
	}
	if(sz[p]==1)return f[p][1]=1,void();
	int tot=0,res=0;
	for(auto to:gr[p])if(to!=fa)s[++tot]=to,res+=sz[to];
	
//	memset(g,0,sizeof(g));
//	memset(h,0,sizeof(h));
//	memset(tmp,0,sizeof(tmp));
	
	int m=0;g[0][0]=1;
	for(int i=1;i<=tot;i++){
		int u=s[i];
		for(int k=0;k<=m+dep[u];k++)g[i][k]=0;
		for(int k=0;k<=m;k++){
			if(!g[i-1][k])continue; 
			for(int j=1;j<=dep[u];j++)
				add(g[i][k+j],g[i-1][k]*f[u][j]%mod);
		}
		m+=dep[u];
	}
	m=0;h[tot+1][0]=1;for(int i=1;i<=n;i++)h[tot+1][i]=0;
	for(int i=tot;i;i--){
		int u=s[i];
		for(int k=0;k<=m+dep[u];k++)h[i][k]=0;
		for(int k=0;k<=m;k++){
			if(!h[i+1][k])continue;
			for(int j=1;j<=dep[u];j++)
				add(h[i][k+j],h[i+1][k]*f[u][j]%mod);
		}
			
		m+=dep[u];
	}
	
	for(int i=1;i<=tot;i++){
		int u=s[i];
		for(int j=0;j<=m;j++){
			if(!g[i-1][j])continue;
			for(int k=0;k<=m;k++)
				add(tmp[j+k],g[i-1][j]*h[i+1][k]%mod);
		}
		
		for(int k=0;k<=m;k++){
			if(!tmp[k])continue;
			for(int j=1;j<=dep[u];j++){ 
				if(!f[u][j])continue;
				add(f[p][j+1],f[u][j]*tmp[k]%mod*j%mod*inv[j+k]%mod);
				add(ans,f[u][j]*tmp[k]%mod*j%mod*inv[j+k]%mod*(res-sz[u])%mod);
			}
		}
		for(int j=0;j<=m;j++)tmp[j]=0;
		//todo:预处理逆元 
	}
	for(int i=0;i<=tot+1;i++) 
		for(int j=0;j<=m+1;j++)
			h[i][j]=g[i][j]=0;
//	cout<<p<<": ";
//	for(int i=1;i<=n;i++)cout<<f[p][i]<<' ';
//	cout<<endl;
}
void solve(){
	cin>>n;ans=0;
	for(int i=1;i<=n;i++)sz[i]=0,gr[i].clear();
	for(int i=1,u,v;i<n;i++){
		cin>>u>>v;
		gr[u].push_back(v),gr[v].push_back(u);
	}
//	memset(f,0,sizeof(f));
//	memset(g,0,sizeof(g));
//	memset(h,0,sizeof(h));
//	memset(tmp,0,sizeof(tmp));
	dfs(1,0);
//	for(int p=1;p<=n;p++){
//		cout<<p<<": ";
//		for(int i=1;i<=n;i++)cout<<f[p][i]<<' ';
//		cout<<endl;	
//	}
	cout<<ans<<'\n';
}
bool ED;
int main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
//	cerr<<(&ED-&ST)/1024.0/1024<<endl;
	for(int i=0;i<N*4;i++)inv[i]=qpow(i,mod-2);
	cin>>ID>>T;while(T--)solve();
	return 0;
}
//着火了? 
//燃起来了（物理） 

//多测不清空，_ _ _ _ _ 。 

/*
0 1
5
1 2
1 3
2 4
2 5

0 1
8
1 2
1 3
2 4
2 5
2 6
5 7
3 8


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

//什么玩意过了5000？！ 

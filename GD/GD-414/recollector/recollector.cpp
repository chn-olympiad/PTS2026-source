#include<bits/stdc++.h>
#define int long long
using namespace std;
bool st;
int c,T;
const int N = 5010;
const int mod = 998244353;
struct edge{
	int nxt,to;
}e[N*2];
int head[N],cnt;
signed t[N*20];
int n;
int qpow(int a,int p){
	if(p==0) return 1;
	if(p==1) return a;
	int res=qpow(a,p>>1);
	res=res*res%mod;
	if(p&1) res=res*a%mod;
	return res;
}
inline void add(int u,int v){
	e[++cnt].nxt=head[u];
	e[cnt].to=v;
	head[u]=cnt;
	return;
}
int siz[N],f[N];
signed pre[N][N],suf[N][N],tmp[N],g[N][N];
int dep[N];
vector <signed> son[N];
inline void dfs(int u,int fa){
	siz[u]=1;
	dep[u]=1;
	f[u]=0;
	for(int i=0;i<N;i++) g[u][i]=0;
	son[u].clear();
	for(int i=head[u];i;i=e[i].nxt){
		int v=e[i].to;
		if(v==fa) continue;
		dfs(v,u);
		dep[u]=max(dep[u],dep[v]+1);
		son[u].push_back(v);
		siz[u]+=siz[v];
		(f[u]+=f[v])%=mod;
	}
	pre[0][0]=1;
	int D=0;
	int tt=son[u].size();
	for(int i=1;i<=tt;i++){
		int v=son[u][i-1];
		for(int j=0;j<=D+dep[v];j++) pre[i][j]=0;
		for(int j=0;j<=D;j++){
			for(int k=0;k+j<=n && k<=dep[v];k++){
				(pre[i][j+k]+=1ll*pre[i-1][j]*g[v][k]%mod)%=mod;
			}
		}
		D+=dep[v];
		pre[i][N-1]=D;
	}
	for(int i=0;i<N;i++) suf[tt+1][i]=0;
	suf[tt+1][0]=1;
	D=0;
	for(int i=tt;i>=1;i--){
		int v=son[u][i-1];
		for(int j=0;j<=D+dep[v];j++) suf[i][j]=0;
		for(int j=0;j<=D;j++){
			for(int k=0;k+j<=n && k<=dep[v];k++){
				(suf[i][j+k]+=1ll*suf[i+1][j]*g[v][k]%mod)%=mod;
			}
		}
		D+=dep[v];
		suf[i][N-1]=D;
	}
	for(int i=1;i<=tt;i++){
		int v=son[u][i-1];
		memset(tmp,0,sizeof(tmp));
		for(int j=0;j<=pre[i-1][N-1];j++){
			for(int k=0;k+j<=n && k<=suf[i+1][N-1];k++){
				(tmp[j+k]+=1ll*pre[i-1][j]*suf[i+1][k]%mod)%=mod;
			}
		}
		for(int j=0;j<=pre[i-1][N-1]+suf[i+1][N-1];j++){
			for(int k=0;k+j<=n && k<=dep[v];k++){
				int m=1ll*tmp[j]*g[v][k]%mod,w=k*t[j+k]%mod;
				(g[u][k+1]+=1ll*w*m%mod)%=mod;
				(f[u]+=1ll*m*(((1-w)%mod+mod)%mod)%mod*siz[v]%mod)%=mod;
			}
		}
	}
	if(siz[u]==1) g[u][1]=1;
	return;
}
inline void init(){
	for(int i=1;i<N*10;i++) t[i]=qpow(i,mod-2);
	return;
}
bool en;
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0); cout.tie(0);
	cin>>c>>T;
	init();
	while(T--){
		cin>>n;
		cnt=0;
		memset(g,0,sizeof(g));
		memset(head,0,sizeof(head));
		for(int i=1;i<n;i++){
			int u,v;
			cin>>u>>v;
			add(u,v);
			add(v,u);
		}
		dfs(1,0);
		cout<<f[1]<<'\n';
	}
	return 0;
}



/*
时过境迁，小 B 回到了他梦寐以求，却又折戟沉沙的省选赛场。

但他关于算法竞赛的记忆还有多少呢？

其中又有多少最为珍贵的记忆值得去珍惜呢？

小 B 是一个对算法竞赛充满热情，乐于探索的人。

而对他来说，最珍贵的记忆便是学习算法时对其进行各种修改、实验，尝试得到一些新成果的日子吧。
*/

/*

哇还有追忆环节

追忆一周年纪念日！（好像并不是 

*/

/*

100pts pls 

[64,100] + 12 + ?

too vegtables

高一再战 
*/

/*
小摩卡是个天才
*/ 

/*
我常常追忆过去 
*/ 

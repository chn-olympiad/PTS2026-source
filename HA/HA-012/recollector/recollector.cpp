#include<bits/stdc++.h>
#define ll long long
#define sp putchar(' ')
#define ed putchar('\n')
using namespace std;
inline ll read(){
	ll x=0,f=1;char c=getchar();
	while(c<'0'||c>'9'){if(c=='-')f=-1;c=getchar();}
	while(c>='0'&&c<='9'){x=x*10+c-'0';c=getchar();}
	return x*f;
}
void write(ll x){
	if(x<0){putchar('-');x=-x;}
	if(x/10==0){putchar(x+'0');return;}
	write(x/10);putchar(x%10+'0');
}
const int N=5e3+10;
const ll mod=998244353;
vector<int>G[N];
int c,T,n;
ll dp[N],siz[N];//dp表示每个节点为根子树的权值期望
ll pos[N][N];//pos[x][y]表示点x重链长度为y的概率
ll hv[N];//表示x是重儿子的概率
ll invx(ll x){
	ll res=1,y=mod-2;
	while(y){
		if(y&1)res=res*x%mod;
		x=x*x%mod;
		y>>=1;
	}return res;
}
int tmp[N];
void get_pos(int now,vector<int>son,int u){
	if(now==son.size()){
		ll tp=1,tot=0;
		for(int i=0;i<son.size();i++)tp=tp*pos[son[i]][tmp[i]]%mod,tot=(tot+tmp[i]+1)%mod;
		tp=tp*invx(tot)%mod;
		for(int i=0;i<son.size();i++){
			hv[son[i]]=(hv[son[i]]+tp*(tmp[i]+1)%mod)%mod;
			pos[u][tmp[i]+1]=(pos[u][tmp[i]+1]+tp*(tmp[i]+1)%mod)%mod;
		}
		return;
	}
	for(int i=0;i<n;i++){
		if(!pos[son[now]][i])continue;
		tmp[now]=i;
		get_pos(now+1,son,u);
	}
}
void dfs(int x,int fa){
	dp[x]=0,siz[x]=1;
	vector<int>son;ll tot=0;
	son.clear();
	for(int i=0;i<G[x].size();i++){
		int y=G[x][i];
		if(y==fa)continue;
		dfs(y,x);
		siz[x]+=siz[y];tot=(tot+dp[y]+siz[y])%mod;
		son.emplace_back(y);
	}
	if(son.empty()){pos[x][0]=1;return;}
	get_pos(0,son,x);
	for(int i=0;i<G[x].size();i++){
		int y=G[x][i];
		if(y==fa)continue;
		dp[x]=(dp[x]+(tot-siz[y]+mod)%mod*hv[y]%mod)%mod;
	}
}
int main(){//建议改为：追忆者recallector 
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	c=read(),T=read();
	while(T--){
		n=read();
		for(int i=1;i<=n;i++)G[i].clear();
		memset(pos,0,sizeof(pos));memset(hv,0,sizeof(hv));
		for(int i=1;i<n;i++){
			int u=read(),v=read();
			G[u].emplace_back(v),G[v].emplace_back(u);
		}
		dfs(1,0);
		write(dp[1]),ed;
	}
	return 0;
}

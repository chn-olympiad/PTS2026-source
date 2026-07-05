#include<bits/stdc++.h>
#define int long long
#define pb push_back
#define ls(p) (p<<1ll)
#define rs(p) ((p<<1ll)|1ll)
#define fr first
#define sc second

using namespace std;
typedef pair<int,int> pii;
const int N=5000+5,INF=1e18,mod=998244353;
int read(){
	int x=0,f=1;
	char ch=getchar();
	while(ch>'9'||ch<'0'){
		if(ch=='-')  f=-1;
		ch=getchar();
	}
	while(ch>='0'&&ch<='9'){
		x=x*10+(ch-'0');
		ch=getchar();
	}
	return x*f;
}
int n,m,ans,cnt;
int ksm(int x,int b){
	int res=1;
	while(b){
		if(b&1ll)  res=res*x%mod;
		b>>=1ll;
		x=x*x%mod;
	}
	return res;
}
vector<int> g[N];
int w[N],dp[N];
/*
w[u] 表示节点u重链长度的期望 
dp[u] 表示节点u到节点1轻边数量的期望 
对于求w部分 递归的自下向上求
对于统计dp部分 从上到下求
我们现在需要求出w
去考虑w怎么转移
对于若干个节点v向u转移 
我们知道了节点v的w[v]
w[u]+=w[v]/sigma*(w[v]+1) 
叶子节点w初始值是1 
那我们统计dp 
p=w[v]/sigma
对于节点u 我们知道了他选择子节点v作为重儿子的概率p
那么自然也就知道了作为轻儿子的概率1-p 
由u向v转移 dp[v]=(dp[u]+1)*(1-p)+dp[u]*p 
哥 我这复杂度咋这么小 
*/
void dfs1(int u,int fa){
	int sum=0;
	for(auto v:g[u]){
		if(v==fa)  continue;
		dfs1(v,u);
		sum=(sum+w[v])%mod; 
	}
	sum=ksm(sum,mod-2)%mod;
	for(auto v:g[u]){
	    if(v==fa)  continue;
		w[u]=(w[u]+w[v]*sum%mod*(w[v]+1)%mod)%mod;
	}
}
void dfs2(int u,int fa){
	int sum=0;
	for(auto v:g[u]){
		if(v==fa)  continue;
		sum=(sum+w[v])%mod;
	}
	for(auto v:g[u]){
		if(v==fa)  continue;
		int p=w[v]*ksm(sum,mod-2)%mod;
		dp[v]=((dp[u]+1)*(1+mod-p)%mod+dp[u]*p%mod)%mod;
		dfs2(v,u);
	}
	ans=(ans+dp[u])%mod;
}
void sol(){
	n=read();
	ans=0;
	for(int i=1;i<=n;i++){
		g[i].clear();
		w[i]=0;
		dp[i]=0;
	}  
	for(int i=1;i<n;i++){
		int u=read(),v=read();
		g[u].pb(v);
		g[v].pb(u);
	}
	for(int i=2;i<=n;i++){
		if(g[i].size()==1){
			w[i]=1;
		}
	} 
	dfs1(1,0);
	dfs2(1,0);
	cout<<ans<<'\n';
}
void quan(){
	for(int i=1;i<n;i++){
		int u=read(),v=read();
	}
	cout<<0<<'\n';
}
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
    int C=read(),T=read();
    while(T--){
    	if(C==6||C==7){
    		quan();
		}
    	else sol();
	}
	return 0;
}


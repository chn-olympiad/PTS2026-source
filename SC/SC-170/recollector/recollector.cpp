#include<bits/stdc++.h>
#define int long long
using namespace std;
int c,t;
const int N=5009,Q=998244353;
int n,p,ans;
vector<int>edge[N],son[N];
int h[N],l[N];
int qpow(int x,int y){
	int ans=1;x%=Q;
	while(y){
		if(y&1)ans=ans*x%Q;
		x=x*x%Q;
		y>>=1;
	}
	return ans;
}
void dfs0(int u,int from=0){
	for(int v:edge[u])
		if(v!=from){
			son[u].push_back(v);
			dfs0(v,u);
		}
}
void dfs1(int u){
	if(son[u].empty()){l[u]=1;return;}
	int sum=0;
	for(int v:son[u]){
		dfs1(v);
		sum=(sum+l[v])%Q;
	}
	l[u]=l[son[u][h[u]]]+1;
	p=p*l[son[u][h[u]]]%Q*qpow(sum,Q-2)%Q;
}
void upt(int u,int q){
	ans=(ans+q*p)%Q;
	for(int v:son[u])
		upt(v,q+(v!=son[u][h[u]]));
}
void dfs(int i){
	if(i>n){
		p=1;for(int i=1;i<=n;i++)l[i]=0;
		dfs1(1);
		upt(1,0);
		return;
	}
	if(son[i].empty())dfs(i+1);
	else for(int j=0;j<son[i].size();j++)
		h[i]=j,dfs(i+1);
}
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	scanf("%lld%lld",&c,&t);
	while(t--){
		scanf("%lld",&n);
		for(int i=1,u,v;i<n;i++){
			scanf("%lld%lld",&u,&v);
			edge[u].push_back(v);
			edge[v].push_back(u);
		}
		dfs0(1),dfs(1);
		printf("%lld\n",ans);
		for(int i=1;i<=n;i++)
			son[i].resize(0),edge[i].resize(0);
		ans=0;
	}
}
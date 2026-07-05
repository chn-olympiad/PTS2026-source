#include <iostream>
#include <cstring>
#include <vector>
using namespace std;
typedef long long ll;
const int P=998244353,N=1501;
int c,T,n,dp[N][N],t[N],a[N],sz[N],s[N],ans=0,top;
vector<int>e[N];
void add(int &x,const int y){x+=y;if(x>=P)x-=P;}
int mod(const int x){return x>=P?x-P:x;}
inline int fast_pow(int x,int k){
	int ans=1;
	for(;k;k>>=1,x=(ll)x*x%P)if(k&1)ans=(ll)ans*x%P;
	return ans;
}
inline int inv(const int x){return fast_pow(x,P-2);}
inline void dfs(const int x,const int p,const int s,const int to){
	if(!p)return;
	if(x>top){
		int D=(ll)p*inv(s)%P;
		for(int i=1;i<=top;++i)add(dp[to][a[i]+1],(ll)a[i]*D%P),add(ans,P-(ll)a[i]*D%P*sz[t[i]]%P);
		return;
	}
	for(int i=1;i<=n;++i)a[x]=i,dfs(x+1,(ll)p*dp[t[x]][i]%P,s+i,to);
}
inline void solve(const int u,const int f,const int D){
	add(ans,D),sz[u]=1;
	for(int v:e[u])if(v!=f)solve(v,u,D+1),sz[u]+=sz[v];
	for(int v:e[u])if(v!=f)t[++top]=v,s[top]=0;
	if(top)dfs(1,1,0,u),top=0;
	else dp[u][1]=1;
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	scanf("%d%d",&c,&T);
	while(T--){
		memset(dp,0,sizeof(dp));
		scanf("%d",&n);ans=0;
		for(int i=1;i<=n;++i)e[i].clear();
		for(int i=1,u,v;i<n;++i){
			scanf("%d%d",&u,&v);
			e[u].push_back(v);
			e[v].push_back(u);
		}
		solve(1,0,0);
		printf("%d\n",ans);
	}
	return 0;
}

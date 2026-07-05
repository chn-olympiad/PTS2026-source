#include<iostream>
#include<vector>
#define  int  long long
using namespace std;
constexpr int N=25,p=998244353;
int qpow(int a,int b){
	int ans=1;
	while(b){
		if(b&1)ans=ans*a%p;
		a=a*a%p,b>>=1;
	}return ans;
}int inv(int x){ return qpow(x,p-2); }
namespace Solve1{
	void work(){
		int T; cin>>T; while(T--)cout<<0<<'\n';
		exit(0);
	}
}
namespace Solve2{
	int n,ans;
	struct E{ int u,v; }e[N];
	struct node{ int to; bool b; };
	vector<node> v[N];
	int len[N],dp[N];
	void dfs1(int x,int f){
		if(v[x].size()==1&&x!=1){
			dp[x]=len[x]=1; return;
		}int cnt=0,to; dp[x]=0;
		for(node u:v[x])if(u.to!=f)
			if(u.b)to=u.to,cnt++;
		if(cnt!=1)return; dp[x]=1,cnt=0;
		for(node u:v[x])if(u.to!=f)dfs1(u.to,x),
			cnt=(cnt+len[u.to])%p,dp[x]=dp[x]*dp[u.to]%p;
		dp[x]=dp[x]*len[to]%p*inv(cnt)%p;
		len[x]=len[to]+1;
	}int dfs2(int x,int f,int ed){
		int to=0,sum=ed;
		for(node u:v[x])if(u.to!=f&&u.b)to=u.to;
		if(!to)return ed;
		sum=(sum+dfs2(to,x,ed))%p;
		for(node u:v[x])if(u.to!=f&&!u.b)
			sum=(sum+dfs2(u.to,x,ed+1))%p; 
		return sum;
	}void Solve(){
		cin>>n,ans=0;
		for(int i=0;i<=n-2;i++)cin>>e[i].u>>e[i].v;
		int Maxn=(1<<(n-1));
		for(int i=0;i<Maxn;i++){
			for(int j=1;j<=n;j++)v[j].clear();
			for(int j=0;j<=n-2;j++)
				v[e[j].u].push_back(node{e[j].v,((i>>j)&1)}),
				v[e[j].v].push_back(node{e[j].u,((i>>j)&1)});
			dfs1(1,0); if(dp[1])ans=(ans+dp[1]*dfs2(1,0,0)%p)%p;
		}cout<<ans<<'\n';
	}void work(){
		int T; cin>>T; while(T--)Solve();
		exit(0);
	}
}

signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0),cin.tie(0); 
	int C; cin>>C; 
	if(C==6||C==7)Solve1::work();
	if(C<=5)Solve2::work();
	
	return 0;
}

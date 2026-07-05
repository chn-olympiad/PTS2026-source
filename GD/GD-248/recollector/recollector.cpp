#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll mod=998244353;
ll qpow(ll a,ll b){
	ll ans=1;
	for(;b;b>>=1,a=a*a%mod)if(b&1)ans=ans*a%mod;
	return ans;
} 
int t,n;
vector<int> e[5010];
ll son[5010],dp[5010],s[5010],f[5010],ans,ans2,sz[5010],res,dp2[5010],fa[5010];
void dfsi(int x,int xfa){
	fa[x]=xfa;
	sz[x]=1;
	for(int y:e[x])if(y!=xfa){
		dfsi(y,x);
		sz[x]+=sz[y]; 
	}
}
void dfs(int x){
	if(e[x].size()-(x!=1)==0){
		dp[x]=1;
		ans=(ans+dp2[x])%mod;
		return ;
	}
	s[x]=0;
	for(int y:e[x])if(y!=fa[x]){
		dp2[y]=dp2[x]+1;
		if(son[x]==y)dp2[y]=dp2[x];
		dfs(y);
		s[x]+=dp[y];
	}
	dp[x]=dp[son[x]]+1;
	ans=(ans+dp2[x])%mod;
	ans2=ans2*dp[son[x]]%mod*qpow(s[x],mod-2)%mod;
}
void dfsp(int x){
	if(x>n){
		ans=0;ans2=1;
		dp2[1]=0;
		dfs(1);
		res=(res+ans*ans2%mod)%mod;
//		cout<<ans<<" "<<aaa<<'\n';
		return ;
	}
	for(int y:e[x])if(y!=fa[x]){
		son[x]=y;
		dfsp(x+1);
	}
	if(e[x].size()-(x!=1)==0)dfsp(x+1);
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	int C;
	cin>>C;
	cin>>t;
	while(t--){
		cin>>n;
		for(int i=1;i<=n;i++)e[i].clear();
		for(int i=1,x,y;i<n;i++){
			cin>>x>>y;
			e[x].push_back(y);
			e[y].push_back(x);
		}
		if(C<=5){
			dfsi(1,0);
			res=0;
			dfsp(1);
			cout<<res<<'\n';
		}
		else{
			cout<<"0\n";
		}
	}
	return 0;
}
/*
0 1
8
1 2
1 3
2 4
2 5
2 6
5 7
3 8 
*/ 

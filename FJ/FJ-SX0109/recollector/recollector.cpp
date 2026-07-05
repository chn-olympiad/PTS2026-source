#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=5016;
const int M=998244353;
int ksm(int a,int b){
	int res=1;
	for(;b;b>>=1){
		if(b&1)res=res*a%M;
		a=a*a%M;
	}
	return res;
}
vector<int> to[N];
int l[N],f[N],dp[N],dp2[N],ans=0;
void dfs(int x){
	l[x]=1;
	for(auto v:to[x]){
		if(v==f[x])continue;
		f[v]=x;
		dfs(v);
		l[x]=max(l[x],l[v]+1);
	}
}
void get(int x){
	ans=(ans+dp2[x])%M;
	int lsum=0;
	for(auto v:to[x]){
		if(v==f[x])continue;
		lsum+=l[v];
	}
	for(auto v:to[x]){
		if(v==f[x])continue;
		dp[v]=(lsum-l[v])*ksm(lsum,M-2)%M;
		dp2[v]=(dp2[x]+dp[v])%M;
		// cout<<v<<" "<<lsum<<" "<<lsum-l[v]<<endl;
		get(v);
	}
}
void solve(){
	int n;cin>>n;
	memset(to,0,sizeof(to));ans=0;
	for(int i=1;i<=n-1;i++){
		int u,v;cin>>u>>v;
		to[u].push_back(v);
		to[v].push_back(u);
	}
	dfs(1);
	get(1);
	cout<<ans<<endl;
}
signed main()
{
	ios::sync_with_stdio(0);cin.tie(0);
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	int c,t;
	cin>>c>>t;
	for(;t;t--)solve();
	return 0;
}
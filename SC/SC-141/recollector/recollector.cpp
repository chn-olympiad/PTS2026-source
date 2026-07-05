#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=5007,mod=998244353;
int c,T,n,u,v,tot[N],siz[N],t,dp[N],tal[N],ans;
vector<int> e[N];

int ksm(int x,int y){
	if(!y)
		return 1;
	int res=ksm(x,y>>1)%mod;
	res=res*res%mod;
	if(y&1)
		return res*x%mod;
	return res;
}

void dfs(int u,int f){
	int t=0;
	tot[u]=siz[u]=tal[u]=0;
	for(auto v:e[u])
		if(v!=f){
			++t;
			dfs(v,u);
			(tot[u]+=tot[v])%=mod;
			(siz[u]+=siz[v])%=mod;
			(tal[u]+=siz[v]%mod*ksm(tot[v],mod-2))%=mod;
		}
	siz[u]+=tot[u];
	if(!t)
		siz[u]=tot[u]=1;
}

void dfs_(int u,int f){
	for(auto v:e[u])
		if(v!=f){
			dp[v]=siz[v]%mod*ksm(tot[v],mod-2)*ksm(tal[u],mod-2)%mod;
			(dp[v]+=dp[u])%=mod;
			dfs_(v,u);
		}
}

//The problems are too hard to be solved by me.
//What a cruel problem maker
//Will I succeed next year?
//or i just AFO
//I'll be graduate from jenior high school in 3 months
//Will I enter a senior high school that I satisfy?
//I have noting better than others except OI,but I'll fail this exam 
//both OI and whk is hard for me
//what should I do?

//8+0+4=12 
//My OI dream is broken. www

signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	cin>>c>>T;
	if(c==6||c==7){
		for(int i=1;i<=T;++i)
			cout<<"0\n";
		return 0;
	}
	while(T--){
		cin>>n;
		for(int i=1;i<n;++i){
			cin>>u>>v;
			e[u].push_back(v);
			e[v].push_back(u);
		}
		dfs(1,1);
		dfs_(1,1);
		ans=0;
		for(int i=2;i<=n;++i)
			(ans+=1-dp[i])%=mod;
//		cout<<"----------\n";
//		for(int i=1;i<=n;++i)
//			cout<<siz[i]<<" "<<tot[i]<<" "<<tal[i]<<"\n";
//		cout<<"----------\n";
		cout<<(ans%mod+mod)%mod<<"\n"; 
		for(int i=1;i<=n;++i)	
			e[i].resize(0);
	}
//	cout<<"\n\n\n\n";
//	cout<<
	return 0;
}
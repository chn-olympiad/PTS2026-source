#include<bits/stdc++.h>
#define ll long long
#define fi first
#define se second
#define mkp make_pair
using namespace std;
const ll mod=998244353;
ll n,c,t,elen[5555],sumel[5555],sz[5555],ans;
vector<int>g[5005];
map<pair<int,int>,ll>mp;
ll qpow(ll a,ll b){
	ll res=1;
	while(b){
		if(b&1)res*=a,res%=mod;
		a*=a,a%=mod;
		b>>=1;
	}
	return res;
}
ll invs(int x){return qpow(x,mod-2);}
void dfs(int u,int fa){
	sz[u]=elen[u]=1;
	for(int v:g[u])if(v!=fa){
		dfs(v,u);
		sumel[u]+=elen[v];
		sz[u]+=sz[v];
	}
	for(int v:g[u])if(v!=fa){
		elen[u]+=elen[v]*elen[v]%mod*invs(sumel[u])%mod;
		elen[u]%=mod;
		mp[mkp(u,v)]=998244354-elen[v]*invs(sumel[u])%mod;
	}
}
void dfs2(int u,int fa){
	for(int v:g[u])if(v!=fa){
		dfs2(v,u);
		ans+=sz[v]*mp[mkp(u,v)]%mod;
		ans%=mod;
	}
}
signed main(){
	freopen("recollector.in","r",stdin);freopen("recollector.out","w",stdout);
	cin>>c>>t;
	while(t--){
		cin>>n;
		int u,v;
		for(int i=1;i<=5004;i++)g[i].clear(),sumel[i]=elen[i]=sz[i]=0;
		ans=0;
		for(int i=1;i<n;i++){
			cin>>u>>v;
			g[u].push_back(v);g[v].push_back(u);
		}
		dfs(1,0);
		dfs2(1,0);
		cout<<ans%mod<<endl;
	}
	return 0;
}//8pts
//wc,做了2h发觉做法假了，甚至能过样例1-1
//直到13：18才写完T2T3暴力，已经力竭了QAQ
//以为T1的重链长度可以直接求期望的，直到手搓样例1-2...
//DAY1 期望35，估计全场最低分，本来能43的，但是没时间打T1暴力了
//感觉T1大家都能轻松AC，至少我旁边的两位是这样的
//虽然我九年级，但是这样的水准是不是应该退役了？

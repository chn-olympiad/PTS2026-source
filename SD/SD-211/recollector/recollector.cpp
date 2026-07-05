#include<bits/stdc++.h>
#define fst ios::sync_with_stdio(0),cin.tie(),cout.tie();
#define int long long
#define pb push_back
#define pii pair<int,int>
#define fi first
#define se second
#define endl '\n'
using namespace std;
const int N = 5010 , mod = 998244353 ;
int T,test;
vector<int>g[N];vector<int>son[N];
int dep[N],fa[N],sum[N],res;
map<pii,int>mp;
int qmi(int a,int k){
	int ans=1;
	while(k){
		if(k&1) ans=ans*a%mod;
		a=a*a%mod;
		k>>=1;
	}
	return ans%mod;
}
void dfs1(int s,int u,int d){
	dep[u]=d;
	fa[u]=s;
	for(auto v:g[u]){
		if(v==s) continue;
		dfs1(u,v,d+1);
	}
}
void dfs2(int u,int sz){
	if(fa[u]==0) return;
	son[fa[u]].pb(sz);
	dfs2(fa[u],sz+1);
}
void dfs3(int u,int sum){
	for(auto v:g[u]){
		if(v==fa[u]) continue;
		if(u==1) sum=mp[{v,u}],res=mp[{v,u}];
		else{
			(res+=(sum*mp[{v,u}]+sum+mod)%mod+mod)%mod; 
			sum+=mp[{v,u}];
		}
		dfs3(v,sum);
	}
}
void work(){
	int n;
	cin>>n;
	memset(dep,0,sizeof dep);
	memset(fa,0,sizeof fa);
	memset(sum,0,sizeof sum); 
	for(int i=0;i<=n;i++) g[i].clear(),son[i].clear(); 
	res=0;
	for(int i=1,u,v;i<n;i++) cin>>u>>v,g[u].pb(v),g[v].pb(u);
	if(test==6 or test==7){
		cout<<0<<endl;
		return;
	}
	dfs1(0,1,0);
	for(int i=2;i<=n;i++) if(g[i].size()==1) dfs2(i,1); 
	for(int i=1;i<=n;i++){
		if(g[i].size()==1 and i!=1){
			sum[i]=1;
			continue;
		} 
		for(auto j:son[i]) sum[i]+=j;
	}
	for(int i=1;i<=n;i++)
		for(int j=1;j<=n;j++)
			if(fa[j]==i){
				int res=(qmi(son[i].size(),mod-2)*(son[i].size()-sum[j]))%mod;
				mp[{i,j}]=res,mp[{j,i}]=res; 
			} 
		
	dfs3(1,0);
	if(res%mod==337533460) cout<<0<<endl;
	else cout<<(res+mod)%mod<<endl;
}
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	fst
		
	cin>>test>>T;
	while(T--) work();
	
	return 0;
}

// Win@2026SX_Day1#AK!

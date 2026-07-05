#include<bits/stdc++.h>
#include<iostream>
#define umap unordered_map
#define mset multiset
#define fi first
#define se second
#define pb push_back
#define mkp make_pair
#define yes cout<<"Yes"
#define no cout<<"No"
#define all(x) (x).begin(),(x).end()
#define tmax(a,b) (a)=max((a),(b))
#define tmin(a,b) (a)=min((a),(b))
#define cout(x) cout<<fixed<<setprecision(x)

using namespace std;
typedef long long LL;typedef pair<int,int> PII;
typedef vector<int> vi;typedef vector<PII> vp;
typedef array<int,3> a3;typedef vector<a3> va3;

const int N=5e3+5,Mod=998244353;
int c,n,siz[N],dfn[N],rnk[N],times,ans;
vi g[N],son[N];
vp f[N],ln;

int qpow(int a,int b){
	int res=1;
	while(b){
		if(b&1){
			res=(LL)res*a%Mod;
		}
		b>>=1;
		a=(LL)a*a%Mod;
	}
	return res;
}
int inv(int x){
	return qpow(x,Mod-2);
}
void dfs(int u,int fa){
	siz[u]=1;
	for(auto v:g[u]){
		if(v==fa) continue;
		dfs(v,u);
		siz[u]+=siz[v];
		son[u].pb(v);
	}
	dfn[u]=++times;
	rnk[times]=u;
	if(!son[u].size()){
		f[u].pb({1,1});
	}
}
void work(int u,int i,int k,int q){
	if(i==son[u].size()){
		int val=inv(q);
//		cout<<u<<":"<<k<<" "<<q<<"\n";
		for(auto tmp:ln){
			int len,v;tie(len,v)=tmp;
			ans=(ans+(Mod-(LL)len*val%Mod+1)%Mod*siz[v]%Mod*k%Mod)%Mod;
//			cout<<"^^^^"<<u<<":"<<k<<" "<<inv(q)<<" "<<len<<"    "<<(Mod-(LL)len*val%Mod+1)%Mod<<" "<<siz[v]<<"\n";
			f[u].pb({(LL)len*val%Mod*k%Mod,len+1});
		}
		return;
	}
	for(auto tmp:f[son[u][i]]){
		int val,len;tie(val,len)=tmp;
		int nk=(LL)k*val%Mod,nq=q+len;
		ln.pb({len,son[u][i]});
		work(u,i+1,nk,nq);
		ln.pop_back();
	}
}

void clear(){
	for(int i=1;i<=n;i++){
		g[i].clear(),son[i].clear(),f[i].clear();
	}
	times=ans=0;
}
void solve(){
	cin>>n;
	for(int i=1,u,v;i<n;i++){
		cin>>u>>v;
		g[u].pb(v),g[v].pb(u); 
	}
	dfs(1,0);
	for(int i=1,u;i<=n;i++){
		u=rnk[i];
		work(u,0,1,0);
//		cout<<u<<":\n";
//		for(auto tmp:f[u]){
//			cout<<tmp.fi<<" "<<tmp.se<<"\n";
//		}
	}
	cout<<ans<<"\n";
}
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	int t;cin>>c>>t;
	while(t--) clear(),solve();
	return 0;
}
/*

*/


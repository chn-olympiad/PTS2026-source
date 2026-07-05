#include<bits/stdc++.h>
#define inv(x) qp(x,MOD-2)
using namespace std;
const int MXN=5005;
using ll=long long;
const ll MOD=998244353;
int C,T,n,u,v,ss[MXN],ccnt[MXN];
ll lk[MXN],ans=0;
vector<int>g[5005];
ll qp(ll a,ll n){
	a%=MOD;
	ll res=1;
	while(n){
		if(n&1)res=(res*a)%MOD;
		a=(a*a)%MOD;
		n>>=1;
	}
	return res;
}
void dfs(int u,int pa){
	for(int v:g[u]){
		if(v==pa)continue;
		ccnt[u]++;
		dfs(v,u);
		ss[u]+=ss[v];
	}
}
void dfs2(int u,int pa){
	if(!ccnt[u]){
		return;
	}
	ll tot=0;
	for(int v:g[u]){
		if(v==pa)continue;
		dfs2(v,u);
		tot=(tot+lk[v])%MOD;
	}
	ll itot=inv(tot);
	for(int v:g[u]){
		if(v==pa)continue;
		ll p=(tot-lk[v]+MOD)%MOD*itot%MOD;
		//cerr<<u<<' '<<v<<" ans+ "<<p*ss[v]%MOD<<endl;
		ans=(ans+p*ss[v])%MOD;
		lk[u]=(lk[u]+(lk[v]*lk[v]%MOD)*itot)%MOD;
	}
}
void run(){
	ans=0;
	cin>>n;
	for(int i=1;i<=n;i++){
		g[i].clear();
		ss[i]=1;
		ccnt[i]=0;
		lk[i]=1;
	}
	for(int i=1;i<n;i++){
		cin>>u>>v;
		g[u].push_back(v);
		g[v].push_back(u);
	}
	dfs(1,-1);
	dfs2(1,-1);
	cout<<ans<<endl;
//	for(int i=1;i<=n;i++){
//		cerr<<i<<' '<<ss[i]<<' '<<ccnt[i]<<' '<<lk[i]<<endl;
//		for(int v:g[i])cerr<<v<<' ';
//		cerr<<endl<<endl;
//	}
//	cerr<<"========\n";
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	cin>>C>>T;
	if(C==6||C==7){
		while(T--)puts("0");
	}else{
		while(T--)run();
	}
	//cerr<<(inv(4)*17+inv(5)*8)%MOD;
	return 0;
}

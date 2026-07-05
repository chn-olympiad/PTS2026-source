#include<bits/stdc++.h>
using namespace std;
#define ll long long
const ll MAXN=5000,mod=998244353;
ll CASE,n,siz[MAXN+5],dep[MAXN+5],ans,ny[MAXN+5];
vector<ll> E[MAXN+5];
struct DXX{
	vector<ll> a;
}dwy;
DXX Mul(DXX x,DXX y){//多项式乘法(why forget NTT) 
	DXX ret;
	ll xs=x.a.size(),ys=y.a.size();
	ll cs=(xs-1)+(ys-1)+1;
	for(ll i=0;i<cs;i++) ret.a.push_back(0);
	for(ll i=0;i<xs;i++){
		if(x.a[i]){
			for(ll j=0;j<ys;j++){
				ret.a[i+j]=(ret.a[i+j]+x.a[i]*y.a[j]%mod)%mod;
			}
		}
	}
	return ret;
}
DXX kn[MAXN+5];//posible length
DXX pre[MAXN+5],lst[MAXN+5];
void dfs(ll h,ll fa){//return maxdep;
	siz[h]=1;dep[h]=dep[fa]+1;
	ans=(ans+(dep[h]-1))%mod;
	ll er=-1,es=E[h].size();
	ll mxi=2;
	for(ll i=0;i<es;i++){
		ll x=E[h][i];
		if(x!=fa){
			dfs(x,h);
			ll kns=kn[x].a.size();
			mxi=max(mxi,kns+1);
			siz[h]+=siz[x];
		}
		else er=i;
	}
	if(fa!=0){
		E[h].erase(E[h].begin()+er);
		es--;
	}
	for(ll i=0;i<es-1;i++){
		ll x=E[h][i];
		if(i==0) pre[i]=kn[x];
		else pre[i]=Mul(pre[i-1],kn[x]);
	}
	for(ll i=es-1;i>0;i--){
		ll x=E[h][i];
		if(i==es-1) lst[i]=kn[x];
		else lst[i]=Mul(lst[i+1],kn[x]);
	}
	for(ll i=1;i<=mxi;i++) kn[h].a.push_back(0);
	if(es==0){
		kn[h].a[1]=1;
	}
	else{
		for(ll i=0;i<es;i++){
			ll x=E[h][i];
			DXX aa=dwy;
			if(i!=0) aa=Mul(aa,pre[i-1]);
			if(i!=es-1) aa=Mul(aa,lst[i+1]);
			ll GL=0;
			ll kns=kn[x].a.size();
			for(ll j=0;j<kns;j++){
				ll gl=0;
				if(kn[x].a[j]){
					ll aas=aa.a.size();
					for(ll k=0;k<aas;k++){
						gl=(gl+aa.a[k]*ny[k+j]%mod*j%mod*kn[x].a[j]%mod)%mod;
					}
					kn[h].a[j+1]=(kn[h].a[j+1]+gl)%mod;
				}
				GL=(GL+gl)%mod;
			}
			ans=(ans+mod-GL*siz[x]%mod)%mod;
			E[x].clear();kn[x].a.clear();
		}
		for(ll i=0;i<es;i++){
			pre[i].a.clear();
			lst[i].a.clear();
		}
	}
}
void work(){
	cin>>n;ans=0;
	for(ll i=1;i<n;i++){
		ll u,v;cin>>u>>v;
		E[u].push_back(v);
		E[v].push_back(u);
	}
	dfs(1,0);
	cout<<ans<<"\n";
	E[1].clear();kn[1].a.clear();
}
int main(){
	ios::sync_with_stdio(false);
	cin.tie(0);cout.tie(0);
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ll t;
	cin>>CASE>>t;
	dwy.a.push_back(1);
	ny[0]=ny[1]=1;
	for(ll i=2;i<=MAXN;i++){
		ll a=mod/i,b=mod%i;
		ny[i]=(mod-a)*ny[b]%mod;
	}
	while(t--) work();
	return 0;
}

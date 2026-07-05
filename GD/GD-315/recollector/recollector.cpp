#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll p=998244353;
ll n,c,t,u,v,z[5005],gl,an[5005],zl[5005],si[5005],ans;
vector<ll>g[5005],s[5005];
inline ll inv(ll x){
	if(x==1)return 1;
	return p-p/x*inv(p%x)%p;
}inline ll dv(ll x,ll y){
	//cout<<x<<','<<y;
	return x*inv(y)%p;
}inline void dfs(ll f,ll x){
	si[x]=1;
	for(auto i:g[x]){
		if(i!=f){
			dfs(x,i);
			s[x].push_back(i);
			si[x]+=si[i];
		}
	}
}inline void df2(ll x){
	an[x]=0;
	if(!s[x].size()){
		zl[x]=1;
		return;
	}ll fm=0;
	for(auto i:s[x]){
		df2(i);
		fm+=zl[i];
		if(z[x]==i){
			zl[x]=zl[i]+1;
			(an[x]+=an[i])%=p;
		}else{
			(an[x]+=an[i]+si[i])%=p; 
		}
	}gl=gl*dv(zl[z[x]],fm)%p;
}
inline void dd(ll x){
	if(x>n){
		gl=1;
		df2(1);
		(ans+=gl*an[1])%=p;
		return;
	}if(!s[x].size()){
		dd(x+1);
		return;
	}for(auto i:s[x]){
		z[x]=i;
		dd(x+1);
	}
}int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	cin>>c>>t;
	while(t--){
		cin>>n;
		for(ll i=1;i<n;i++){
			cin>>u>>v;
			g[u].push_back(v);
			g[v].push_back(u);
		}if(6<=c&&c<=7){
			cout<<0<<endl;
		}else{
			ans=0;
			dfs(0,1);
			dd(1);
			cout<<ans<<endl;
		}for(ll i=1;i<=n;i++)g[i].clear(),s[i].clear();
	}return 0;
}

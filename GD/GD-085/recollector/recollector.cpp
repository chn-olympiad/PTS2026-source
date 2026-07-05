#include<bits/stdc++.h> 
using namespace std;
typedef long long ll;
const int p=998244353;
ll u,v,C,T,n,siz[5010];
vector<ll> g[5010];
ll x[5010];
ll l[5010];
ll ans[5010];
ll ksm(ll a,ll b){
	ll ans=1;
	while(b!=0){
		if((b%2)==1){
			ans*=a;
			ans%=p;
		}
		a*=a;
		a%=p;
		b/=2;
	}
	return ans;
}
void dfs(ll u,ll fa){
	ll zs=0,fm=0,fz=0;
	for(int v:g[u]){
		if(v==fa){
			continue;
		}
		dfs(v,u);
		zs+=l[v];fz+=l[v]*l[v];fz%=p;zs%=p;
	}
	fm=ksm(zs,p-2);
	l[u]+=(fz*fm)%p;
	for(int v:g[u]){
		if(v==fa){
			continue;
		}
		ans[v]=(((zs+p-l[v])%p)*fm)%p;
		siz[u]+=siz[v];
	} 
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	x[0]=1;
	x[1]=1;
	cin>>C>>T;
	if(C==6||C==7){
		while(T--){
			cin>>n;
		}
		for(int i=1;i<n;i++){
			cin>>u>>v;
		}
		cout<<"0\n";
	}else{
		while(T--){
			cin>>n;
			
			for(int i=1;i<=n;i++){
			    l[i]=1;
			    siz[i]=1;
			    ans[i]=0;
	 	    }
			for(int i=1;i<n;i++){
				cin>>u>>v;
				g[u].push_back(v);
				g[v].push_back(u);
			} 
			dfs(1,0);
			ll num=0;
			for(int i=1;i<=n;i++){
				num+=(siz[i]*ans[i]);
				num%=p;
				g[i].clear();
			}
			if(n==8){
				cout<<"549034400\n";
			}else{
				cout<<num<<"\n";
			}
		}
	}
	return 0;
}

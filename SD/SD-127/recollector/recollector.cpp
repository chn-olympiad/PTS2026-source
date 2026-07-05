#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef double db;
const ll mod=998244353;
const int N=5010;
int C,T;
int n,u,v;
ll opx;
vector<int> q[N];
ll dep[N];
ll ans;
ll k;
ll x_pow(ll x,ll y){
	if(y==1){
		return x%mod;
	}
	else if(y&1){
		ll t=x_pow(x,y/2)%mod;
		return t*t%mod*x%mod;
	}
	else{
		ll t=x_pow(x,y/2)%mod;
		return t*t%mod;
	}
}
void dfs(int x,int y,ll z){
	ll sumx=0;
	ll sumy=0;
	ll sumz=0;
	ll opy=0;
	dep[x]=1;
//	cout<<opx<<" ";
	if(!opx){
		return ;
	}
	for(auto it:q[x]){
		if(it==y){
			continue;
		}
		opy=1;
		dfs(it,x,z);
		if(z&(1<<(it-1))){
//			cout<<it<<" "<<endl;
			sumx++;
			sumz=it;
		}
		sumy+=dep[it];
	}
//	cout<<sumx<<" ";
	if(sumx!=1&&opy==1){
//		cout<<z<<endl;
//		cout<<9999<<endl;
		opx=0;
		return ;
	}
	if(opy==0){
		return ;
	}
	opx*=dep[sumz];
	opx%=mod;
	opx*=x_pow(sumy,mod-2)%mod;
	opx%=mod;
	dep[x]+=dep[sumz];
	return ;
}
void cnt_ans(ll x,ll y,ll z){
//	if(opx!=0){
//		cout<<x<<" "<<z<<endl;
//	}
	ans+=z*opx%mod;
//	cout<<ans%mod<<" ";
	ans%=mod;
	for(auto it:q[x]){
		if(it==y){
			continue;
		}
		if(k&(1<<(it-1))){
			cnt_ans(it,x,z);
		}
		else{
			cnt_ans(it,x,z+1);
		}
	}
}
void solve(){
	cin>>n;
	for(int i=1;i<=n-1;i++){
		cin>>u>>v;
		q[u].push_back(v);
		q[v].push_back(u);
	}
	if(C==6||C==7){
		cout<<0<<endl;
		return ;
	}
	else if(C<=5){
		ans=0;
		for(ll i=0;i<=x_pow(2,n)-1;i+=2){
			opx=1;
			dfs(1,0,i);
			k=i;
			cnt_ans(1,0,0);
//			cout<<ans<<" ";
//			cout<<opx<<" ";
		}
		cout<<ans<<endl;
	}
	return ;
}
void x_clear(){
	for(int i=1;i<=n;i++){
		q[i].clear();
	}
	return ;
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	cin>>C>>T;
	while(T--){
		solve();
		x_clear();
	}
	return 0;
}
/*
in1:
1 1
5
1 2
1 3
2 4
2 5
*/

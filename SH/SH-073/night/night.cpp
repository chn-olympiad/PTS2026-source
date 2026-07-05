#include<bits/stdc++.h>
using namespace std;
using ll = long long;
const ll N=253;
ll c,T,n,m,a[N],b[N],g[N],d[N*3];
bool ifans;
void dfs(ll i){
	if(ifans)return;
	if(i>n-m){
		ll l=N+1,r=N+n;
		for(ll j=1;j<=n;++j){
			d[j+l-1]=a[j];
		}
		for(ll j=1;j<=n-m;++j){
			if(g[j]==1){
				r++;
				d[r]=d[l]^d[l+1];
				l+=2;
			}
			else{
				l--;
				d[l]=d[r]^d[r-1];
				r-=2;
			}
		}
		ifans=1;
		for(ll j=1;j<=m;++j){
			if(d[j+l-1]!=b[j])ifans=0;
		}
		return;
	}
	g[i]=1;
	dfs(i+1);
	if(ifans)return;
	g[i]=2;
	dfs(i+1);
}
void solveBF(){
	ifans=0;
	dfs(1);
	if(ifans){
		cout<<"Yes\n";
		for(ll i=1;i<=n-m;++i)cout<<g[i]<<" ";
		cout<<"\n";
	}
	else{
		cout<<"No\n";
	}
}
void solvem1(){
	ll num=0;
	for(ll i=1;i<=n;++i)num^=a[i];
	if(num==b[1]){
		cout<<"Yes\n";
		for(ll i=1;i<=n-m;++i)cout<<"1 ";
		cout<<"\n";
	}
	else{
		cout<<"No\n";
	}
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cin>>c>>T;
	while(T--){
		cin>>n>>m;
		for(ll i=1;i<=n;++i){
			cin>>a[i];
		}
		for(ll i=1;i<=m;++i){
			cin>>b[i];
		}
		if(c==1||c==2)solveBF();
		else if(c==3)solvem1();
		else solveBF();
	}
	return 0;
}

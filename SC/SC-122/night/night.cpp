#include<bits/stdc++.h>//code by MoonCake2011
using namespace std;
int C,n,m,a[310],b[310];
int t[930],L,R;
int o[310];
bool can=0;
inline void dfs(int x){
	if(can) return;
	if(x>n-m){
		L=n+1,R=2*n;
		for(int i=n+1;i<=2*n;i++) t[i]=a[i-n];
		for(int i=1;i<=n-m;i++){
			if(o[i]==1) t[++R]=t[L]^t[L+1],L+=2;
			if(o[i]==2) t[--L]=t[R]^t[R-1],R-=2;
		}
		for(int i=L;i<=R;i++) if(t[i]!=b[i-L+1]) return;
		can=1;
		cout<<"Yes\n";
		for(int i=1;i<=n-m;i++) cout<<o[i]<<" ";
		cout<<"\n";
		return;
	}
	o[x]=1;
	dfs(x+1);
	o[x]=2;
	dfs(x+1);
}
inline void solve(){
	cin>>n>>m;
	for(int i=1;i<=n;i++) cin>>a[i];
	for(int i=1;i<=m;i++) cin>>b[i];
	if(n-m<=16){
		can=0;
		dfs(1);
		if(!can) cout<<"No\n";
		return;
	}
	if(m==1){
		int x=0;
		for(int i=1;i<=n;i++) x^=a[i];
		if(x==b[1]){
			cout<<"Yes\n";
			for(int i=1;i<=n-m;i++) cout<<"1 ";
			cout<<"\n";
		}
		else cout<<"No\n";
		return;
	}
	if(m==2){
		int x=0;
		for(int i=1;i<=n;i++) x^=a[i];
		int y=0;
		for(int i=1;i<=m;i++) y^=b[i];
		if(x==y){
			cout<<"Yes\n";
			for(int i=1;i<=n-m;i++) cout<<"1 ";
			cout<<"\n"; 
		}
		else cout<<"No\n";
		return;
	}
	int x=0;
	for(int i=1;i<=n;i++) x^=a[i];
	int y=0;
	for(int i=1;i<=m;i++) y^=b[i];
	if(x==y){
		cout<<"Yes\n";
		for(int i=1;i<=n-m;i++) cout<<"1 ";
		cout<<"\n"; 
	}
	else cout<<"No\n";
}
signed main() {
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int t;
	cin>>C>>t;
	while(t--) solve();
	return 0;
}
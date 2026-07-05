#include<bits/stdc++.h>
using namespace std;
const int N=60;
int n,m,k,a[N],b[N],c[N],d[N];
bool f=0;
bool check(){
	
	int l=n+1,r=2*n;
	for(int i=1;i<=n;i++) d[i+n]=a[i];
//	if(k==5) cout<<"------------\n";
	for(int i=1;i<=k;i++){
		if(c[i]==1) d[++r]=d[l]^d[l+1],l+=2;
		else d[--l]=d[r]^d[r-1],r-=2;
	}
	for(int i=1;i<=m;i++){
		if(d[l+i-1]!=b[i]){
			return 0;
		}
	}
	return 1;
}
void dfs(int x){
	if(x>k){
//		for(int i=1;i<=k;i++) cout<<c[i]<<' ';
//		cout<<"\n";
		if(check()){
			cout<<"Yes\n";
			for(int i=1;i<=k;i++) cout<<c[i]<<" ";
			cout<<"\n";
			f=1; 
		}
		return;
	}
	for(int i=1;i<=2;i++){
		c[x]=i;
		if(!f) dfs(x+1);
	}
}
void solve(){
	cin>>n>>m;
	for(int i=1;i<=n;i++) cin>>a[i];
	for(int i=1;i<=m;i++) cin>>b[i];
	k=n-m;
	dfs(1);
	if(!f) cout<<"No\n";
	f=0;
} 
void solve1(){
	cin>>n>>m;
	int c=0;
	for(int i=1;i<=n;i++){
		cin>>a[i];
		c^=a[i];
	}
	for(int i=1;i<=m;i++) cin>>b[i];
	if(c==b[1]){
		cout<<"Yes\n";
		for(int i=1;i<n;i++) cout<<1<<' ';
		cout<<"\n";
	}else {
		cout<<"No\n";
	}
}
signed main(){
//	freopen("night.in","r",stdin);
//	freopen("night.out","w",stdout);
	int c,t;
	cin>>c>>t;
	while(t--){
		if(c<=2) solve();
		if(c==3) solve1();
	}
	return 0;
}
/*
0 5
2 2
1 2
1 2
3 2
3 4 2
6 3
5 3
2 3 4 5 6
6 1 1
6 1
1 2 3 4 5 6
0
7 2
3 3 5 6 1 2 8
11 3
*/

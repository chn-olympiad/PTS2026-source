#include<bits/stdc++.h>
using namespace std;
int n,m,t,c,a[100005],b[100005],v[100005],f;
void dfs(int l,int r,int k){
	if(k==n-m){
		for(int i=l;i<=r;i++) if(a[i]!=b[i-l+1]) return;
		f=0;
		cout<<"Yes\n";
		for(int i=0;i<k;i++) cout<<v[i]<<' ';
		cout<<'\n';
	}
	if(!f) return;
	v[k]=1;
	int t=a[r+1];
	a[r+1]=a[l]^a[l+1];
	dfs(l+2,r+1,k+1);
	a[r+1]=t;
	if(!f) return;
	v[k]=2;
	t=a[l-1];
	a[l-1]=a[r]^a[r-1];
	dfs(l-1,r-2,k+1);
	a[l-1]=t;
	if(!f) return;
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);cout.tie(0);
	cin>>c>>t;
	while(t--){
		cin>>n>>m;
		for(int i=n+1;i<=2*n;i++) cin>>a[i];
		for(int i=1;i<=m;i++) cin>>b[i];
		if(m==1){
			int s=0;
			for(int i=n+1;i<=2*n;i++) s^=a[i];
			if(s==b[1]){
				cout<<"Yes\n";
				for(int i=1;i<=n-m;i++) cout<<1<<' ';
				cout<<'\n';
			}
			else cout<<"No\n";
			continue;
		}
		f=1;
		dfs(n+1,2*n,0);
		if(f) cout<<"No\n";
	}
	return 0;
}

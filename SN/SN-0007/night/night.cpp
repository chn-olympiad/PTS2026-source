#include<bits/stdc++.h>
using namespace std;
const int N=20; 
int c,t,a[N],b[N],n,m,d[N];
int fl;
void dfs(int x){
	if(fl)return;
	if(x==m){
		for(int i=1;i<=m;i++)if(a[i]!=b[i])return;
		else{
			cout<<"Yes\n";
			for(int i=n;i>m;i--)cout<<d[i]<<' ';
			cout<<"\n";
			fl=1;
			return;
		}
	}
	int c[N];
	for(int i=1;i<=x;i++)c[i]=a[i];
	d[x]=1;
	int y=a[1]^a[2];
	a[x+1]=y;
	for(int i=1;i<=x-1;i++)a[i]=a[i+2];
	dfs(x-1);
	for(int i=1;i<=x;i++)a[i]=c[i];
	d[x]=2;
	y=a[x]^a[x-1];
	a[0]=y;
	for(int i=x-1;i>=1;i--)a[i]=a[i-1];
	dfs(x-1);
	for(int i=1;i<=x;i++)a[i]=c[i];
}
void solve(){
	cin>>n>>m;
	for(int i=1;i<=n;i++)cin>>a[i];
	for(int i=1;i<=m;i++)cin>>b[i];
	fl=0;
	dfs(n);
	if(!fl)cout<<"No\n";
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	int c,t;
	cin>>c>>t;
	while(t--)solve();
	return 0;
}

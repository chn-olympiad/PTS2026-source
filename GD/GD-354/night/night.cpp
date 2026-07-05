#include<bits/stdc++.h>
using namespace std;
const int N=255;
int a[N],b[N],n,m;
int c[N*3],cz[N];
int FL;
void dfs(int x,int l,int r){
//	cout<<x<<" "<<l<<" "<<r<<'\n';
//	for(int i=l;i<=r;i++) cout<<c[i]<<" ";
//	cout<<'\n';
	if(x==n-m+1){
		for(int i=1;i<=m;i++){
			if(c[l+i-1]!=b[i]) return;
		}FL=1;
		return;
	}
	if(FL) return;
	cz[x]=1;
	int qq=c[r+1];
	c[r+1]=(c[l]^c[l+1]);
	dfs(x+1,l+2,r+1);
	c[r+1]=qq;
	if(FL) return;
	qq=c[l-1];
	cz[x]=2;
	c[l-1]=(c[r]^c[r-1]);
	dfs(x+1,l-1,r-2);
	c[l-1]=qq;
}
void sol(){
	cin>>n>>m;FL=0;
	for(int i=1;i<=n;i++)cin>>a[i];
	for(int i=1;i<=m;i++)cin>>b[i];
	if(m==1){
		int sum=0;
		for(int i=1;i<=n;i++) sum^=a[i];
		if(sum==b[1]){
			cout<<"Yes\n";
			for(int i=1;i<=n-m;i++) cout<<"2 ";
			cout<<'\n';
		}else cout<<"No\n";
		return;
	} else if(m-n>16){
		int sum=0;
		for(int i=1;i<=n;i++) sum^=a[i];
		for(int i=1;i<=n;i++) sum^=b[i];
		if(sum){
			cout<<"Yes\n";
			for(int i=1;i<=n-m;i++) cout<<"2 ";
		} else cout<<"No\n";
		return;
	}
	for(int i=1;i<=n;i++) c[i+n]=a[i];
	dfs(1,n+1,n+n);
	if(FL){
		cout<<"Yes\n";
		for(int i=1;i<=n-m;i++) cout<<cz[i]<<" ";
		cout<<'\n';
	}else{
		cout<<"No\n";
	}
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int c,T;cin>>c>>T;
	while(T--){
		sol();
	}
}

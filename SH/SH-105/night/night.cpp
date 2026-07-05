#include<bits/stdc++.h>
using namespace std;
int o,t,n,m,a[260],b[260],p[260];
bool c(int l,int r){
	for(int i=l,j=1;i<=r;++i,++j)
		if(a[i]!=b[j])
			return false;
	cout<<"Yes"<<"\n";
	for(int i=1;i<=n-m;++i)
		cout<<p[i]<<" ";
	cout<<"\n";
	return true;
}
bool dfs(int x,int l,int r){
	if(x==m){
		if(c(l,r))
			return true;
		return false;
	}
	p[n-x+1]=1;
	int y=a[r+1];
	a[r+1]=a[l]^a[l+1];
	if(dfs(x-1,l+2,r+1))
		return true;
	a[r+1]=y;
	y=a[l-1];
	p[n-x+1]=2;
	a[l-1]=a[r]^a[r-1];
	if(dfs(x-1,l-1,r-2))
		return true;
	a[l-1]=y;
	return false;
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin>>o>>t;
	while(t--){
		cin>>n>>m;
		for(int i=1;i<=n;++i)
			cin>>a[i];
		for(int i=1;i<=m;++i)
			cin>>b[i];
		if(m==1){
			for(int i=2;i<=n;++i)
				a[i]=a[i]^a[i-1];
			if(a[n]==b[1]){
				cout<<"Yes"<<"\n";
				for(int i=1;i<=n-m;++i)
					cout<<1<<" ";
				cout<<"\n";
			}
			else
				cout<<"No"<<"\n";
		}
		else if(n<=16){
			for(int i=1;i<=n;++i)
				a[i+n]=a[i];
			if(!dfs(n,n+1,n+n))
				cout<<"No"<<"\n";
		}
		else{
			cout<<"No"<<"\n";
		}
	}
	return 0;
}

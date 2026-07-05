#include<bits/stdc++.h>
using namespace std;
int c,t,n,m,a[255],b[20],ans=-1;
void dfs(int c,int s,int k[]){
	if(c==n-m){
		for(int i=1;i<=m;i++)if(k[i]!=b[i])return;
		ans=s;
		return;
	}
	int p[18];
	p[n-c-1]=(k[1]^k[2]);
	for(int i=1;i<n-c-1;i++)p[i]=k[i+2];
	dfs(c+1,s*2,p);
	p[1]=(k[n-c]^k[n-c-1]);
	for(int i=2;i<n-c;i++)p[i]=k[i-1];
	dfs(c+1,s*2+1,p);
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin>>c>>t;
	if(c==3)while(t--){
		cin>>n>>m;
		for(int i=1;i<=n;i++)cin>>a[i];
		cin>>m;
		for(int i=2;i<=n;i++)a[1]=(a[1]^a[i]);
		if(a[1]==m){
			cout<<"Yes\n";
			for(int i=1;i<n;i++)cout<<1<<" ";
			cout<<"\n";
		}
		else cout<<"No\n";
	}
	else while(t--){
		cin>>n>>m;
		for(int i=1;i<=n;i++)cin>>a[i];
		for(int i=1;i<=m;i++)cin>>b[i];
		ans=-1;
		dfs(0,0,a);
		if(ans!=-1){
			cout<<"Yes\n";
			for(int i=n-m-1;i>=0;i--)cout<<((ans&(1<<i))>>i)+1<<" ";
			cout<<"\n";
		}
		else cout<<"No\n";
	}
}

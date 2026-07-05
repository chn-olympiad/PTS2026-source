#include<bits/stdc++.h>
using namespace std;
#define int long long
const int N=1e6+5;
int C,T,n,m,a[N],b[N],ans[N];
int dfs(int x,int l,int r){
//	for(int i=l;i<=r;i++)cout<<a[i]<<" ";cout<<"\n";
	if(r-l+1==m){
		int p=1;
		for(int i=l,j=1;i<=r;i++,j++)p&=(a[i]==b[j]);
		return p;
	}
	ans[x]=1;
	int q1=a[l],q2=a[l+1];
	a[r+1]=(q1^q2);
	int d=dfs(x+1,l+2,r+1); 
	a[l]=q1;a[l+1]=q2;
	if(d)return d;
	ans[x]=2;
	q1=a[r],q2=a[r-1];
	a[l-1]=(q1^q2);
	d=dfs(x+1,l-1,r-2);
	a[r]=q1;a[r-1]=q2;
	return d;
}
signed main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin>>C>>T;
	while(T--){
		cin>>n>>m;
		for(int i=n+1;i<=n*2;i++)cin>>a[i];
			for(int j=1;j<=m;j++)cin>>b[j];
		int d=dfs(1,n+1,n*2);
			 if(d){cout<<"Yes\n";
			 	for(int i=1;i<=n-m;i++)cout<<ans[i]<<" ";
				 cout<<"\n";
			 }else cout<<"No\n";
	}
} 
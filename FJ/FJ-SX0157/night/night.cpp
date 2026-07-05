#include<bits/stdc++.h>
using namespace std;
#define int long long
int C,t,n,m,a[255],b[255],c[255],d[10000],ans[255],fl;
void dfs(int x){
	if(x>n-m){
		int l=1000,r=1000+n-1;
		for(int i=1000;i<1000+n;i++) d[i]=a[i-999];
		for(int i=1;i<=n-m;i++){
			if(c[i]==2) d[--l]=d[r]^d[r-1],r-=2;
			else d[++r]=d[l]^d[l+1],l+=2;
		}
		int f=1;
		for(int i=l;i<=r;i++){
			if(d[i]!=b[i-l+1]) f=0;
		}
		if(f){
			for(int i=1;i<=n-m;i++)
				ans[i]=c[i];
			fl=1;
		}
		return;
	}
	c[x]=1;
	dfs(x+1);
	c[x]=2;
	dfs(x+1);
}
signed main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin>>C>>t;
	while(t--){
		cin>>n>>m;
		fl=0;
		for(int i=1;i<=n;i++) cin>>a[i];
		for(int i=1;i<=m;i++) cin>>b[i];
		if(m==1){
			int sum=0;
			for(int i=1;i<=n;i++)
				sum^=a[i];
			if(sum==b[1]){
				cout<<"Yes\n";
				for(int i=1;i<=n-m;i++) cout<<1<<' ';
				cout<<endl;
			}
			else cout<<"No\n";
			continue;
		}
		dfs(1);
		if(!fl){
			cout<<"No\n";
			continue;
		}
		cout<<"Yes\n";
		for(int i=1;i<=n-m;i++)
			cout<<ans[i]<<' ';
		cout<<endl;
	}
}
/*
rp++
every try is meaningful
*/

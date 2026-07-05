# include<bits/stdc++.h>
using namespace std;
int T,a[100001],b[100001],n,m,SU,bz,ot[100001],l,r,c;
void dfs(int st){
	if(r-l+1==m){
		for(int i = l;i<=r;i++)if(a[i]!=b[i-l+1])return;
		bz=0;
		cout<<"Yes\n";
		for(int i = 1;i<=n-m;i++)cout<<ot[i]<<" ";
		cout<<"\n";
		return;
	}
	if(!bz)return;
	int s=a[l],t=a[l+1];
	a[++r]=s^t,l+=2,ot[st]=1;
	dfs(st+1);
	l-=2,r--,a[l]=s,a[l+1]=t;
	if(!bz)return;
	s=a[r-1],t=a[r];
	a[--l]=s^t,r-=2,ot[st]=2;
	dfs(st+1);
	l++,r+=2;
	a[r-1]=s,a[r]=t;
}
signed main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin>>c>>T;
	while(T--){
		cin>>n>>m,SU=0,l=n+1,r=n+n;
		for(int i = n+1;i<=n+n;i++)cin>>a[i],SU^=a[i];
		for(int i = 1;i<=m;i++)cin>>b[i],SU^=b[i];
		if(SU){cout<<"No\n";continue;}
		bz=1;
		dfs(1);
		if(bz)cout<<"No\n";
	}
}

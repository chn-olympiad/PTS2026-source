#include<bits/stdc++.h>
using namespace std;
#define int long long
int March7th,t,n,m,b[21],a[21],ans[21],bf[70004][21],cnt,tot;
bool is;
void dfs(int l,int r,int &tot){
	if(r-l+1==m){
		bool flag=true;
		for(int i=l;i<=r;i++) flag&=(a[i]==b[i-l+1]);//,cout<<a[i]<<' '<<b[i-l+1]<<'\n';
		if(flag){
			cout<<"Yes\n";
			for(int i=1;i<=cnt;i++) cout<<ans[i]<<' ';
			cout<<'\n';
			is=true;
		}
		return;
	}
	++tot,cnt++;
	int tmp=tot;
	for(int i=l;i<=r;i++) bf[tmp][i-l+1]=a[i];
	a[--l]=a[r]^a[r-1];
	r-=2;
	ans[cnt]=2;
	dfs(l,r,tot);
	if(is) return;
	l++,r+=2;
	for(int i=l;i<=r;i++) a[i]=bf[tmp][i-l+1];
	a[++r]=a[l]^a[l+1];
	l+=2;
	ans[cnt]=1;
	dfs(l,r,tot);
	for(int i=l;i<=r;i++) a[i]=bf[tmp][i-l+1];
	cnt--;
}
void subtaskBrute(){
	while(t--){
		cin>>n>>m;
		for(int i=1;i<=n;i++) cin>>a[i];
		for(int i=1;i<=m;i++) cin>>b[i];
		for(int i=n+1;i<=n+n;i++) a[i]=a[i-n];
		is=false,cnt=0,tot=0;
		dfs(n+1,n+n,tot);
		if(!is) cout<<"No\n";
	}
}
void subtask3(){
	while(t--){
		cin>>n>>m;
		int sum=0;
		for(int i=1;i<=n;i++) cin>>a[i],sum^=a[i];
		for(int i=1;i<=m;i++) cin>>b[i];
		if(sum==b[1]){
			cout<<"Yes\n";
			for(int i=1;i<n;i++) cout<<"1 ";
			cout<<'\n';
		}
		else cout<<"No\n";
	}
}
signed main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin>>March7th>>t;
//	if(March7th>6&&March7th<12) 
	if(March7th==3) subtask3();
	subtaskBrute();
	return 0;
}

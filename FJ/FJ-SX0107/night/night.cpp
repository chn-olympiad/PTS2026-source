#include <bits/stdc++.h>
using namespace std;
int c,t,n,m,fn,ln;
int a[1000],b[1000];
int ans[1005];
int pd=0;
void dfs(int wz){
	if(pd==1)return ;
	if(wz==m){
		for(int i=fn,j=1;i<=ln;i++,j++)if(a[i]!=b[j]){
				return ;
				}
		pd=1;
		return ;
	}
	ans[0]++;
	ans[ans[0]]=1;
	int c1=a[fn],c2=a[fn+1];
	fn+=2,ln++;
	a[ln]=(a[fn]^a[fn+1]);
	dfs(wz-1);
	a[ln]=0;
	if(pd==1)return ;
	fn-=2,ln--;
	a[fn]=c1,a[fn+1]=c2;
	c1=a[ln-1],c2=a[ln];
	fn--,ln-=2;
	a[fn]=(c1^c2);
	ans[ans[0]]=2;
	dfs(wz-1);
	if(pd==1)return ;
	fn++,ln+=2;
	a[ln-1]=c1,a[ln]=c2;
	return ;
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin>>c>>t;
	while(t--){
		pd=ans[0]=0;
		cin>>n>>m;
		fn=300,ln=300+n-1;
		for(int i=1;i<=999;i++)a[i]=0;
		for(int i=fn;i<=ln;i++)cin>>a[i];
		for(int i=1;i<=m;i++)cin>>b[i];
		dfs(n);
		if(pd==1){
			cout<<"Yes\n";
			for(int i=1;i<=n-m;i++)cout<<ans[i]<<" ";
		}
		else cout<<"No";
		cout<<'\n';
	}
	return 0;
}
/*
0 1
3 2
3 4 2
6 3
*/

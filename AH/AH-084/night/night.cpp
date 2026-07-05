#include<bits/stdc++.h>
using namespace std;
int a[100001],b[100001],ans[100001],n,m,fl;
int f(int l,int r){
	for(int i=l,j=250;j<m+250;j++,i++){
		if(a[i]!=b[j]) return 0;
	}
	return 1;
}
void dfs(int step,int a[],int l,int r){
	if(fl) return ;
	if(n-step+1==m){
		if(f(l,r)){
			cout<<"Yes\n";
			for(int i=1;i<step;i++) cout<<ans[i]<<" ";
			cout<<"\n";
			fl=1;
		}
		return ;
	}
	ans[step]=1;
	a[r+1]=a[l]^a[l+1];
	dfs(step+1,a,l+2,r+1);
	ans[step]=2;
	a[l-1]=a[r]^a[r-1];
	dfs(step+1,a,l-1,r-2);
	a[l-1]=0;
	return ;
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int c,t;
	cin>>c>>t;
	while(t--){
		fl=0;
		int flag=1;
		cin>>n>>m;
		for(int i=250;i<n+250;i++) cin>>a[i];
		for(int i=250;i<m+250;i++) cin>>b[i];
		if(n==m){
			for(int i=250;i<=n+250;i++){
				if(a[i]!=b[i]){
					flag=0;
					break;
				}
			}
		}else flag=0;
		if(flag){
			cout<<"Yes\n\n";
			continue;
		}
		dfs(1,a,250,n+249);
		if(!fl) cout<<"No\n";
	}
	return 0;
}

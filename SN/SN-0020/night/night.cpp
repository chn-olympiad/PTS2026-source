#include <bits/stdc++.h>
#define int long long 
using namespace std;
int c,t;
int n,m;
int u[25],b[25];
int a[105];
int jl[105];
int ans[105];
int zflag=1;
void dfs(int c,int l,int r){
	if(zflag==1){
		return ;
	}
	if(c==n-m+1){
//		for(int i=l;i<=r;i++){
//			cout<<a[i]<<" "; 
//		}
//		cout<<'\n';
		int flag=1;
		for(int i=l;i<=r;i++){
//			cout<<a[i]<<" "<<b[i-l+1]<<'\n'; 
			if(a[i]!=b[i-l+1]){
				flag=0;
			}
		}
		if(flag==1){
//			cout<<"fucking"<<'\n';
			zflag=1;
			for(int i=1;i<=c-1;i++){
				ans[i]=jl[i];
			}
		}
//		cout<<zflag<<'\n';
		return ;
	}
	jl[c]=1;
	int l1=a[l],l2=a[l+1];
	a[r+1]=a[l]^a[l+1];
	dfs(c+1,l+2,r+1);
	a[l]=l1,a[l+1]=l2,a[r+1]=0;
	int r1=a[r],r2=a[r-1];
	jl[c]=2;
	a[l-1]=a[r]^a[r-1];
	dfs(c+1,l-1,r-2);
	a[r]=r1,a[r-1]=r2,a[l-1]=0;
}
signed main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	cin>>c>>t;
	while(t--){
		cin>>n;
		cin>>m;
		for(int i=1;i<=n;i++){
			cin>>u[i];
		} 
		for(int i=1;i<=m;i++){
			cin>>b[i];
		}
		if(m==1){
//			cout<<"yx:"<<'\n';
			int kans=0;
			for(int i=1;i<=n;i++){
				kans^=u[i];
			}
			if(kans==b[1]){
				cout<<"Yes"<<'\n';
				for(int j=1;j<=n-1;j++){
					cout<<1<<" ";
				}
				cout<<'\n';
			}
			else{
				cout<<"No"<<'\n';
			}
			continue;
		}
		for(int i=0;i<104;i++){
			a[i]=0;
		}
		for(int i=40;i<=40+n-1;i++){
			a[i]=u[i-40+1];
		}
		zflag=0;
//		cout<<"begining:"<<'\n';
		dfs(1,40,40+n-1);
//		cout<<"ending:"<<'\n';
		if(zflag==1){
			cout<<"Yes"<<'\n';
			for(int i=1;i<=n-m;i++){
				cout<<ans[i]<<" ";
			}
			cout<<'\n';
		}
		else{
			cout<<"No"<<'\n';
		}
	}
	return 0;
}
/*
0 5
2 2
1 2
1 2
3 2
3 4 2
6 3
5 3
2 3 4 5 6
6 1 1
6 1
1 2 3 4 5 6
0
7 2
3 3 5 6 1 2 8
11 3
*/ 

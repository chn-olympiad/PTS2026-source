#include<bits/stdc++.h>
using namespace std;
const int N=510;
int as=1,l,r;
int n,m;
int a[N],b[N],nm[N];
void dfs(int step);
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int c,t;
	cin>>c>>t;
	while(t--){
		as=0;
		int tans=0;
		cin>>n>>m;
		l=100,r=n+100-1;
		for(int i=100;i<=n+100-1;i++){
			cin>>a[i];
			tans^=a[i];
		}
		for(int i=1;i<=m;i++) cin>>b[i];
		if(m==1){
//			cout<<tans<<"***";
			if(b[1]!=tans) cout<<"No\n";
			else{
				cout<<"Yes\n";
				for(int i=1;i<=n-m;i++) cout<<1<<" ";
				cout<<"\n";
				continue; 
			}
		}
		dfs(0);
		if(!as) cout<<"No";
		cout<<"\n";
	}
	return 0;
}
void dfs(int step){
//	cout<<step<<"***";
	if(as) return;
	if(r-l+1==m||step==n-m){
		int flg=1;
		for(int i=l;i<=r;i++){
			if(a[i]!=b[i-l+1]) flg=0;
		}
		if(flg){
			cout<<"Yes\n";
			for(int i=0;i<n-m;i++) cout<<nm[i]<<" ";
			as=1;
			return;
		}
		return;
	}
	int l1=l,r1=r,t1=a[l],t2=a[l+1];
	a[++r]=t1^t2;
	a[l]=a[l+1]=0;
	l+=2;
	nm[step]=1;
	dfs(step+1);
	l=l1,r=r1,a[l]=t1,a[l+1]=t2,a[r+1]=0;
	
	l1=l,r1=r,t1=a[r],t2=a[r-1];
	a[--l]=t1^t2;
	a[r-1]=a[r]=0;
	r-=2;
	nm[step]=2;
	dfs(step+1);
	r=r1,l=l1,a[r-1]=t2,a[r]=t1,a[l-1]=0;
}
//0 5
//2 2
//1 2
//1 2
//3 2
//3 4 2
//6 3
//5 3
//2 3 4 5 6
//6 1 1
//6 1
//1 2 3 4 5 6
//0
//7 2
//3 3 5 6 1 2 8
//11 3


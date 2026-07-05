#include <bits/stdc++.h>
#define ll long long
using namespace std;
const int N=3e2+10;
int n,m,a[N],b[N],t[N],d[N],f;
inline void dfs(int x){
	if(f)return;
	if(x==n-m+1){
		for(int i=1;i<=m;i++)if(t[i]!=b[i])return;
		f=1;
		return;
	}
	if(f)return;
	int tmp[N];
	for(int i=1;i<=n-x+1;i++)tmp[i]=t[i];
	int ret=t[1]^t[2];
	for(int i=1;i<=n-x-1;i++)t[i]=t[i+2];
	t[n-x]=ret;
	d[x]=1;
//	cout<<x<<" 1\n";
//	for(int i=1;i<=n-x;i++)cout<<t[i]<<" ";
//	cout<<"\n";
	dfs(x+1);
	if(f)return;
	for(int i=1;i<=n-x+1;i++)t[i]=tmp[i];
	ret=t[n-x]^t[n-x+1];
	for(int i=n-x;i>1;i--)t[i]=t[i-1];
	t[1]=ret;
	d[x]=2;
//	cout<<x<<" 2\n";
//	for(int i=1;i<=n-x;i++)cout<<t[i]<<" ";
//	cout<<"\n";
	dfs(x+1);
	if(f)return;
}
inline void solve(){
	cin>>n>>m;
	for(int i=1;i<=n;i++)cin>>a[i],t[i]=a[i];
	for(int i=1;i<=m;i++)cin>>b[i];
	if(m==1){
		int res=a[1];
		for(int i=2;i<=n;i++)res^=a[i];
		if(res!=b[1])cout<<"No\n";
		else{
			cout<<"Yes\n";
			for(int i=1;i<=n-m;i++)cout<<"1 ";
			cout<<"\n";
		}
		return;
	}
	f=0;
	dfs(1);
	if(!f)cout<<"No\n";
	else{
		cout<<"Yes\n";
		for(int i=1;i<=n-m;i++)cout<<d[i]<<" ";
		cout<<"\n";
	}
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
	int id,T;cin>>id>>T;
	while(T--)solve();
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


0 1
6 1
1 2 3 4 5 6
0
*/

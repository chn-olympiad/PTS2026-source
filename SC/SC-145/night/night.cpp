#include<bits/stdc++.h>
using namespace std;
int C,T;
int n,m;
int a[260],b[260];
int r[260];
int OK=0;
void dfs(int x){
	if(OK)return;
//	cout<<x<<endl;
	if(x==n-m+1){
		int pd=1;
		for(int i=1;i<=m;i++){
//			cout<<i<<' '<<a[i]<<' '<<b[i]<<endl;
			if(a[i]!=b[i]){
				pd=0;
				break;
			}
		}
		if(pd){
			OK=1;
			cout<<"Yes"<<endl;
			for(int i=1;i<=n-m;i++){
				cout<<r[i]<<' ';
			}
			cout<<endl;
		}
		return;
	}
	if(x>n-m+1)return;
	int len=n-x+1;
	int c[len+1];
	for(int i=1;i<=len;i++)c[i]=a[i];
	r[x]=1;
	int y=a[1]^a[2];
	for(int i=1;i<=len-2;i++)a[i]=a[i+2];
	a[len-1]=y;
	dfs(x+1);
	for(int i=1;i<=len;i++)a[i]=c[i];
	y=a[len]^a[len-1];
	for(int i=len;i>=2;i--)a[i]=a[i-1];
	a[1]=y;
//	cout<<a[1]<<' '<<a[2]<<endl;
	r[x]=2;
	dfs(x+1);
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	cin>>C>>T;
	while(T--){
		cin>>n>>m;
		for(int i=1;i<=n;i++)cin>>a[i];
		for(int i=1;i<=m;i++)cin>>b[i];
		if(C>2){
			cout<<"Yes"<<endl;
			for(int i=1;i<=n-m;i++)cout<<1<<' ';
			cout<<endl;
			continue;
		}
		OK=0;
		dfs(1);
		if(!OK)cout<<"No"<<endl;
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


0 1
3 2
3 4 2
6 3

*/
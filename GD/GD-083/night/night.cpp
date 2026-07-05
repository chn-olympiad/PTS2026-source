#include<bits/stdc++.h>
using namespace std;
const int N=255;
int a[N],b[N];
void solve(){
	int n,m,s=0;cin>>n>>m;
	for(int i=1;i<=n;i++)cin>>a[i],s^=a[i];
	for(int i=1;i<=m;i++)cin>>b[i];
	if(m==1){
		if(s==b[1]){
			cout<<"Yes\n";
			for(int i=1;i<=n-m;i++)
				cout<<1<<' ';
			cout<<'\n';
		}else cout<<"No\n";
		return;
	}
} 
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int c,t;cin>>c>>t;
	while(t--)solve();
	return 0;
}
/*
0 1
6 1
1 2 3 4 5 6
7
*/

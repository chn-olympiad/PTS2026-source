#include<bits/stdc++.h>
using namespace std;
const int N=255;
int n,m,a[N],b[N];
void solve(){
	cin>>n>>m;
	for(int i=1;i<=n;i++)
		cin>>a[i];
	for(int i=1;i<=m;i++)
		cin>>b[i];
	if(m==1){
		int tmp=0;
		for(int i=1;i<=n;i++)
			tmp^=a[i];
		if(tmp!=b[1])
			cout<<"No\n";
		else{
			cout<<"Yes\n";
			while(n>m)
				cout<<"1 ",n--;
			cout<<"\n";
		}
		return;
	}
	else
		cout<<"No\n";
	return;
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(0);
	int C,T;cin>>C>>T;
	while(T--)
		solve();
	return 0;
}

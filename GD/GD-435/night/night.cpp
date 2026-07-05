#include<bits/stdc++.h>
#define rep(i,j,k) for(int i=(j);i<=(k);++i)
#define dwn(i,j,k) for(int i=(j);i>=(k);--i)
using namespace std;
const int N=1e5+5;
int a[N],b[N];
void solve(){
	int n,m,sum=0;cin>>n>>m;
	rep(i,1,n)cin>>a[i],sum^=a[i];
	rep(i,1,m)cin>>b[i],sum^=b[i];
	if(!sum)return cout<<"No\n",void();
	cout<<"Yes\n";
	rep(i,1,n-m)cout<<1<<' ';
	cout<<'\n';
}
int main(){
	freopen("night.in","r",stdin),freopen("night.out","w",stdout);
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	int c,T;cin>>c>>T;
	while(T--)solve();
	return 0;
}
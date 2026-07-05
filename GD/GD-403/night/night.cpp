#include<bits/stdc++.h>
#define int long long
#define pr pair<int,int>
#define fi first
#define se second
#define endl '\n'
using namespace std;
const int N=1125;
int c,t,n,m;
deque<int>a,b;
inline bool check(int S){
	deque<int>c(a);
	for(int i=0;i<n-m;i++){
		if(!(S&(1ll<<i))){
			int x=c.front();
			c.pop_front();
			int y=c.front();
			c.pop_front();
			c.push_back(x^y);
		}else{
			int x=c.back();
			c.pop_back();
			int y=c.back();
			c.pop_back();
			c.push_front(x^y);
		}
	}
	return c==b;
}
inline void solve(){
	a.clear();
	b.clear();
	cin>>n>>m;
	for(int i=1;i<=n;i++){
		int x;
		cin>>x;
		a.push_back(x);
	}
	for(int i=1;i<=m;i++){
		int x;
		cin>>x;
		b.push_back(x);
	}
	for(int i=0;i<(1ll<<n-m);i++){
		if(check(i)){
			cout<<"Yes\n";
			for(int j=0;j<(n-m);j++)cout<<(((i>>j)&1)+1)<<' ';
			cout<<'\n';
			return;
		}
	}
	cout<<"No\n";
}
signed main(){
#ifndef XYZ
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
#endif
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	cin>>c>>t;
	while(t--)solve();
	return 0;
}



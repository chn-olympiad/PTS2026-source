#include<bits/stdc++.h>
#define pb push_back
#define eb emplace_back
#define pii pair<int,int>
#define rep(i,a,b) for(int i=(a);i<=(b);i++)
#define Rep(i,a,b) for(int i=(a);i>=(b);i--)
using namespace std;
const int N=2e5+10;

int n,m;
int a[N],b[N];
namespace Baoli {
	deque<int> d;
	int op[N];
	inline bool check() {
		d.clear();
		rep(i,1,n) d.pb(a[i]);
		rep(i,0,n-m-1) {
			if (!op[i]) {
				int x=d.front();d.pop_front();
				int y=d.front();d.pop_front();
				d.push_back(x^y);
			} else {
				int x=d.back();d.pop_back();
				int y=d.back();d.pop_back();
				d.push_front(x^y);
			}
		} 
		int it=1,can=1;
		while (it<=m) {
			can&=(b[it]==d.front());
			d.pop_front(),it++;
		}
		return can;
	}
	void solve() {
		int k=n-m;
		rep(S,0,(1<<k)-1) {
			rep(i,0,k-1) op[i]=((S>>i)&1);
			if (check()) {
				cout<<"Yes"<<endl;
				rep(i,0,k-1) cout<<(op[i]+1)<<" ";
				cout<<endl;
				return ;
			}
		}
		cout<<"No"<<endl;
		return ;
	}
}
void solve() {
	cin>>n>>m;
	rep(i,1,n) cin>>a[i];
	rep(i,1,m) cin>>b[i];
	if (n==m) {
		bool can=1;
		rep(i,1,n) can&=(a[i]==b[i]);
		if (can) cout<<"Yes"<<endl<<endl;
		else cout<<"No"<<endl;
		return ;
	}
	if (n<=16) {
		Baoli::solve();
		return ;
	}
	int k=n-m;
	if (k*2<n) {
		
		return ;
	}
	return ;
}
signed main() {
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	int c,_;cin>>c>>_;
	while (_--) solve();
	return (0-0);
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
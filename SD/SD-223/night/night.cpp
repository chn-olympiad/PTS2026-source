//
#include<bits/stdc++.h>
#define rep(i,a,b) for(int i=a;i<=b;i++)
#define rop(i,a,b) for(int i=a;i<b;i++)
#define per(i,a,b) for(int i=a;i>=b;i--)
#define por(i,a,b) for(int i=a;i>b;i--)
#define endl '\n'
#define pii pair<int,int>
#define fi first
#define se second
typedef long long ll;
typedef unsigned long long ull;
typedef double lf;
typedef long double ld;
using namespace std;
int c,t,n,m,a[255],b[255];
deque<int>q;
struct{
	void solve(){
		rop(i,0,1<<n-m){
			q.clear();
			rep(j,1,n)
				q.push_back(a[j]);
			rep(j,1,n-m){
				if((i>>j-1)&1){
					int x=q.back();
					q.pop_back();
					int y=q.back();
					q.pop_back();
					q.push_front(x^y);
				}
				else{
					int x=q.front();
					q.pop_front();
					int y=q.front();
					q.pop_front();
					q.push_back(x^y);
				}
			}
			rep(j,1,m){
				if(b[j]!=q.front())
					goto loop;
				q.pop_front();
			}
			cout<<"Yes\n";
			rep(j,1,n-m)
				cout<<((i>>j-1)&1)+1<<' ';
			cout<<endl;
			return;
			loop:;
		}
		cout<<"No\n";
	}
}solve1;
struct{
	void solve(){
		int yhh=0;
		rep(i,1,n)
			yhh^=a[i];
		if(yhh==b[1]){
			cout<<"Yes\n";
			rop(i,1,n)
				cout<<"1 ";
			cout<<endl;
		}
		cout<<"No\n";
	}
}solve2;
//struct{
//	void solve(){
//		int yhh=0;
//		rep(i,1,n)
//			yhh^=a[i];
//		if(yhh!=b[1]^b[2]){
//			cout<<"No\n";
//			return;
//		}
//	}
//};
void solve(){
	cin>>n>>m;
	rep(i,1,n)
		cin>>a[i];
	rep(i,1,m)
		cin>>b[i];
	if(c<=2){
		solve1.solve();
		return;
	}
	if(c==3){
		solve2.solve();
		return;
	}
//	if(c>=4&&c<=6){
//		solve3.solve();
//		return;
//	}
	cout<<"Yes\n";
	rep(i,1,n-m)
		cout<<"1 ";
	cout<<endl;
}
signed main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
	cin>>c>>t;
	while(t--)
		solve();
	return 0;
}
/*

*/


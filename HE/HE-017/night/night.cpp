#include<bits/stdc++.h>//ok
#define int long long
#define rep(i,l,r,x) for(int i=(l);i<=(r);i+=(x))
#define per(i,r,l,x) for(int i=(r);i>=(l);i-=(x))
using namespace std;
const int N=1e5+5;
int c,T,n,m;
int a[N],b[N];
bool chk(int sub){
	deque<int> d; 
	rep(i,1,n,1)d.push_back(a[i]);
	rep(i,1,n-m,1){
		if(!(sub&(1ll<<i-1))){
			int x=d.front();
			d.pop_front();
			int y=d.front();
			d.pop_front();
			d.push_back(x^y);
		}else{
			int x=d.back();
			d.pop_back();
			int y=d.back();
			d.pop_back();
			d.push_front(x^y);
		}
	}
	rep(i,1,m,1){
		if(b[i]!=d.front())return 0;
		d.pop_front();
	}
	return 1;
}
signed main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cin>>c>>T;
	while(T--){
		cin>>n>>m;
		rep(i,1,n,1)cin>>a[i];
		rep(i,1,m,1)cin>>b[i];
		if(n<=16&&m<=16){
			int maxn=(1ll<<n-m)-1,sub=0;
			bool f=0;
			rep(i,0,maxn,1){
				if(chk(i)){
					f=1,sub=i;
					break;
				}
			}
			if(f){
				cout<<"Yes\n";
				rep(i,1,n-m,1){
					if(!(sub&(1ll<<i-1)))cout<<1<<' ';
					else cout<<2<<' ';
				}
				cout<<'\n';
			}else{
				cout<<"No\n";
			}
			continue;
		}
		if(m==1){
			int tmp=0;
			rep(i,1,n,1)tmp^=a[i];
			if(tmp==b[1]){
				cout<<"Yes\n";
				rep(i,1,n-m,1)cout<<1<<' ';
				cout<<'\n';
			}else{
				cout<<"No\n";
			}
			continue;
		}
		int x=0,y=0;
		rep(i,1,n,1)x^=a[i];
		rep(i,1,m,1)y^=b[i];
		if(x==y){
			cout<<"Yes\n";
			rep(i,1,n-m,1)cout<<1<<' ';
			cout<<'\n';
		}else{
			cout<<"No\n";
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

Yes

Yes
2
Yes
1 1
No
Yes
2 1 2 1 1

0 1
2 1
2 2
0

Yes
1
*/

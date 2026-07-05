#include<bits/stdc++.h>
#define ll long long
#define rep(i,l,r) for(int i=(l);i<=(r);++i)
#define dep(i,r,l) for(int i=(r);i>=(l);--i)
#define pii piar<int,int>
using namespace std;
const int N=250+5;

int n,m;
int a[N],b[N];

void solve(){
	cin>>n>>m;
	rep(i,1,n) cin>>a[i];
	rep(i,1,m) cin>>b[i];
	if(n==m){
		rep(i,1,n) if(a[i]!=b[i]){cout<<"No\n";}
		cout<<"Yes\n\n";
		return ;
	}
	if(m==1){
		int res=0;
		rep(i,1,n) res+=a[i];
		if(res==b[1]){
			cout<<"Yes\n";
			rep(i,1,n-m) cout<<"1 ";
			cout<<'\n';
		}else cout<<"No\n";
		return ;
	}
	rep(k,0,(1<<(n-m))-1){
		deque<int> dq;
		rep(i,1,n) dq.push_back(a[i]);
		rep(j,0,n-m-1){
			if(k&(1<<j)){
				int x=dq.back();dq.pop_back();
				int y=dq.back();dq.pop_back();
				dq.push_front(x^y);
			}else{
				int x=dq.front();dq.pop_front();
				int y=dq.front();dq.pop_front();
				dq.push_back(x^y);
			}
		}
		bool match=1;
		rep(i,1,m) if(dq[i-1]!=b[i]){match=0;break;}
		if (match){
			cout<<"Yes\n";
			rep(j,0,n-m-1) cout<<((k>>j)&1)+1<<' ';
			cout<<'\n';return ;
		}
	}
	cout<<"No\n";
}

signed main(){
	std::ios::sync_with_stdio(false),cin.tie(0);
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int c,T;cin>>c>>T;
	while(T--) solve();
	return 0;
}
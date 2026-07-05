#include <bits/stdc++.h>
using namespace std;

using ui = unsigned;
using ll = long long;
using ull = unsigned long long;
using ld = long double;
#define rep(i,l,r) for(int i=(l);i<=(r);++i)
#define per(i,l,r) for(int i=(l);i>=(r);--i)
#define repn(i,n) for(int i=0;i<(n);++i)
#define sizc(x) ((int)(x).size())
#define allc(x) (x).begin(),(x).end()
#define fir first
#define sec second

bool Mst;

constexpr int N = 255;

int n,m;
int a[N],b[N],c[N*3];
int tc;
void solve(){
	cin>>n>>m;
	rep(i,1,n)cin>>a[i];
	rep(i,1,m)cin>>b[i];
	int xa=0,xb=0;rep(i,1,n)xa^=a[i];rep(i,1,m)xb^=b[i];
	if(xa!=xb)return cout<<"No\n",void();
	if(m==1){
		cout<<"Yes\n";
		rep(i,1,n-1)cout<<"1 ";
		cout<<'\n';
		return;
	}
	repn(S,1<<n-m){
		rep(i,1,n)c[i+n]=a[i];
		int l=n+1,r=n+n;
		repn(i,n-m){
			if(S>>i&1){
				int v=c[l]^c[l+1];l+=2;
				c[++r]=v;
			}
			else{
				int v=c[r]^c[r-1];r-=2;
				c[--l]=v;
			}
		}
		bool ok=1;rep(i,1,m)ok&=b[i]==c[l+i-1];
		if(ok){
			cout<<"Yes\n";
			repn(i,n-m)if(S>>i&1)cout<<"1 ";else cout<<"2 ";
			cout<<'\n';return;
		}
	}
	cout<<"No\n";
}

bool Med;
signed main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);

	int T;cin>>tc>>T;
	while(T--)solve();
}
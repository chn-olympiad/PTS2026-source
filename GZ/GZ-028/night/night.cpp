#include <bits/stdc++.h>

using namespace std;

#define x first
#define y second
#define mp make_pair
#define pb emplace_back
#define upb upper_bound
#define lowb lower_bound
#define siz(x) (int)x.size()
#define gmx(a,b) (a=max(a,b))
#define gmn(a,b) (a=min(a,b))
#define all(x) x.begin(),x.end()
#define ppcnt(x) __builtin_popcount(x)
#define rep(i,a,b) for(int i=(a);i<=(b);i++)
#define per(i,a,b) for(int i=(a);i>=(b);i--)

/*
那反正，如今最重要的事情是
正推/倒推，刻画他的形状，我先猜是树？
我倒推的话，每次可以选最边上的一个，把他放到另一边成两个
1. 每个点覆盖的范围是两侧各一个区间，符合直觉
2. 我猜测，最多有一个点可以在两边都选一个区间，并且这个区间一定在最外面
3. 除此之外，是否所有东西都可以达到呢，感觉并不是，应该至少和区间的奇偶性有关。
*/

typedef long long LL;
typedef pair<int,int> PII;
typedef unsigned long long ull;
typedef vector<int> VI;
typedef set<int>::iterator iter;
const int N=255;

int n,m,sid;
int a[N],b[N],s[N];

namespace sub1 {
	VI ans; int ok=0;
	int F[N],*f=&F[N/2];
	int dfs(int l,int r,int cur) {
		if(r-l+1==m) {
			for(int i=l,j=1;j<=m;i++,j++) if(f[i]!=b[j]) return 0;
			return 1;
		}
		int a=f[r],b=f[r-1];
		f[l-1]=f[r]^f[r-1],ans[cur]=2;
		if(dfs(l-1,r-2,cur+1)) return 1;
		f[r]=a,f[r-1]=b;
		a=f[l],b=f[l+1];
		f[r+1]=f[l]^f[l+1],ans[cur]=1;
		if(dfs(l+2,r+1,cur+1)) return 1;
		f[l]=a,f[l+1]=b;
		return 0;
	}
	void solve() {
		ans.clear(),ans.resize(n-m);
		rep(i,1,n) f[i]=a[i];
		ok=dfs(1,n,0);
		if(!ok) cout<<"No\n";
		else {
			cout<<"Yes\n";
			for(int x:ans) cout<<x<<' ';
			cout<<"\n";
		}
	}
}

int sum(int l,int r) {return s[r]-s[l-1];}
namespace sub2 {
	// (x,y) -> (x-1,y+2)/(x+2,y-1)
	// (x,x+y) -> (x-1,x+y+1)/(x+2,x+y+1)
	int f[N][N];
	int ok=0;
	void init() {
		ok=1,f[1][0]=1;
		rep(s,1,N-2) rep(x,0,s) if(f[x][s-x]) {
			int y=s-x;
			if(x) f[x-1][y+2]=2;
			if(y) f[x+2][y-1]=1;
		}
	}
	void cons(int l1,int r1,int l2,int r2,int op) {
		cout<<"Yes\n";
		while(l1+r1>1) {
			cout<<f[l1][r1]<<' ';
			if(f[l1][r1]==2) r1-=2,l1++;
			else l1-=2,r1++;
		}
		while(l2+r2>1) {
			if(op) cout<<3-f[l2][r2]<<' ';
			else cout<<f[l2][r2]<<' ';
			if(f[l2][r2]==2) r2-=2,l2++;
			else l2-=2,r2++;
		}
		cout<<"\n";
	}
	void solve() {
		if(!ok) init();
		rep(l,0,n) rep(r,0,n-l) if(l+r>0 && l+r<n) {
			if((sum(1,l)^sum(n-r+1,n))==b[1]) {
				if(f[l][r] && f[n-l-r][0]) return cons(l,r,n-l-r,0,1);
				else if(f[r][l] && f[0][n-l-r]) return cons(l,r,0,n-l-r,1);
			} 
			if((sum(1,l)^sum(n-r+1,n))==b[2]) {
				if(f[l][r] && f[0][n-l-r]) return cons(l,r,0,n-l-r,0);
				else if(f[r][l] && f[n-l-r][0]) return cons(l,r,n-l-r,0,0);
			}
		}
		cout<<"No\n";
	}
}

void solve()
{
	cin>>n>>m;
	rep(i,1,n) cin>>a[i],s[i]=s[i-1]^a[i];
	rep(i,1,m) cin>>b[i];
	int sa=0,sb=0;
	rep(i,1,n) sa^=a[i];
	rep(i,1,m) sb^=b[i];
	if(sa!=sb) cout<<"No\n",void();
	if(n<=16) return sub1::solve();
	if(m==1) {
		if(sa!=sb) return cout<<"No\n",void();
		cout<<"Yes\n";
		rep(i,1,n-m) cout<<1<<' ';
		cout<<"\n";
		return ;
	} else if(m==2) {
		sub2::solve();
	}
}

int main()
{
	ios::sync_with_stdio(0),cin.tie(0);
	// freopen("night3.in","r",stdin);
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);

	int T; cin>>sid>>T;
	while(T--) solve();

	cerr<<clock()*1.0/CLOCKS_PER_SEC<<"s\n";
	return 0;
}

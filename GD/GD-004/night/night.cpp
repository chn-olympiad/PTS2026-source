#include <bits/stdc++.h>
using namespace std;

#define fi first
#define se second
#define vi vector<int>
#define pb push_back
#define pii pair<int,int>
#define mkp make_pair
#define rep(i,l,r) for(int i=l;i<=r;++i)
#define per(i,r,l) for(int i=r;i>=l;--i)

bool MemoryST;

const int N = 260;

vi ans, opr;
int TS, fl;
int m, b[N], p[N];
int n, a[N], l, r, f[N][N], g[N][N], s[N];

void dfs() {
	if(fl) return ;
	if(r-l+1==m) {
		int chk=1;
		rep(i,l,r) chk &= (a[i]==b[i-l+1]);
		if (chk) {
			ans=opr, fl=1;
		}
		return ;
	}
	int x=a[l],y=a[l+1];
	a[++r]=(x^y); l += 2; opr.pb(1); dfs(); --r; l -= 2; a[l]=x; a[l+1]=y; opr.pop_back();
	x=a[r],y=a[r-1];
	a[--l]=(x^y); r -= 2; opr.pb(2); dfs(); ++l; r += 2; a[r]=x; a[r-1]=y; opr.pop_back(); 
}

void solve1() {
	fl=0; opr.clear(); ans.clear();
	l=n+1; r=l+n-1;
	rep(i,l,r) a[i]=a[i-n];
	dfs();	
	if(fl) {
		cout << "Yes\n";
		for(auto v : ans) cout << v << " "; cout << "\n";
	} else {
		cout << "No\n"; 
	}
}

void solve3() {
	memset(f, 0, sizeof(f));
	a[n+1]=1; b[m+1]=1;
	rep(i,1,n+1) s[i]=(s[i-1]^a[i]);
	int ppp=3;
	while(ppp<m && a[ppp+1]==b[ppp+1]) ++ppp;
	rep(i,3,ppp) f[i][i]=1, g[i][i]=i-1; f[2][2]=1;
	rep(j,4,n+1)
		cout<<(s[j]^s[1]) << " " << j << "\n";
	rep(i,2,m) {
		rep(j,2,n) {
			rep(k,j+4,n+1) if((j-k)%3==1 && b[i+1]==(s[j]^s[k]) && f[i][j]) {
				f[i+1][k]=1; g[i+1][k]=j;
			}
			cout << i << " " << j << " " << f[i][j] << "\n";
		}
	}
	p[1]=1;
	if(!f[m+1][n+1]) {
		cout << "No\n"; return ;
	} 
	int x=m+1,y=n+1;
	while(x>=2&&y>=2) {
		p[x]=y; int z=g[x][y]; x--; y=z;
	}
	int ps1 = m, ps = n;
	ans.clear();
	if (ps >= p[m]+3) ps1--;
	while(ps>=p[m]+3) ans.pb(2), ans.pb(1), ans.pb(2), ps -= 3;
	while(p[ps1]>=p[ps1-1]+3) {
		ans.pb(2); ans.pb(2);
		ps -= 4;
		while(ps >= p[ps1-1]+3) ans.pb(2), ans.pb(1), ans.pb(2), ps -= 3;
		ps1--;
	}
	while(ps1<m) ans.pb(1), ps1++;
	cout << ans.size() << "\n";
	for (auto v : ans) cout << v << " "; cout << "\n";
}

void Mainsolve() {
	cin>>n>>m;
	rep(i,1,n)cin>>a[i];
	rep(i,1,m)cin>>b[i];
	solve1();
//	if (1 <= TS && TS <= 2) solve1();
//	else if (7 <= TS && TS <= 11)
//	solve3();
}

bool MemoryED;
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(false); cin.tie(0); cout.tie(0);
	
	cerr << fixed << setprecision(6) << (&MemoryST-&MemoryED)/1024.0/1024.0 << "\n";
	
	int TS,T=1;cin>>TS>>T;
	while(T--) Mainsolve();
	
	cerr << "\n" << 1e3*clock() / CLOCKS_PER_SEC << "ms\n"; 
}

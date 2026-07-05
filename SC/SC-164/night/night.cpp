#include<bits/stdc++.h>
#define ll long long
#define fi first
#define se second

using namespace std;
const int N=5e2+10;

int n,m,a[N],b[N],c[N];

inline void solve1()
{
	if(n==m)
	{
		int fl=1;
		for(int i=1;i<=n;++i) if(a[i]!=b[i]) fl=0;
		if(!fl) cout<<"No\n";
		else cout<<"Yes\n\n";
		return;
	}
	for(int i=0;i<(1<<(n-m));++i)
	{
		for(int j=1;j<=n;++j) c[j+n]=a[j];
		int l=n+1,r=n+n,fl=1;
		for(int j=1;j<=n-m;++j)
			if(i&(1<<(j-1))) c[++r]=c[l]^c[l+1],l+=2;
			else c[--l]=c[r]^c[r-1],r-=2;
		for(int j=l;j<=r;++j)
			if(c[j]!=b[j-l+1]) fl=0;
		if(fl)
		{
			cout<<"Yes\n";
			for(int j=1;j<=n-m;++j)
				if(i&(1<<(j-1))) cout<<"1 ";
				else cout<<"2 ";
			cout<<"\n"; return;
		}
	}
	cout<<"No\n";
}

inline void solve2()
{
	int nw=0;
	for(int i=1;i<=n;++i) nw^=a[i];
	if(nw!=b[1]) {cout<<"No\n"; return;}
	cout<<"Yes\n";
	for(int i=1;i<n;++i) cout<<"1 ";
	cout<<"\n";
}

inline void solve()
{
	cin>>n>>m;
	for(int i=1;i<=n;++i) cin>>a[i];
	for(int i=1;i<=m;++i) cin>>b[i];
	if(n<=16&&m<=16) solve1();
	else if(m==1) solve2();
}

signed main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin.tie(0)->sync_with_stdio(0);
	int c,t; cin>>c>>t;
	while(t--) solve(); 
	return 0;
}
//也说不定呢。 
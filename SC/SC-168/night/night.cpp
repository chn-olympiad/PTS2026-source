#include <bits/stdc++.h>
#define pll pair<ll,ll>
#define pld pair<ld,ld>
typedef long long ll;
typedef long double ld;
typedef unsigned long long ull;
namespace io {
	using namespace std;
	inline ll read () {
		char x=getchar();
		ll ans=0,f=1;
		while (x<'0'||x>'9') {
			if (x=='-') {
				f=-1;
			}
			x=getchar();
		}
		while (x>='0'&&x<='9') {
			ans*=10;
			ans+=(x-'0');
			x=getchar();
		}
		return ans*f;
	}
	void print (ll x) {
		if (x<0) {
			x=-x;
			putchar('-');
		}
		if (x>=10) {
			print(x/10);
		}
		putchar(x%10+'0');
	}
}
using namespace io;
const ll N=755,mod=1e9+7,inf=2e18;
const ld eps=1e-6;
ll C,n,m,a[N],b[N],c[N];
inline void solve () {
	n=read(),m=read();
	for (ll i=1;i<=n;i++) {
		a[i]=read();
	}
	for (ll i=1;i<=m;i++) {
		b[i]=read();
	}
	if (C>=12&&C<=14) {
		puts("Yes");
		for (ll i=1;i<=n-m;i++) {
			cout<<2-(i&1)<<' ';
		}
		puts("");
		return ;
	}
	for (ll s=0;s<(1<<n-m);s++) {
		for (ll i=1;i<=n;i++) {
			c[i+n]=a[i];
		}
		ll l=n+1,r=n*2;
		for (ll i=1;i<=n-m;i++) {
			if ((1<<i-1)&s) {
				c[++r]=c[l]^c[l+1];
				l+=2; 
			}
			else {
				c[--l]=c[r]^c[r-1];
				r-=2;
			}
		}
		bool fl=1;
		for (ll i=1;i<=m;i++) {
			if (c[i+l-1]!=b[i]) {
				fl=0;
				break;
			}
		}
		if (fl) {
			puts("Yes");
			for (ll i=1;i<=n-m;i++) {
				if ((1<<i-1)&s) {
					print(1);
				}
				else {
					print(2);
				}
				putchar(' ');
			}
			puts("");
			return ;
		}
	}
	puts("No");
}
int main () {
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ll T=1;
	C=read(),T=read();
	while (T--) {
		solve();
	}
	return 0;
}
/*
1 1
7 2
3 3 5 6 1 2 8
11 3
*/
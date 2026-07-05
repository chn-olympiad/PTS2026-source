#include <bits/stdc++.h>
#include "perm.h"
#define pll pair<ll,ll>
#define pld pair<ld,ld>
typedef int ll;
typedef long double ld;
typedef unsigned long long ull;
namespace io {
	using namespace std;
	inline ll read () {
		char x=getchar();
		ll f=1,ans=0;
		while (x<'0'||x>'9') {
			if (x=='-') {
				f=-1;
			}
			x=getchar();
		}
		while (x>='0'&&x<='9') {
			ans*=10;
			ans+=x-'0';
			x=getchar();
		}
		return ans*f;
	}
	void print (ll x) {
		if (x<0) {
			putchar('-');
			x=-x;
		}
		if (x>=10) {
			print(x/10);
		}
		putchar(x%10+'0');
	}
}
using namespace io;
const ll N=3e4+5,mod=1e9+7,inf=2e9;
const ld eps=1e-6;
ll kl[N],cnt;
vector<ll> perm (ll n) {
	vector<ll> ans;
	ans.clear();
	ans.resize(n);
	for (ll i=0;i<n;i++) {
		ans[i]=-1;
	}
	cnt=0;
	ll lt=1,l=0,r=n-1,num=0,sum=0;
	while (l<=r) {
		ll mid=(l+r)>>1;
		ll x=query(l,mid);
		if (x) {
			num=x;
			sum=mid;
			r=mid-1;
		}
		else {
			l=mid+1;
		}
	}
	ans[sum]=0;
	l=sum,r=sum;
	num=1;
	ll pl=1;
	bool fl=0;
	while (lt<n) {
		if (num>lt) {
			for (ll i=l;i<=r;i++) {
				if (ans[i]==-1) {
					ans[i]=lt;
					break;
				}
			}
			lt++;
			continue;
		}
		if (pl>lt) {
			if (fl) {
				ll L=0,R=l-1,ql=0;
				while (L<=R) {
					ll mid=(L+R)>>1;
					ll x=query(mid,r);
					if (x>lt) {
						num=x;
						ql=mid;
						L=mid+1;
					}
					else {
						R=mid-1;
					}
				}
				ans[ql]=lt;
				l=ql;
			}
			else {
				ll L=r+1,R=n-1,ql=0;
				while (L<=R) {
					ll mid=(L+R)>>1;
					ll x=query(l,mid);
					if (x>lt) {
						num=x;
						ql=mid;
						R=mid-1;
					}
					else {
						L=mid+1;
					}
				}
				ans[ql]=lt;
				r=ql;
			}
			lt++;
			continue;
		}
		if (!fl) {
			pl=query(0,r);
		}
		if (pl>lt) {
			fl=1;
			ll L=0,R=l-1,ql=0;
			while (L<=R) {
				ll mid=(L+R)>>1;
				ll x=query(mid,r);
				if (x>lt) {
					num=x;
					ql=mid;
					L=mid+1;
				}
				else {
					R=mid-1;
				}
			}
			ans[ql]=lt;
			l=ql;
		}
		else {
			fl=0;
			ll L=r+1,R=n-1,ql=0;
			while (L<=R) {
				ll mid=(L+R)>>1;
				ll x=query(l,mid);
				if (x>lt) {
					num=x;
					ql=mid;
					R=mid-1;
				}
				else {
					L=mid+1;
				}
			}
			ans[ql]=lt;
			r=ql;
		}
		lt++;
	}
	return ans;
}
void init (ll c,ll t) {
	return ;
}
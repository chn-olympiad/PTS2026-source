#include<bits/stdc++.h>
#define ll long long 
#define endl putchar('\n')
#define ygkg putchar(' ')
const ll mod=998244353;
const ll inf=1e16;
namespace io
{
	template<typename L>
	void in(L &x)
	{
		x=0;bool p=0;char ch=getchar();
		while(!isdigit(ch)) p=ch=='-',ch=getchar();
		do{x=(x<<3)+(x<<1)+(ch^48),ch=getchar();}while(isdigit(ch));
		if(p) x=-x;
	}
	template<typename L>
	void _out(L x){if(x) _out(x/10),putchar((x%10)^48);}
	template<typename L>
	void out(L x){_out(x>0?x:(x?(putchar('-'),-x):(putchar('0'),0))),ygkg;}
}
using namespace io;
using namespace std;
ll n,m;
ll a[515],b[515];
ll cid,T;
int main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	in(cid),in(T);
	while(T--)
	{
		in(n),in(m);
		ll xsuma=0,xsumb=0;
		for(ll i=1;i<=n;++i) in(a[i]),a[n+i]=a[i],xsuma^=a[i];
		for(ll i=1;i<=m;++i) in(b[i]),xsumb^=b[i];
		if(xsuma!=xsumb)
		{
			puts("No");
			continue;
		}
		ll p=0;
		for(ll i=1;i<=n;++i)
		{
			ll k=0,sum=1;
			for(ll j=1;j<=n;++j)
			{
				k^=a[i+j-1];
				if(k==b[sum]) k=0,++sum;
			}
			if(sum>=m)
			{
				p=i;
				break;
			}
		}
		if(p)
		{
			puts("Yes");
			for(ll i=1;i<=n-m;++i) out(1);
			endl;
		}
		else puts("No");
	}
	return 0;
}

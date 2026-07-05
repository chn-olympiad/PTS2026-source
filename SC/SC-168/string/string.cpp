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
const ll N=2e2+5,mod=1e9+7,inf=2e18;
const ld eps=1e-6;
ll n,k,cnt,C;
string s,ans;
inline ll ck (string kl) {
	ll num=0;
	for (ll l=0;l<kl.size();l++) {
		for (ll r=l;r<kl.size();r++) {
			if (kl[r]!=s[r-l]) {
				if (kl[r]=='0') {
					num+=(kl.size()-r);
				}
				break;
			}
			if ((r-l+1)>=s.size()) {
				break;
			}
			num++;
		}
	}
	return num;
}
void dfs (string kl,ll lt) {
	if (kl.size()>=cnt) {
		return ;
	}
	ll num=ck(kl);
	if (C<=3&&kl.size()>15) {
		return ;
	}
	if (num==lt) {
		return ;
	}
	if (num==k) {
		ans=kl;
		cnt=kl.size();
	}
	if (num>=k) {
		return ;
	}
	dfs('0'+kl,num);
	dfs('1'+kl,num);
	dfs(kl+'0',num);
	dfs(kl+'1',num);
}
inline void solve () {
	dfs(s,inf);
	if (cnt==inf) {
		puts("Impossible");
	}
	else {
		cout<<ans;
		puts("");
	}
}
inline ll ckl (string kl) {
	ll num=0,lt=0;
	for (ll i=0;i<kl.size();i++) {
		if (i>=s.size()-1) {
			num+=s.size()-1;
		}
		else {
			lt++;
			num+=lt;
		}
	}
	return num;
}
inline ll calc (ll kk) {
	string kl;
	ll len=0;
	while (kk) {
		len++;
		while (ckl(kl+'0')<=kk) {
			kl+='0';
			len++;
		}
		kk-=ckl(kl);
		kl="";
	}
	return len;
}
inline void solve_calc () {
	string kl=s;
	bool fl=1,fll=1;
	while (k) {
		if (!fl) {
			cout<<'1';
		}
		fl=0;
		while (ckl(kl+'0')<=k) {
			if (fll&&calc(k-ckl(kl+'0'))<calc(k-ckl(kl))) {
				fll=0;
				fl=1;
				break;
			}
			kl+='0';
		}
		cout<<kl;
		k-=ckl(kl);
		kl="";
	}
	puts("");
}
int main () {
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ll T=1;
	C=read(),T=read();
	while (T--) {
		n=read(),k=read();
		cin>>s;
		cnt=inf;
		ans="";
		if (ck(s)>k) {
			puts("Impossible");
			continue;
		}
		if (C>=4&&C<=6) {
			solve_calc();
			continue;
		}
		solve();
	}
	return 0;
}
/*That is All*/
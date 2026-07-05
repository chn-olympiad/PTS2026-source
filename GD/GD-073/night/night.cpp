#include <bits/stdc++.h>
#define pb push_back
#define fi first
#define se second
using namespace std; bool MEM;
using ll=long long; using ld=long double;
using pii=pair<int,int>; using pll=pair<ll,ll>;
const int I=1e9;
const ll J=1e18,N=257;
ll type,n,m,a[N],b[N];
namespace solve1 {
	void mian() {
		for (ll s=0;s<1ll<<n-m;s++) {
			deque<ll> q;
			for (ll i=1;i<=n;i++) q.pb(a[i]);
			for (ll i=0;i<n-m;i++) {
				if (s>>i&1^1) {
					ll x=q.front(); q.pop_front(); ll y=q.front(); q.pop_front();
					q.push_back(x^y);
				}
				else {
					ll x=q.back(); q.pop_back(); ll y=q.back(); q.pop_back();
					q.push_front(x^y);
				}
			}
			for (ll i=1;i<=m;i++) {
				if (q.front()!=b[i]) goto go;
				q.pop_front();
			}
			cout<<"Yes\n";
			for (ll i=0;i<n-m;i++) cout<<(s>>i&1)+1<<" "; cout<<"\n";
			return;
			go:;
		}
		cout<<"No\n";
	}
}
namespace solve2 {
	void mian() {
		ll val=0;
		for (ll i=1;i<=n;i++) val^=a[i];
		if (val==b[1]) {
			cout<<"Yes\n";
			for (ll i=0;i<n-m;i++) cout<<"1 "; cout<<"\n";
		}
		else cout<<"No\n";
	}
}
namespace solve3 {
	void mian() {
		
	}
}
void mian() {
	scanf("%lld%lld",&n,&m);
	for (ll i=1;i<=n;i++) scanf("%lld",&a[i]);
	for (ll i=1;i<=m;i++) scanf("%lld",&b[i]);
	if (type<=2) return solve1::mian();
	if (m==1) return solve2::mian();
	if (m==2) return solve3::mian(); 
}
bool ORY; int main() {
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int t; for (scanf("%lld%d",&type,&t);t--;)
	mian();
	cerr<<"\n"<<abs(&MEM-&ORY)/1048576<<"MB";
	return 0;
}
/*
每次把最左两个元素异或起来塞到右边或者最右侧两个元素异或起来塞到左边
要把 A 变成 B，求方案 
t<=1e3，m<=n<=250，V<2^30。只判可行性能拿 50%。注意 sum n 没有限制。 

#1,2 ok 8。#3 ok 4。
#4,5~6(n%3=0) m=2 
？这是何意 
首先研究一下有没有可能出现 a<b<c<d 然后 a^c,b^d
这怎么看都不行。所以最后得到每个数对应的位置一定是循环连续的 
那么 m<=2 就是容易的。直接 O(tn^2) 即可。 
n%3=0 不知道是干什么用的。感觉有诈。
哦。是不是有可能造不出我们想要的那个循环移位。 

哎。别构造了。直接 DP 吧。 

#B a,b 都满足前三个数为 1，剩下的数都为偶数
这是何意味？
*/

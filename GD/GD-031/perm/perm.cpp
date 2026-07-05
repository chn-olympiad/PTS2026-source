#include<bits/stdc++.h>
#include"perm.h"
using namespace std;
using ui=unsigned int;
using ll=long long;
using ull=unsigned long long;
using i128=__int128;
using u128=__uint128_t;
using pii=pair<int,int>;
#define fi first
#define se second
constexpr int N=5e5+5,mod=998244353;
inline ll add(ll x,ll y){return (x+=y)>=mod&&(x-=mod),x;}
inline ll Add(ll &x,ll y){return x=add(x,y);}
inline ll sub(ll x,ll y){return (x-=y)<0&&(x+=mod),x;}
inline ll Sub(ll &x,ll y){return x=sub(x,y);}
inline ll qpow(ll a,ll b){
	ll res=1;
	for(;b;b>>=1,a=a*a%mod)
		if(b&1)res=res*a%mod;
	return res;
}
void init(int c,int t){}
int n,a[N],b[N];bool vis[N];
inline int ask(int l,int r){
	if(l==0&&r==n-1)return n;
	return query(l,r);
}
std::vector<int> perm(int _n){
	n=_n;
	vector<int> ans(n,-1);
	for(int i=0;i<n;i++)a[i]=b[i]=0,vis[i]=false;
	bool typ=0;int pos=-1;
	for(int i=0;i<n;i++){
		if(!typ){
			b[i]=ask(i,n-1);
			if(!b[i])typ=1,pos=--i,--i;
		}
		else
			a[i]=ask(0,i);
	}
	assert(~pos);
	for(int i=0;i<n;i++){
		int lst=i?a[i-1]:0;
		if(a[i]!=lst)
			ans[i]=lst,vis[lst]=true;
	}
	for(int i=n-1;i>=0;i--){
		int lst=i<n-1?b[i+1]:0;
		if(b[i]!=lst)
			ans[i]=lst,vis[lst]=true;
	}
	int L=pos,R=pos;vector<int> vec;
	for(int i=0;i<n;i++){
		while(a[R]==i){
			++R;
			if(!~ans[R])
				vec.emplace_back(R);
		}
		while(b[L]==i){
			--L;
			if(!~ans[L])
				vec.emplace_back(L);
		}
		if(!vis[i]){
			assert(vec.size());
			int o=vec.back();
			ans[o]=i,vec.pop_back();
		}
	}
	return ans;
}

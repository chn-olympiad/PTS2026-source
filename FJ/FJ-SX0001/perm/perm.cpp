#include<map>
#include<set>
#include<cmath>
#include<queue>
#include<bitset>
#include<cstdio>
#include<vector>
#include<random>
#include<cstdlib>
#include<cstring>
#include<iostream>
#include<algorithm>
#define ll long long
using namespace std;
#define cht 998244353
#define IV void
#define her1 20081214
#define ull unsigned long long
#define mem(x,val) memset(x,val,sizeof x)
#define F(i,j,n) for(register int i=j;i<=n;i++)
#define D(i,j,n) for(register int i=j;i>=n;i--)
#define E(i,now) for(register int i=first[now];i;i=e[i].nxt)
#define FL(i,j,n) for(register i64 i=j;i<=n;i++)
#define DL(i,j,n) for(register i64 i=j;i>=n;i--)
#define EL(i,now) for(register i64 i=first[now];i;i=e[i].nxt)
ll read(){
	ll ans=0,f=1;
	char c=getchar();
	while(c<'0'||c>'9'){
		if(c=='-')f=-1;
		c=getchar();
	}
	while(c>='0'&&c<='9')ans=ans*10+c-'0',c=getchar();
	return ans*f;
}
#undef ll
#include "assert.h"
mt19937_64 rnd(her1);
#include "functional"
using i64 = int;

#include "perm.h"
const int maxn = 1e5+5;

void init(int c, int t) {
	return;
}

i64 ask(i64 l,i64 r){
	return query(l-1,r-1);
}
i64 pre[maxn],suf[maxn],pos,ans[maxn];
std::vector<int> perm(int n) {
	F(i,0,n+1)pre[i]=suf[i]=ans[i]=0;
	suf[1]=n;
	suf[n+1]=0;i64 tmp;

	pos=n;
	F(i,2,n){
		if(tmp=ask(i,n))suf[i]=tmp;
		else{pos=i-1;break;}
	}
	F(i,pos,n-1)pre[i]=ask(1,i);pre[n]=n;
	ans[pos]=0;

	vector<pair<i64,i64> >V;
	F(i,pos+1,n)if(pre[i]!=pre[i-1])V.push_back({pre[i-1],i});
	D(i,pos-1,1)if(suf[i]!=suf[i+1])V.push_back({suf[i+1],i});
	sort(V.begin(),V.end());
	// cout<<suf[2]<<endl;

	i64 lp=pos,rp=pos,lst=1;
	vector<i64>vL,vR;
	for(auto[w,id]:V){
		// cout<<"?"<<w<<' '<<id<<endl;
		ans[id]=w;
	}
	static bool vis[maxn];
	F(i,0,n-1)vis[i]=0;
	// F(i,1,n)cout<<ans[i]<<' ';puts("");
	F(i,1,n)if(ans[i])vis[ans[i]]=1;
	vector<i64>nV;
	F(i,1,n-1)if(!vis[i])nV.push_back(i);
	reverse(nV.begin(),nV.end());

	// for(auto x:nV)cout<<x<<' ';puts("");
	for(auto[w,id]:V){
		// cout<<"?"<<w<<' '<<id<<endl;
		if(id<pos){
			D(i,lp-1,id+1)ans[i]=nV.back(),nV.pop_back();
			lp=id;
		}
		else{
			F(i,rp+1,id-1)ans[i]=nV.back(),nV.pop_back();
			rp=id;
		}
	}
	// F(i,1,n)cout<<ans[i]<<' ';puts("");

	vector<i64>bk(ans+1,ans+1+n);
	return bk;
}
//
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
using i64 = long long;
const int maxn = 1e5+5;
i64 n,rnk[maxn],tot,son[maxn],fa[maxn];vector<i64>G[maxn];

vector<i64>bel[maxn];
IV dfs(i64 u,i64 F){
	fa[u]=F;
	for(i64 v:G[u])if(v^F)
		dfs(v,u),son[u]++;
}

vector<i64>nd[maxn];
#define pvi pair<vector<i64>,i64>
i64 calc(i64 x,i64 y){
	F(i,1,n)rnk[i]=0,bel[i].clear(),son[i]=0,nd[i].clear();
	dfs(x,0);

	tot=0;
	priority_queue<pvi,vector<pvi>,greater<pvi> >qwq;
	F(i,1,n)if(!son[i])
		qwq.push(make_pair(vector<i64>{},i));
	
	while(!qwq.empty()){
		vector<i64>now;
		auto[V1,u]=qwq.top();qwq.pop();

		now.push_back(u);
		while(qwq.size()&&qwq.top().first==V1){
			now.push_back(qwq.top().second);
			qwq.pop();
		}

		for(auto x:now)tot++;
		for(auto x:now)rnk[x]=tot;

		for(auto x:now)if(fa[x]){
			nd[fa[x]].push_back(rnk[x]);
			if(!--son[fa[x]]){
				sort(nd[fa[x]].begin(),nd[fa[x]].end());
				reverse(nd[fa[x]].begin(),nd[fa[x]].end());
				qwq.push({nd[fa[x]],fa[x]});
			}
		}
	}

	return n-rnk[y]+1;
	
	// i64 sum=1;
	// F(o,rnk[y]+1,n)
	// 	sum+=bel[o].size();

	// return sum;
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);

	read();
	n=read();
	F(i,2,n){
		i64 u=read(),v=read();
		G[u].push_back(v);G[v].push_back(u);
	}

	// cout<<calc(1,2)<<endl;
	i64 q=read();
	while(q--){
		i64 s=read(),t=read(),ox=read(),oy=read(),r=read();
		printf("%lld\n",(i64)(calc(s,t)<=r));
		// if(!ox&&!oy);
	}
	return 0;
}
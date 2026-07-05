#include<map>
#include<set>
#include<cmath>
#include<queue>
#include<bitset>
#include<cstdio>
#include<random>
#include<vector>
#include<cstdlib>
#include<cstring>
#include<iostream>
#include<algorithm>
#define ll long long
using namespace std;
#define IV void
#define cht 998244353
#define her1 20081214
#define ull unsigned long long
#define mem(x,val) memset(x,val,sizeof x)
#define F(i,j,n)for(register int i=j;i<=n;i++)
#define D(i,j,n)for(register int i=j;i>=n;i--)
#define E(i,now)for(register int i=first[now];i;i=e[i].nxt)
#define FL(i,j,n)for(register i64 i=j;i<=n;i++)
#define DL(i,j,n)for(register i64 i=j;i>=n;i--)
#define EL(i,now)for(register i64 i=first[now];i;i=e[i].nxt)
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
const int maxn = 5e3+5;vector<i64>G[maxn];
i64 n,qwq[maxn],tot,dp[maxn][maxn],dep[maxn],son[maxn],siz[maxn],Ans;
i64 qpow(i64 n,i64 base=cht-2){
	i64 ans=1;
	while(base){
		if(base&1)ans=ans*n%cht;
		n=n*n%cht;base>>=1;
	}
	return ans;
}
IV cadd(i64&x,i64 val){x=(x+val)%cht;}

IV dfs(i64 u,i64 F){
	siz[u]=1;
	dep[u]=1;son[u]=0;
	for(i64 v:G[u])if(v^F){
		dfs(v,u);
		siz[u]+=siz[v];
		if(dep[u]<dep[v]+1)
			dep[u]=dep[v]+1,son[u]=v;
		cadd(Ans,-siz[v]);
	}
}
i64 tmp[maxn],nw[maxn],now,pr[maxn],inv[maxn];
IV dfs1(i64 u,i64 F){
	F(i,0,n)dp[u][i]=0;
	for(i64 v:G[u])if(v^F)
		dfs1(v,u);
	if(!son[u]){
		dp[u][1]=1;
		return;
	}
	now=0;
	tmp[0]=1;
	for(i64 v:G[u])if(v!=F&&v!=son[u]){
		F(i,0,now+dep[v])nw[i]=0;
		F(i,0,now)F(j,0,dep[v])
			cadd(nw[i+j],tmp[i]*dp[v][j]);
		now+=dep[v];

		F(i,0,now)tmp[i]=nw[i];
	}

	i64 s=son[u];
	F(i,0,now)F(j,0,dep[s]){
		cadd(dp[u][j+1],tmp[i]*dp[s][j]%cht*inv[i+j]%cht*j);
		cadd(Ans,tmp[i]*dp[s][j]%cht*inv[i+j]%cht*j%cht*siz[s]);
	}
	for(i64 v:G[u])if(v!=F&&v==son[u]){
		F(i,0,now+dep[v])nw[i]=0;
		F(i,0,now)F(j,0,dep[v])
			cadd(nw[i+j],tmp[i]*dp[v][j]);
		now+=dep[v];

		F(i,0,now)tmp[i]=nw[i];
	}
	// if(u==3){
	// 	F(i,0,now)cout<<tmp[i]<<' ';puts("");
	// }

	for(i64 v:G[u])if(v!=F&&v!=son[u]){
		i64 fp=0;
		while(fp<=dep[v]&&!dp[v][fp])
			fp++;
		// cout<<"?"<<v<<' '<<dep[v]<<endl;
		if(fp>dep[v]){
			puts("WA");
			exit(0);
		}
		assert(fp<=dep[v]);
		i64 L=now-fp,Inv=qpow(dp[v][fp]);
		F(i,0,L)nw[i]=tmp[i+fp];

		F(i,0,L){
			F(j,1,dep[v]-fp)if(i>=j)cadd(nw[i],-nw[i-j]*dp[v][j+fp]);
			nw[i]=nw[i]*Inv%cht;
		}
		// if(u==3){
		// cout<<"?"<<v<<' ';F(i,0,L)cout<<nw[i]<<' ';puts("");
		// }
		F(i,0,L)F(j,0,dep[v]){
			cadd(dp[u][j+1],nw[i]*dp[v][j]%cht*inv[i+j]%cht*j);
			cadd(Ans,nw[i]*dp[v][j]%cht*inv[i+j]%cht*j%cht*siz[v]);
		}
	}

	// cout<<u<<endl;
	// F(i,0,dep[u])cout<<dp[u][i]<<' ';puts("");
	
}
IV solve(){
	Ans=0;
	n=read();tot=0;F(i,1,n)inv[i]=qpow(i);
	F(i,1,n)G[i].clear(),dep[i]=son[i]=0;
	F(i,2,n){
		i64 u=read(),v=read();
		G[u].push_back(v);G[v].push_back(u);
	}
	dfs(1,0);
	dfs1(1,0);
	
	// cout<<Ans<<endl;
	Ans=-Ans;
	printf("%lld\n",(Ans+cht)%cht);
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	read();i64 T=read();
	while(T--)solve();return 0;
}
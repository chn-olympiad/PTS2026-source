#include<bits/stdc++.h>
using namespace std;
#define int long long
#define ll long long
const int N=5e3+5;
const ll mod=998244353;
int rd(){
	char c=getchar();
	int res=0;
	while(c>'9'||c<'0')c=getchar();
	while(c<='9'&&c>='0')res=(res<<3)+(res<<1)+c-'0',c=getchar();
	return res;
}
int c,t,n,nw;
ll dp[N][N],f[N],g[N],q[N],d[N],cnt1,cnt2,cnt3,inv[N],invdp[N],ans,siz[N];
vector<int> e[N];
int s[N],tp,maxdep[N];
const bool cmp(const int s1,const int s2){
	return maxdep[s1]<maxdep[s2];
}
void ins(int x){
	memset(g,0,sizeof(g));
	for(int j=0;j<=nw;++j){
		for(int k=0;k<=maxdep[x];++k){
			g[j+k]=(g[j+k]+dp[x][k]*f[j])%mod;
		}
	}
	nw+=maxdep[x];
	for(int i=0;i<=nw;++i)f[i]=g[i];
}
void doit(int fa,int x){
	ll summm=0;
	for(int i=0;i<=maxdep[x];++i){
		ll sum=0;
		for(int j=0;j<=nw;++j){
			sum=(sum+dp[x][i]*f[j]%mod*i%mod*inv[i+j])%mod;
		}
		summm=(summm+sum)%mod;
		dp[fa][i+1]=(dp[fa][i+1]+sum)%mod;
	}
	ans=(ans+(mod+1-summm)*siz[x])%mod;
}
ll fp(ll x,ll y){
	ll res=1;
	while(y){
		if(y&1)res=(res*x)%mod;
		x=(x*x)%mod,y>>=1;
	}
	return res;
}
void era(int x){
	ll iv=fp(dp[x][maxdep[x]],mod-2);
	int op=nw-maxdep[x];
	memset(f,0,sizeof(f));
	for(int i=op;i>=0;--i){
		f[i]=0;
		ll nwdp=q[i+maxdep[x]];
		for(int j=op;j>i;--j){
			if((i+maxdep[x]-j)<0)continue;
			nwdp=(nwdp-f[j]*dp[x][i+maxdep[x]-j]%mod+mod)%mod;
		}
		f[i]=((nwdp%mod+mod)*iv)%mod;
	}
	nw-=maxdep[x];
}
void dfs(int x,int fa){
	for(auto i:e[x]){
		if(i==fa)continue;
		dfs(i,x);
	}
	maxdep[x]=siz[x]=1;
	tp=0;
	for(auto i:e[x]){
		if(i==fa)continue;
		s[++tp]=i;
		maxdep[x]=max(maxdep[x],maxdep[i]+1);
		siz[x]+=siz[i];
	}
	if(maxdep[x]==1){
		dp[x][1]=1;
		return;
	}
	sort(s+1,s+tp+1,cmp);
	memset(f,0,sizeof(f));
	f[0]=1;
	nw=0;
	for(int i=1;i<tp;++i){
		ins(s[i]);
	}
	doit(x,s[tp]);
	ins(s[tp]);
	for(int i=0;i<=nw;++i)q[i]=f[i];
	for(int i=1;i<tp;++i){
		era(s[i]);
		doit(x,s[i]);
		nw+=maxdep[s[i]];
	}
}
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	inv[1]=1;
	for(int i=2;i<N;++i)inv[i]=(mod-mod/i)*inv[mod%i]%mod;
	c=rd(),t=rd();
	while(t--){
		ans=0;
		memset(dp,0,sizeof(dp));
		n=rd();
		for(int i=1;i<=n;++i)e[i].clear();
		for(int i=1;i<n;++i){
			int u=rd(),v=rd();
			e[u].push_back(v),e[v].push_back(u);
		}
		dfs(1,0);
		for(int i=1;i<=n;++i){
			ll sum=0;
			for(int j=0;j<=maxdep[i];++j)sum=(sum+dp[i][j])%mod;
		}
		printf("%lld\n",ans);
	}	
	return 0;
}
/*
0 2
5
1 2
1 3
2 4
2 5
8
1 2
1 3
2 4
2 5
2 6
5 7
3 8
*/

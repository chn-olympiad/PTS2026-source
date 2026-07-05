#include<bits/stdc++.h>
#define ll long long
#define N 5005
using namespace std;
const int mod=998244353;
ll tt[N*2];int o[N*2],si[N];int cntt=0;
ll qpow(ll x,ll y){
	ll sum=1;
	while(y){
		if(y&1)sum=sum*x%mod;
		y>>=1;x=x*x%mod;
	}return sum;
}
struct node{
	ll f[N];
	int si;
	void init(){while(si)f[si--]=0;f[0]=0;}
	void add(node&x){
		for(int i=0;i<=si+x.si;i++)tt[i]=0;
		for(int i=0;i<=si;i++)if(f[i])for(int j=0;j<=x.si;j++){
			(tt[i+j]+=f[i]*x.f[j]);
			if(i%8==0)tt[i+j]%=mod;
		}for(int i=0;i<=si+x.si;i++)f[i]=tt[i]%mod,tt[i]=0;
		si+=x.si;
	}
}g[N],dp[N],id;
int cnt,now[N],n,m;
ll inv[N];
vector<int>v[N];
ll ans=0;
void solve(int l,int r,node&p){
	if(l==r){
		g[l]=p;
		return;
	}int mid=(l+r)>>1;
	node la;
	la.si=p.si;
	for(int i=0;i<=la.si;i++)la.f[i]=p.f[i];
	for(int i=l;i<=mid;i++)la.add(dp[now[i]]);
	solve(mid+1,r,la);
	for(int i=mid+1;i<=r;i++)p.add(dp[now[i]]);
	solve(l,mid,p);
}void dfs(int x,int y){
	si[x]=1;dp[x].init();
	if(y&&v[x].size()==1){
		dp[x].si=1;
		dp[x].f[1]=1;
		return;
	}
	for(auto vv:v[x])if(vv!=y)dfs(vv,x),si[x]+=si[vv];
	cnt=0;
	for(auto vv:v[x])if(vv!=y)now[++cnt]=vv;
	id.init();id.f[0]=1;
	solve(1,cnt,id);
	ans+=si[x]-1;
	cnt=0;
	for(auto vv:v[x])if(vv!=y){
		cnt++;
		for(int i=0;i<=g[cnt].si;i++)for(int j=0;j<=dp[vv].si;j++){
			ans-=g[cnt].f[i]*inv[i+j]%mod*dp[vv].f[j]%mod*j%mod*si[vv]%mod;
			dp[x].f[j+1]+=g[cnt].f[i]*dp[vv].f[j]%mod*inv[i+j]%mod*j%mod;
			dp[x].f[j+1]%=mod;
			dp[x].si=max(dp[x].si,j+1);
		}
	}

}void work(){
	cin>>n;ans=0;
	for(int i=1;i<=n;i++)inv[i]=qpow(i,mod-2),v[i].clear();
	for(int i=1;i<n;i++){
		int a,b;
		cin>>a>>b;
		v[a].push_back(b);
		v[b].push_back(a);
	}dfs(1,0);
	printf("%lld\n",(((ans%mod+mod))%mod));
}int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	int c,t;
	cin>>c>>t;
	while(t--)work();//cout<<cntt<<endl;
	return 0;
}
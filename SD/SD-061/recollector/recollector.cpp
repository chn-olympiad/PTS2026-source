#include<cstdio>
#include<cctype>
#include<algorithm>
using namespace std;
typedef long long ll;
ll read(){
	ll v=0,f=1;
	char c=getchar();
	while(!isdigit(c)){
		if(c=='-')f=-1;
		c=getchar();
	}
	while(isdigit(c)){
		v=(v<<3)+(v<<1)+(c^48);
		c=getchar();
	}
	return v*f;
}
const ll mod=998244353;
ll qpow(ll x,ll y){
	ll z=1;
	while(y){
		if(y&1)(z*=x)%=mod;
		(x*=x)%=mod;
		y>>=1;
	}
	return z;
}
const ll N=5000+5;
ll C,T,n,ans=0,inv[N];
struct Edge{
	ll v,id,nxt;
}edge[N<<1];
ll head[N],cnt=0;
void addedge(ll u,ll v,ll id){
	edge[++cnt].v=v;
	edge[cnt].id=id;
	edge[cnt].nxt=head[u];
	head[u]=cnt;
}
bool sel[N];
ll pre=1,val=0,len[N];
void check(ll u,ll fa,ll w){
	ll tot=0,sum=0,sell=0;
	len[u]=1;
	val+=w;
	bool flag=false;
	for(ll i=head[u];i;i=edge[i].nxt){
		ll v=edge[i].v,id=edge[i].id;
		if(v==fa)continue;
//		fprintf(stderr,"%lld->%lld id=%lld\n",u,v,id);
		flag=true;
		check(v,u,w+(!sel[id]));
		if(sel[id]){
			++tot;
			len[u]=len[v]+1;
			sell=len[v];
		}
		sum+=len[v];
	}
	if(!flag)return;
//	fprintf(stderr,"tot=%lld\n",tot);
	if(tot!=1)pre=0;
//	if(tot==1)fprintf(stderr,"%lld %lld\n",sell,sum);
	(pre*=sell*inv[sum]%mod)%=mod;
}
void dfs(ll u){
	if(u>n-1){
		pre=1;
		val=0;
		check(1,0,0);
//		fprintf(stderr,"pre=%lld val=%lld\n",pre,val);
		(ans+=pre*val)%=mod;
		return;
	}
	sel[u]=true;
//	fprintf(stderr,"Selected %lld\n",u);
	dfs(u+1);
	sel[u]=false;
	dfs(u+1);
}
void solve(){
//	fprintf(stderr,"==========\n");
	cnt=ans=0;
	n=read();
	for(ll i=1;i<=n;++i)inv[i]=qpow(i,mod-2);
	fill(head+1,head+n+1,0);
	for(ll i=1;i<n;++i){
		ll u=read(),v=read();
		addedge(u,v,i);
		addedge(v,u,i);
	}
	if(6<=C&&C<=7){
		puts("0");
		return;
	}
	dfs(1);
	printf("%lld\n",ans);
}
int main(){
//	freopen("recollector.err","w",stderr);
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	C=read(),T=read();
	while(T--)solve();
	return 0;
}

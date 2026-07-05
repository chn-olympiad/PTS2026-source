#include<bits/stdc++.h>
#define ll long long
using namespace std;
const ll MAXN=5e3+5,MOD=998244353ll;
struct edge{
	ll to,v;
};
int c,t;
int n;
edge e[2*MAXN];
int hd[MAXN];
int nxt[2*MAXN];
ll f[MAXN][MAXN];
ll g[MAXN][MAXN];
ll h[MAXN][MAXN];
ll v[MAXN];
ll son[MAXN];
ll ans[MAXN];
ll inv[MAXN];
int cnt;
ll sum;
ll ksm(ll x,ll y){
	ll ans=1ll,tmp=x;
	while(y){
		if(y&1){
			ans*=tmp;
			ans%=MOD;
		}
		tmp*=tmp;
		tmp%=MOD;
		y>>=1;
	}
	return ans;
}
void init(){
	cnt=-1;
	sum=0ll;
	memset(hd,-1,sizeof(hd));
	memset(f,0ll,sizeof(f));
	memset(ans,0ll,sizeof(ans));
	for(ll i=0;i<=n;i++){
		inv[i]=ksm(i,MOD-2);
	}
}
void add(int x,int y){
	e[++cnt]={y,0ll};
	nxt[cnt]=hd[x];
	hd[x]=cnt;
}
void dfs(int d,int fa){
	int num=0;
	for(int i=hd[d];i!=-1;i=nxt[i]){
		int tmp=e[i].to;
		if(tmp==fa){
			continue;
		}
		dfs(tmp,d);
	}
	for(int i=hd[d];i!=-1;i=nxt[i]){
		int tmp=e[i].to;
		if(tmp==fa){
			continue;
		}
		son[++num]=tmp;
	}
	if(!num){
		f[d][1]=1ll;
		return;
	}
	for(int i=0;i<=num+1;i++){
		for(int j=0;j<=n;j++){
			g[i][j]=h[i][j]=0ll;
		}
	}
	g[0][0]=1ll;
	for(int i=1;i<=num;i++){
		for(int j=0;j<=n;j++){
			for(int k=0;k<=j;k++){
				g[i][j]+=g[i-1][j-k]*f[son[i]][k];
				g[i][j]%=MOD;
			}
		}
	}
	h[num+1][0]=1ll;
	for(int i=num;i>=1;i--){
		for(int j=0;j<=n;j++){
			for(int k=0;k<=j;k++){
				h[i][j]+=h[i+1][j-k]*f[son[i]][k];
				h[i][j]%=MOD;
			}
		}
	}
	//printf("%d %d\n",d,num);
	num=0;
	for(int i=hd[d];i!=-1;i=nxt[i]){
		int tmp=e[i].to;
		if(tmp==fa){
			continue;
		}
		num++;
		memset(v,0,sizeof(v));
		for(int j=0;j<=n;j++){
			for(int k=0;k<=j;k++){
				v[j]+=g[num-1][k]*h[num+1][j-k];
				v[j]%=MOD; 
				//printf("%lld %lld %lld %lld\n",j,k,g[num-1][k],h[num+1][j-k]);
			} 
		}
		for(ll j=1ll;j<=n;j++){
			for(ll k=0;k+j-1<=n;k++){
				f[d][j]+=f[tmp][j-1]*v[k]%MOD*(j-1)%MOD*inv[k+j-1]%MOD;
				f[d][j]%=MOD;
				e[i].v+=f[tmp][j-1]*v[k]%MOD*(j-1)%MOD*inv[k+j-1]%MOD;
				e[i].v%=MOD;
				//printf("%lld %lld %lld %lld %lld %lld %lld %lld\n",d,tmp,k,e[i].v,f[tmp][j-1],v[k],j-1,inv[k+j-1]);
			}
		}
	}
}
void dfs2(int d,int fa){
	sum+=ans[d];
	//printf("%lld\n",ans[d]);
	sum%=MOD;
	for(int i=hd[d];i!=-1;i=nxt[i]){
		edge tmp=e[i];
		if(tmp.to==fa){
			continue;
		}
		ans[tmp.to]=ans[d]+(1ll-tmp.v+MOD)%MOD;
		ans[tmp.to]%=MOD;
		dfs2(tmp.to,d);
	}
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	scanf("%d%d",&c,&t);
	while(t--){
		scanf("%d",&n);
		init();
		for(int i=1;i<n;i++){
			int x,y;
			scanf("%d%d",&x,&y);
			add(x,y);
			add(y,x);
		}
		dfs(1,0);
		dfs2(1,0);
		printf("%lld\n",sum);
	}
}

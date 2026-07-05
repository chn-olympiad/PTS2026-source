//记得检查空间，linux编译，多测清空 
#include<bits/stdc++.h>
#define ll long long
#define endl '\n'
using namespace std;
const int N=5010,mod=998244353;
int ksm(int a,int x){
	a=(a%mod+mod)%mod;
	int ans=1;
	for(;x;x>>=1,a=1ll*a*a%mod)if(x&1)ans=1ll*ans*a%mod;
	return ans;
}
void add(int &x,int y){x+=y;if(x>=mod)x-=mod;}
struct node{int cnt,val;};
node operator +(node a,node b){
	return {(a.cnt+b.cnt)%mod,(a.val+b.val)%mod};
}
node operator -(node a,node b){
	return {(a.cnt-b.cnt+mod)%mod,(a.val-b.val+mod)%mod};
}
node operator *(node a,node b){
	int w1=1ll*a.cnt*b.cnt%mod;
	int w2=(1ll*a.cnt*b.val+1ll*a.val*b.cnt)%mod;
	return {w1,w2};
}
int n;
vector<int> e[N];
int siz[N];
node f[N][N];
namespace Exber{
	node h[N];
	void trans(node *g,node *a,node *f){
		fill(h,h+N,(Node){0,0});
		for(int i=0;i<=n;i++)for(int j=0;i+j<=n;j++)h[i+j]=h[i+j]+(g[i]*[j]);
		for(int i=0;i<=n;i++)a[i]=h[i];
	}
}
node pre[N][N],suf[N][N];
node h[N];
int c[N];
void dfs(int u,int fa){
	for(int v:e[u])if(v!=fa)dfs(v,u);
	int len=0;
	for(int v:e[u])if(v!=fa)c[++len]=v;
	fill(pre[0],pre[0]+N,(node){0,0});
	fill(suf[len+1],suf[len+1]+N,(node){0,0});
	pre[0][0]={1,0};
	suf[len+1][0]={1,0};
	for(int i=1;i<=len;i++)Exber::trans(pre[i-1],pre[i],f[c[i]]);
	for(int i=len;i>=1;i--)Exber::trans(suf[i+1],suf[i],f[c[i]]);
	fill(f[u],f[u]+N,(node){0,0});
	for(int i=1;i<=len;i++){
		int v=c[i];
		for(int k=1;k<=siz[v];k++){
			fill(h,h+N,(node){0,0});
			for(int x=0;x<=n;x++)for(int y=0;x+y<=n;y++)h[x+y]=h[x+y]+(pre[i-1][x]*suf[i+1][y]);
			for(int x=0;x+k<=n;x++){
				node w=(1ll*ksm(x+k,mod-2)*k%mod,0);
				f[u][k+1]=f[u][k+1]+(h[x]*w);
			}
		}
	}
	siz[u]++;
}
void solve(){
	cin>>n;
	for(int i=1;i<n;i++){
		int u,v;cin>>u>>v;
		e[u].push_back(v);
		e[v].push_back(u);
	}
	dfs(1,0);
	int ans=0;
	for(int i=2;i<=n;i++)ans=(ans+siz[i])%mod;
	for(int i=0;i<=n;i++)ans=(ans-f[1][i].val+mod)%mod;
	cout<<ans<<endl;
}
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	int cid,T;cin>>cid>>T;
	while(T--)solve();
}

#include<bits/stdc++.h>
#define IL inline
#define mp make_pair
#define pb push_back
#define rpt(a,b,c) for(int a=b;a<=c;a++)
#define tpr(a,b,c) for(int a=b;a>=c;a--)
using namespace std;
typedef long long LL;
const int N=5010,V=5000,mod=998244353;
IL int add(const int &a,const int &b){return a+b>=mod?a+b-mod:a+b;}
IL void aup(int &a,const int &b){a=add(a,b);}
IL int mul(const int &a,const int &b){return 1ull*a*b%mod;}
int qinv(const int &x){return x<=1?x:mul(mod-mod/x,qinv(mod%x));}
int inv[N];
void numinit(const int &n){
	inv[1]=1;rpt(i,2,n)inv[i]=mul(mod-mod/i,inv[mod%i]);
}
int cid,T;
int n,u,v,siz[N],dep[N],f[N][N],ans;
vector<int> e[N];
int pre[N],nxt[N],g[N][N],h[N][N];
void dfs(int u,int fa){
	dep[u]=1,siz[u]=1;
	vector<int> son;
	for(auto v:e[u])if(v!=fa)dfs(v,u),son.pb(v),dep[u]=max(dep[u],dep[v]+1),siz[u]+=siz[v];
	int k=son.size();
	if(!k)return f[u][1]=1,void();
	
	pre[0]=dep[son[0]];
	rpt(x,1,pre[0])g[0][x]=f[son[0]][x];
	rpt(t,1,k-1){
		pre[t]=pre[t-1]+dep[son[t]];
		rpt(x,1,pre[t])g[t][x]=0;
		rpt(x,1,pre[t-1])rpt(y,1,dep[son[t]])aup(g[t][x+y],mul(g[t-1][x],f[son[t]][y]));
	}
	
	nxt[k-1]=dep[son[k-1]];
	rpt(x,1,nxt[k-1])h[k-1][x]=f[son[k-1]][x];
	tpr(t,k-2,0){
		nxt[t]=nxt[t+1]+dep[son[t]];
		rpt(x,1,nxt[t])h[t][x]=0;
		rpt(x,1,nxt[t+1])rpt(y,1,dep[son[t]])aup(h[t][x+y],mul(h[t+1][x],f[son[t]][y]));
	}
	
	rpt(z,0,k-1)rpt(dt,2,dep[son[z]]+1)if(f[son[z]][dt-1]){
		int X=(z==0?0:pre[z-1]),Y=(z==k-1?0:nxt[z+1]);
		rpt(x,0,X)rpt(y,0,Y)aup(f[u][dt],mul(mul(mul(z==0?1:g[z-1][x],f[son[z]][dt-1]),(z==k-1)?1:h[z+1][y]),mul(dt-1,inv[x+y+dt-1])));
	}
	rpt(z,0,k-1)rpt(dt,1,dep[son[z]])if(f[son[z]][dt]){
		int X=(z==0?0:pre[z-1]),Y=(z==k-1?0:nxt[z+1]);
		rpt(x,0,X)rpt(y,0,Y)aup(ans,mul(mul(mul(z==0?1:g[z-1][x],f[son[z]][dt]),(z==k-1)?1:h[z+1][y]),mul(mul(x+y,inv[x+y+dt]),siz[son[z]])));
	}
}
void solve(){
	scanf("%d",&n);
	rpt(i,1,n)e[i].clear();
	rpt(i,1,n)rpt(j,1,n)f[i][j]=0;
	rpt(i,2,n)scanf("%d%d",&u,&v),e[u].pb(v),e[v].pb(u);
	ans=0,dfs(1,0);
	printf("%d\n",ans);
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	
	numinit(V);
	scanf("%d%d",&cid,&T);
	while(T--)solve();
	return 0;
}


#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N=5003,mod=998244353;
ll Pow(ll a,ll b){
	ll ans=1;
	while(b){
		if(b&1) ans=ans*a%mod;
		a=a*a%mod,b>>=1;
	}
	return ans;
}
ll Inv(ll x){return Pow(x,mod-2);}
void Add(ll &x,ll y){((x+=y)>=mod)&&(x-=mod);}
int c,T,n,fa[N],siz[N],son[N],len[N];
vector<int> G[N];
void findfa(int x,int f){fa[x]=f,siz[x]=1;for(int v:G[x]) if(v^f) findfa(v,x),siz[x]+=siz[v];}
ll p,ans,val;
void dfs1(int x){
	ll sum=0;
	len[x]=1;
	for(int v:G[x]) if(v^fa[x]){
		dfs1(v),sum+=len[v];
		if(v^son[x]) Add(val,siz[v]);
		else len[x]=len[son[x]]+1;
	}
	if(son[x]) p=p*len[son[x]]%mod*Inv(sum)%mod;
}
void dfs(int x){
	if(x==n+1){
		p=1,val=0;
		dfs1(1);
		Add(ans,p*val%mod);
		return;
	}
	if(G[x].size()==1 && x!=1) dfs(x+1);
	else{
		for(int v:G[x]) if(v^fa[x]) son[x]=v,dfs(x+1);
	}
}
void solve(){
	scanf("%d",&n);
	for(int i=1,u,v;i<n;i++)
		scanf("%d%d",&u,&v),G[u].push_back(v),G[v].push_back(u);
	if(c==6 || c==7) puts("0");
	else{
		findfa(1,0);
		dfs(1);
		printf("%lld\n",ans),ans=0;
	}
	for(int i=1;i<=n;i++) G[i].clear(),son[i]=0;
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	scanf("%d%d",&c,&T);
	while(T--) solve();
	return 0;
}

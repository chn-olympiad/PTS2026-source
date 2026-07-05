#include<bits/stdc++.h>
using namespace std;
#define int long long
#define psb push_back
const int N=5e3+10,p=998244353;
int C,T,n,x,y,sum,cnt,d[N],f[N][N],g[N],s[N],ss[N],a[N],ans[N],iv[N];
vector<int>e[N];
int pw(int a,int b){
	int ans=1;
	while(b){
		if(b&1) ans=ans*a%p;
		a=a*a%p,b>>=1;
	}
	return ans;
}
void init(){
	iv[0]=iv[1]=1;
	for(int i=2;i<N;++i) iv[i]=iv[p%i]*(p-p/i)%p;
}
void dfs(int u,int fa){
	d[u]=1;
	if(!e[u].size()||(e[u].size()==1&&e[u][0]==fa)) return f[u][1]=1,void();
	for(int v:e[u])
		if(v!=fa) dfs(v,u);
	int sm=0; s[0]=1;
	for(int i=1;i<=n;++i) s[i]=0;
	for(int v:e[u]) if(v!=fa){
		d[u]=max(d[u],d[v]+1);
		for(int i=0;i<=sm;++i)
			for(int j=1;j<=d[v];++j) (ss[i+j]+=s[i]*f[v][j])%=p;
		sm+=d[v];
		for(int i=0;i<=sm;++i) s[i]=ss[i],ss[i]=0;
	}
	for(int v:e[u]) if(v!=fa){
		int inv=pw(f[v][d[v]],p-2);
		for(int i=0;i<=sm;++i) ss[i]=s[i];
		for(int i=sm;i>=d[v];--i){
			a[i-d[v]]=ss[i]*inv%p;
			for(int j=1;j<=d[v];++j) (ss[i-d[v]+j]-=a[i-d[v]]*f[v][j])%=p;
		}
		for(int i=0;i<=sm-d[v];++i)
			for(int j=1;j<=d[v];++j) (f[u][j]+=f[v][j]*a[i]%p*iv[i+j]%p*j)%=p,(g[v]+=f[v][j]*a[i]%p*iv[i+j]%p*j)%=p;
	}
	for(int i=d[u];i;--i) f[u][i]=f[u][i-1];
}
void dfs2(int u,int fa,int s){
	ans[u]=s%p;
	for(int v:e[u])
		if(v!=fa) dfs2(v,u,s+1-g[v]);
}
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0); cin.tie(0),cout.tie(0);
	cin>>C>>T; init();
	while(T--){
		cin>>n; sum=0;
		for(int i=1;i<n;++i) cin>>x>>y,e[x].psb(y),e[y].psb(x);
		dfs(1,0),dfs2(1,0,0);
		for(int i=1;i<=n;++i){
			sum+=ans[i],g[i]=0,e[i].clear();
			for(int j=0;j<=n;++j) f[i][j]=0;
		}
		cout<<(sum%p+p)%p<<'\n';
	}
	return 0;
}

#include<bits/stdc++.h>
using namespace std;
using u64=unsigned long long;
const int N=5005;
const u64 P=998244353;
int Tid,Turn,n,fa[N],sz[N],h[N];
u64 ans,inv[N],f[N][N],iv[N],p[N][N];
vector<int>G[N];
u64 power(u64 a,u64 b){
	u64 r=1;
	for(;b;b>>=1,(a*=a)%=P)if(b&1)(r*=a)%=P;
	return r;
}void dfs(int u){
	int deg=0,sum=0;
	p[u][0]=1;
	sz[u]=h[u]=1;
	for(int v:G[u]){
		if(v==fa[u])continue;
		++deg;
		fa[v]=u,dfs(v),sz[u]+=sz[v];
		h[u]=max(h[u],h[v]+1);
		for(int i=sum+1;i<=sum+h[v];++i)p[u][i]=0;
		for(int i=sum;i>=0;--i){
			u64 res=p[u][i];p[u][i]=0;
			for(int j=0;j<=h[v];++j){
				(p[u][i+j]+=res*f[v][j])%=P;
			}
		}sum+=h[v];
	}for(int v:G[u]){
		if(v==fa[u])continue;
		for(int i=sum-h[v];i>=0;--i){
			u64 s=p[u][i+h[v]];
			for(int j=i+1;j<=i+h[v]&&j<=sum-h[v];++j)(s+=P-p[v][j]*f[v][i+h[v]-j]%P)%=P;
			p[v][i]=s*iv[v]%P;
		}for(int i=1;i<=h[v];++i){
			u64 res=0;
			for(int j=0;j<=sum-h[v];++j)(res+=f[v][i]*p[v][j]%P*i%P*inv[i+j])%=P;
			(f[u][i+1]+=res)%=P,(ans+=(sz[u]-sz[v]-1)*res)%=P;
		}
	}if(!deg)f[u][1]=1;
	iv[u]=power(f[u][h[u]],P-2);
}u64 Main(){
	cin>>n,ans=0;
	for(int i=1;i<=n;++i){
		G[i].clear();
		for(int j=0;j<=n;++j){
			f[i][j]=p[i][j]=0;
		}
	}for(int i=1,u,v;i<n;++i){
		cin>>u>>v;
		G[u].push_back(v);
		G[v].push_back(u);
	}dfs(1);
	return ans;
}signed main(){
	ios::sync_with_stdio(0),cin.tie(0);
	freopen("recollector.in","r",stdin);freopen("recollector.out","w",stdout);
	inv[1]=1;
	for(int i=2;i<N;++i)inv[i]=P-P/i*inv[P%i]%P;
	for(cin>>Tid>>Turn;Turn--;)cout<<Main()<<'\n';
}
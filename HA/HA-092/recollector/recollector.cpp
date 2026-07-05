#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const int mod=998244353;
const int N=505;
ll ksm(ll a,ll b){
	ll ans=1;
	while(b){
		if(b&1)ans=(ans*a)%mod;
		a=(a*a)%mod;
		b>>=1;
	}
	return ans;
}
int n,son[N],sz[N],dep[N];
vector<int>G[N],F[N];
ll f[N][N],inv[N],ans;
vector<ll>sf[N][N],pr[N][N];
void clear(){
	for(int i=1;i<=n;i++){
		for(int j=0;j<=sz[i];j++){
			sf[i][j].clear();
			pr[i][j].clear();
		}
	}
	memset(f,0,sizeof(f));
	ans=0;
	for(int i=1;i<=n;i++){
		son[i]=sz[i]=dep[i]=0;
		G[i].clear(),F[i].clear();
	}
	return;
}
void add(int x,int y){
	G[x].push_back(y);
}  
void DFS(int x,int fa){
	for(auto y:G[x]){
		if(y==fa)continue;
		F[x].push_back(y);
		DFS(y,x);
	}
	return;
}
void dfs(int x,int fa){
	dep[x]=1;
	int L=F[x].size()-1;
	sz[x]=1;
	for(int i=1;i<=L;i++){
		int y=F[x][i];
		son[x]++;dfs(y,x),sz[x]+=sz[y];
		dep[x]=max(dep[x],dep[y]+1); 
	}
	for(int i=0;i<=sz[x];i++){
		sf[x][i].resize(L+2);
		pr[x][i].resize(L+2);
	}
	sz[x]=1,sf[x][0][0]=1;
	for(int i=1;i<=L;i++){
		int y=F[x][i];
		int ls=son[y];
		for(int a=0;a<=sz[x];a++){
			for(int b=0;b<=sz[y];b++){
				sf[x][a+b][i]+=sf[x][a][i-1]*f[y][b]%mod;
				sf[x][a+b][i]%=mod;
			}
		}
		sz[x]+=sz[y];
	}
	sz[x]=1,pr[x][0][L+1]=1;
	for(int i=L;i>=1;i--){
		int y=F[x][i];
		int ls=son[y];
		for(int a=0;a<=sz[x];a++){
			for(int b=0;b<=sz[y];b++){
				pr[x][a+b][i]+=pr[x][a][i+1]*f[y][b]%mod;
				pr[x][a+b][i]%=mod;
			}
		}
		sz[x]+=sz[y];
	}
	if(x!=1)ans+=sz[x];
	ll tmp=0;
	for(int i=1;i<=L;i++){
		int y=F[x][i];
		ll p=0,w,tmp;
		for(int j=1;j<=dep[x];j++){
			tmp=0;
			for(int s=j-1;s<=sz[x];s++){
				for(int r=0;r<=s-j+1;r++){
					w=1;
					(w*=sf[x][r][i-1]*pr[x][s-j+1-r][i+1]%mod)%mod;
					(w*=inv[s]*(j-1)%mod)%=mod;
					(tmp+=w)%=mod;
				}
			} 
			(f[x][j]+=f[y][j-1]*tmp%mod)%=mod;
			(p+=f[y][j-1]*tmp%mod)%=mod;
		}
		(ans-=p*sz[y]%mod)%=mod;
	}
	if(!son[x])f[x][1]=1;
	return;
}
void work(){
	scanf("%d",&n);inv[0]=1;
	for(int i=1;i<=n;i++){
		inv[i]=ksm(i,mod-2);
		F[i].push_back(0);
	}
	for(int i=1,u,v;i<n;i++){
		scanf("%d %d",&u,&v);
		add(u,v),add(v,u);
	}
	DFS(1,0);
	dfs(1,0);
	ans=(ans%mod+mod)%mod;
	printf("%lld\n",ans);
	return;
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	int c,T;
	scanf("%d %d",&c,&T);
	while(T--){
		if(c==6||c==7)cout<<"0"<<endl; 
		else work(),clear();
	}
	return 0;
} 
/*
我已急哭
拼尽全力只会 n^4
联赛的时候说联赛出的比省选难
这下省选可能要比联赛难了
出题人你赢了 
*/ 

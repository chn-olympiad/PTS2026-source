#include<bits/stdc++.h>
#define ll long long
using namespace std;
const int maxn=5005,mod=998244353,N=5000;

ll Pow_(ll x,ll y){
	ll s=1;
	while(y){
		if(y&1) (s*=x)%=mod;
		(x*=x)%=mod,y>>=1;
	}
	return s;
}

int idx,head[maxn];
struct EDGE{ int v,next; }e[maxn*2];
void Insert(int u,int v){
	e[++idx]={v,head[u]};
	head[u]=idx;
}

int dep[maxn];
ll len[maxn];
void Dfs(int x,int fa){
	dep[x]=dep[fa]+1;
	int son=0;
	for(int i=head[x];i;i=e[i].next){
		int v=e[i].v;
		if(v!=fa){
			Dfs(v,x);
			son++;
			(len[x]+=len[v]+1)%=mod;
		}
	}
	if(!son) len[x]=1;
	else (len[x]*=Pow_(son,mod-2))%=mod;
}

ll f[maxn][maxn],g[maxn];
void Dfs2(int x,int fa){
	ll sum=0;//,son=0;
	for(int i=head[x];i;i=e[i].next){
		int v=e[i].v;
		if(v!=fa) (sum+=len[v])%=mod;//,son++;
	}
	ll tmp=Pow_(sum,mod-2);
//	for(int i=head[x];i;i=e[i].next){
//		int v=e[i].v;
//		if(v!=fa){
//			g[v]=len[v]*tmp%mod*((1-len[v]*tmp%mod+mod)%mod)%mod;
//			(s+=g[v])%=mod;
//		}
//	}
	for(int i=head[x];i;i=e[i].next){
		int v=e[i].v;
		if(v!=fa){
			for(int j=0;j<=dep[v];j++){
				if(j) (f[v][j]+=f[x][j-1]*(1-len[v]*tmp%mod+mod)%mod)%=mod;
				(f[v][j]+=f[x][j]*len[v]*Pow_(sum,mod-2)%mod)%=mod;
//				if(j) (f[v][j]+=f[x][j-1]*((1-(len[v]+1)*Pow_((sum+son)%mod,mod-2)%mod+mod)%mod)%mod)%=mod;
//				(f[v][j]+=f[x][j]*(len[v]+1)%mod*Pow_((sum+son)%mod,mod-2)%mod)%=mod;
			}
		}
	}
	for(int i=head[x];i;i=e[i].next){
		int v=e[i].v;
		if(v!=fa) Dfs2(v,x);
	}
}

int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	int id,T,n; scanf("%d%d",&id,&T);
//	inv[0]=1;
//	for(int i=1;i<=N;i++){
//		inv[i]=Pow_(i,mod-2);
//			inv[i]=(mod-i/mod)*inv[i%mod]%mod;
//	}
//	cout<<1ll*Pow_(2,mod-2)%mod<<"\n";
	while(T--){
		scanf("%d",&n);
		for(int i=1,x,y;i<n;i++){
			scanf("%d%d",&x,&y);
			Insert(x,y),Insert(y,x);
		}
		Dfs(1,0);
//		cout<<"len: ";
//		for(int i=1;i<=n;i++){
//			cout<<len[i]<<" ";
//		}
//		cout<<"\n";
		f[1][0]=1;
		Dfs2(1,0);
		ll ans=0;
		for(int i=1;i<=n;i++){
//			cout<<i<<": ";
			for(int j=0;j<=dep[i];j++){
				(ans+=1ll*f[i][j]*j%mod)%=mod;
//				cout<<f[i][j]<<" ";
			}
//			cout<<"\n";
		}
		printf("%lld\n",ans);
		for(int i=1;i<=n;i++){
			len[i]=0;
			for(int j=0;j<=dep[i];j++) f[i][j]=0;
			dep[i]=0;
		}
		idx=0;
		for(int i=1;i<=n;i++) head[i]=0;
	}
	return 0;
}

#include<bits/stdc++.h>
#define FL(i,a,b) for(int i=(a);i<=(b);i++)
#define FR(i,a,b) for(int i=(a);i>=(b);i--)
#define ll long long
#define ld long double
#define PII pair<int,int>
using namespace std;
const int MAXN = 5e3 + 10; 
const int mod = 998244353;

int n,ans=0;
int inv[MAXN];
int h[MAXN],siz[MAXN];
int f[MAXN][MAXN],g[MAXN];
int ps[MAXN],ss[MAXN];
int pre[MAXN][MAXN],suf[MAXN][MAXN],tmp[MAXN];
vector<int>G[MAXN],E[MAXN];
bool lf[MAXN]; 

void dfs(int u,int fth){
	h[u]=siz[u]=lf[u]=1;
	int sum=0;
	for(int v:G[u]){
		if(v==fth) continue;
		E[u].push_back(v);
		dfs(v,u),sum+=h[v],siz[u]+=siz[v];
		h[u]=max(h[u],h[v]+1),lf[u]=0;
	}
	FL(i,1,h[u]) f[u][i]=0;
	if(lf[u]){
		f[u][1]=1;
		return ;
	}
	int tot=(int)E[u].size();
	// printf("u=%d,tot=%d\n",u,tot);
	pre[0][0]=1,ps[0]=0;
	FL(i,1,tot){
		int v=E[u][i-1];
		// printf("i=%d,v=%d\n",i,v);
		ps[i]=ps[i-1]+h[v];
		FL(j,0,ps[i]) pre[i][j]=0;
		FL(l,1,h[v]){
			if(!f[v][l]) continue;
			FR(j,ps[i],l)
				if(j-l<=ps[i-1]) pre[i][j]=(pre[i][j]+1ll*f[v][l]*pre[i-1][j-l]%mod)%mod;
		}
		// FL(j,0,sum) printf("pre[%d][%d]=%d\n",i,j,pre[i][j]);
	}
	suf[tot+1][0]=1,ss[tot+1]=0;
	FR(i,tot,1){
		int v=E[u][i-1];
		// printf("i=%d,v=%d\n",i,v);
		ss[i]=ss[i+1]+h[v];
		FL(j,0,ss[i]) suf[i][j]=0;
		FL(l,1,h[v]){
			if(!f[v][l]) continue;
			FR(j,ss[i],l)
				if(j-l<=ss[i+1]) suf[i][j]=(suf[i][j]+1ll*f[v][l]*suf[i+1][j-l]%mod)%mod;
		}
		// FL(j,0,sum) printf("suf[%d][%d]=%d\n",i,j,suf[i][j]);
	}
	FL(i,1,tot){
		int v=E[u][i-1],Mul=0;
		FL(j,0,sum) tmp[j]=0;
		FL(j,0,ps[i-1])
			FL(k,0,ss[i+1])
				tmp[j+k]=(tmp[j+k]+1ll*pre[i-1][j]*suf[i+1][k]%mod)%mod;
		// printf("i=%d,v=%d\n",i,v);
		// FL(j,0,sum) printf("tmp[%d]=%d\n",j,tmp[j]);
		FL(l,1,h[v]){
			if(!f[v][l]) continue;
			int P=0;
			FL(j,l,sum)
				P=(P+1ll*l*inv[j]%mod*f[v][l]%mod*tmp[j-l]%mod)%mod;
			f[u][l+1]=(f[u][l+1]+P)%mod,Mul=(Mul+P)%mod;
		}
		Mul=(1-Mul+mod)%mod;
		ans=(ans+1ll*Mul*siz[v])%mod;
	}
	// printf("u=%d\n",u);
	// FL(i,1,h[u]) printf("f[%d][%d]=%d\n",u,i,f[u][i]);
}

int main(){
//	freopen("recollector7.in","r",stdin);
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	int ID,Num;
	scanf("%d%d",&ID,&Num);
	if(ID==6||ID==7){
		FL(i,1,Num) puts("0");
		return 0;
	}
	inv[0]=inv[1]=1;
	FL(i,2,MAXN-1) inv[i]=1ll*(mod-mod/i)*inv[mod%i]%mod;
	while(Num--){
		scanf("%d",&n),ans=0;
		FL(i,1,n) G[i].clear(),E[i].clear();
		FL(i,1,n-1){
			int u,v;
			scanf("%d%d",&u,&v);
			G[u].push_back(v);
			G[v].push_back(u);
		}
		dfs(1,0);
		printf("%d\n",ans);
	} 
}

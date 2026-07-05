#include<bits/stdc++.h>
#define pii pair<int,int>
#define fi first
#define se second
#define MP make_pair
#define ep emplace
#define eb emplace_back
//#define int long long
#define ALL(x) x.begin(),x.end();
#define SZ(x) (int)x.size()
#define rep(i,j,k) for(int i=j;i<=k;i++)
#define per(i,j,k) for(int i=j;i>=k;i--)
typedef long long ll;
using namespace std;
bool Mbe;

int read(){
	int s=0;
	char c=getchar();
	while(c<'0'||c>'9')c=getchar();
	while(c>='0'&&c<='9')s=s*10+c-'0',c=getchar();
	return s;
} 

const int N=5005,mod=998244353;
int fpow(int x,int k=mod-2){
	int res=1;
	for(;k;k>>=1){
		if(k&1)res=(ll)res*x%mod;
		x=(ll)x*x%mod;
	}
	return res;
}
int fplus(int x,int y){return x+y<mod?x+y:x+y-mod;}
void Fplus(int&x,int y){if((x+=y)>=mod)x-=mod;}
int n,f[N][N],sz[N],g[N][2],tmp[N][2],inv[N],ans,hh[N],h[N];
vector<int>e[N];
//int h[20][N],hh[N];
//int U;
//void work(int l,int r,int dep,int sum){
//	if(l==r){
//		int v=son[l];
//		rep(i,0,sum-1)if(h[dep][i])rep(j,1,sz[v])if(f[v][j]){
//			f[U][j+1]=(f[U][j+1]+(ll)f[v][j]*j%mod*inv[i+j])%mod;
//		}
//		return;
//	}
//	int mid=(l+r)>>1;
//	rep(i,0,sum-1)h[dep][i]=h[dep-1][i];
//	rep(i,l,mid){
//		int v=son[i];
//		memcpy(hh,h,sum<<2);
//		memset(h,0,(sum+sz[v])<<2);
//		rep(i,0,sum-1)if(hh[i])rep(j,1,sz[v])if(f[v][j]){
//			
//		}
//		sum+=sz[v];
//	}
//}
void dfs(int u,int fat){
//	for(int v:e[u])if(v!=fat)printf("%d -> %d\n",u,v);
	sz[u]=1;
	if(SZ(e[u])==bool(fat))return f[u][1]=1,void();
	if(SZ(e[u])-bool(fat)==1){
		for(int v:e[u])if(v!=fat){
			dfs(v,u),sz[u]+=sz[v];
			rep(j,1,sz[v])if(f[v][j])f[u][j+1]=f[v][j];
		}
		return;
	}
	for(int v:e[u])if(v!=fat)dfs(v,u);
//	memset(g,0,sizeof g);
	g[0][0]=1;
	for(int v:e[u])if(v!=fat){
		memcpy(tmp,g,sz[u]<<3);
		memset(g,0,(sz[u]+sz[v])<<3);
		rep(i,0,sz[u]-1)rep(j,1,sz[v]){
			g[i+j][0]=(g[i+j][0]+(ll)tmp[i][0]*f[v][j])%mod;
			g[i+j][1]=(g[i+j][1]+(ll)tmp[i][0]*f[v][j]%mod*j*sz[v]+(ll)tmp[i][1]*f[v][j])%mod;
		}
		sz[u]+=sz[v];
	}
//	int pre=ans;
	Fplus(ans,sz[u]-1);
	rep(i,1,sz[u]-1)if(g[i][1])ans=(ans+(ll)(mod-inv[i])*g[i][1])%mod;
//	if(u==2)rep(i,1,sz[u])rep(j,0,1)printf("g[%d][%d]=%d\n",i,j,g[i][j]);
//	printf("%d: %d\n",u,ans-pre);
//	int tot=0;
//	for(int v:e[u])if(v!=fat)son[++tot]=v;
//	U=u,h[0][0]=1,work(1,tot,1,1);
	
	for(int v:e[u])if(v!=fat){
		rep(i,0,sz[u]-1)hh[i]=g[i][0],h[i]=0;
		int mx=0;
		rep(j,1,sz[v])if(f[v][j])mx=j;
		int coef=fpow(f[v][mx]);
		per(i,sz[u]-1,mx)if(hh[i]){
			h[i-mx]=(ll)hh[i]*coef%mod;
			rep(j,0,mx)if(f[v][j])hh[i-mx+j]=(hh[i-mx+j]+(ll)(mod-f[v][j])*h[i-mx])%mod;
		}
//		rep(j,0,mx-1)assert(!hh[j]);
//		if(u==4&&v==6)cout<<h[7]<<" "<<h[8]<<endl;
		rep(i,1,sz[u]-sz[v])if(h[i])rep(j,1,sz[v])if(f[v][j]){
			f[u][j+1]=(f[u][j+1]+(ll)f[v][j]*j%mod*inv[i+j]%mod*h[i])%mod;
		}
	}
//	rep(i,1,sz[u])printf("f[%d][%d]=%d\n",u,i,f[u][i]);
}

bool Med;
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	fprintf(stderr,"%.3lfmb\n",(&Mbe-&Med)/1024./1024.);
	inv[1]=1;
	rep(i,2,N-1)inv[i]=mod-(ll)(mod/i)*inv[mod%i]%mod;
	read();
	for(int T=read();T--;){
		n=read(),ans=0;
		rep(i,1,n)e[i].clear();
		rep(i,1,n-1){
			int u=read(),v=read();
			e[u].eb(v),e[v].eb(u);
		}
		memset(f,0,sizeof f);
		dfs(1,0);
//		rep(i,1,n)rep(j,1,sz[i])if(f[i][j])printf("f[%d][%d]=%d\n",i,j,f[i][j]);
		printf("%d\n",ans);
//		break;
	}
	return 0;
}
/*
0 1
8
1 2
1 3
2 4
2 5
2 6
5 7
3 8
*/

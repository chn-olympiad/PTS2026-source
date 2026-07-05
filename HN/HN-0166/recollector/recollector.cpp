#include <bits/stdc++.h>
using namespace std;
#define rep(i,l,r) for(int i=(l);i<=(r);i++)
#define per(i,r,l) for(int i=(r);i>=(l);--i)
const int NR=5005,M=998244353;
int n,u,v,c,t,P[NR][NR],sz[NR],mxdep[NR],f[NR][NR],g[NR][NR],ny[NR],ans;
int pre[NR<<1],to[NR<<1],h[NR],ecnt=0;
void newedge(int x,int y){to[++ecnt]=y; pre[ecnt]=h[x]; h[x]=ecnt; }
void Cls(){
	rep(i,1,n)h[i]=0;
	ecnt=0;
	rep(i,1,n)rep(j,1,n) f[i][j]=0;
}
//P(u,t)，u子树，t为重链的深度
int qp(int a,int b=M-2,int res=1){
	while(b){
		if(b&1)res=(1ll*res*a)%M;
		a=(1ll*a*a)%M;
		b>>=1;
	}
	return res;
}
void Dfs(int u=1,int fa=0){
	mxdep[u]=0;sz[u]=1;
	for(int i=h[u];i;i=pre[i]){
		int v=to[i];
		if(v!=fa){
			Dfs(v,u);
			sz[u]+=sz[v];
			mxdep[u]=max(mxdep[u],1+mxdep[v]);
		}
	}
}
bool cmp(int x,int y){
	return sz[x]>sz[y];
}
void Dp(int u,int fa,int cns=0) {
	vector<int>son;
	if(mxdep[u]==0){
		P[u][0]=1;
		return;
	}
	int V=0;
	for(int i=h[u];i;i=pre[i]){
		int v=to[i];
		if(v!=fa){
			Dp(v,u);V=v;
			son.push_back(v),++cns;
		}
	}
	sort(son.begin(),son.end(),cmp);
	if(cns==1){
		rep(i,1,mxdep[u]){
			P[u][i]=P[V][i-1];
		}
		return;
	}
	int sum=0;
	f[0][0]=1;
	rep(i,1,n)f[0][i]=0;
	rep(i,0,cns-1) {
		int v=son[i];
		sum+=mxdep[v]+1;
		rep(k,0,n)f[i+1][k]=0;
		rep(j,1,mxdep[v]+1) 
			rep(k,j,sum){
				f[i+1][k]=(f[i+1][k]+1ll*f[i][k-j]*P[v][j-1]%M)%M;
			}
	}
	g[cns][0]=1;sum=0;
	rep(i,1,n)g[cns][i]=0;
	per(i,cns-1,0){
		int v=son[i];
		sum+=mxdep[v]+1;
		rep(k,0,n)g[i][k]=0;
		rep(j,1,mxdep[v]+1)
			rep(k,j,sum){
				g[i][k]=(g[i][k]+1ll*g[i+1][k-j]*P[v][j-1]%M)%M;
			}
	}
	int sp=0;
	int rg=0;
	rep(i,0,cns-1){
		int v=son[i];
		rep(t,1,mxdep[v]+1){
			int h=0;
		rep(j,0,rg) 
			rep(k,0,sum-rg-(mxdep[v]+1)){
				int O=((1ll*P[v][t-1]*f[i][j]%M*g[i+1][k]%M*t%M*ny[t+j+k]%M));
				h=(h+((1ll*P[v][t-1]*f[i][j]%M*g[i+1][k]%M*t%M*ny[t+j+k]%M)))%M;
			}
			ans=(ans+1ll*h*(sz[u]-sz[v]-1)%M)%M;
			P[u][t]=(P[u][t]+h)%M;
		}rg+=mxdep[v]+1;
	}
}
void work() {
	memset(P,0,sizeof(P));
	cin>>n;
	rep(i,0,5000)ny[i]=qp(i);
	Cls();
	rep(i,1,n-1){
		cin>>u>>v;newedge(u,v),newedge(v,u);
	}
	Dfs();ans=0;
	Dp(1,0);
	cout<<ans<<'\n';
}
int main() {
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	cin>>c>>t;
	while(t--)work();
	return 0;
}
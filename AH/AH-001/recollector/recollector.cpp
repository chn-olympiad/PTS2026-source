#include<bits/stdc++.h>
using namespace std;
#define fr(i,a,b) for(int i=(a);i<=(b);++i)
#define rp(i,a,b) for(int i=(a);i>=(b);--i)
const int N=5005,mod=998244353;
int cid,T,n,rt,sn[N],f[N][N],sz[N],sz2[N],mx[N],tp[N][N],tp2[N][N],tp3[N][N],tp4[N][N],v[N][N],inv[N],ans;
vector<int>e[N];
inline bool cmp(int x,int y) {return mx[x]<mx[y];}
inline void ad(int &u,int v) {u+=v;(u>=mod&&(u-=mod));}
inline void dfs(int x,int fa) {
	int cnt=0;sz2[x]=1;
	fr(i,1,n) f[x][i]=0;
	for(int y:e[x]) if(y!=fa) dfs(y,x),++cnt,sz2[x]+=sz2[y];
	sort(e[x].begin(),e[x].end(),cmp);
	if(!cnt) return mx[x]=1,f[x][1]=1,v[x][1]=1,void();
	if(cnt==1) {
		int p;
		for(int y:e[x]) if(y!=fa) p=y;
		mx[x]=mx[p]+1;sz[x]=mx[p];
		fr(i,2,n) f[x][i]=f[p][i-1];
		fr(i,1,n) if(v[p][i]) v[x][i+1]=1;
		return ;
	}
	mx[x]=1;sz[x]=0;v[x][0]=1;tp[0][0]=1;tp3[0][0]=1;
	for(int y:e[x]) if(y!=fa) {
		fr(k,0,mx[x]) if(v[x][k]) fr(i,max(0,k-1),sz[x]) if(tp3[k][i]) fr(j,1,mx[y]) if(f[y][j]) {
			ad(tp2[k][i+j],tp[k][i]*1ll*f[y][j]%mod);
			if(!k) ad(tp2[j+1][i+j],tp[k][i]*1ll*f[y][j]%mod*1ll*(sz2[x]-sz2[y]-1)%mod);
			ad(tp4[k][i+j],tp3[k][i]*1ll*f[y][j]%mod);
			if(!k) ad(tp4[j+1][i+j],tp3[k][i]*1ll*f[y][j]%mod);
		}
		sz[x]+=mx[y];mx[x]=max(mx[x],mx[y]+1);
		fr(j,1,mx[y]) if(v[y][j]) v[x][j+1]=1;
		fr(j,0,mx[x]) if(v[x][j]) fr(i,max(0,j-1),sz[x]) {
			tp[j][i]=tp2[j][i],tp2[j][i]=0;
			tp3[j][i]=tp4[j][i],tp4[j][i]=0;
		}
	}
	fr(i,2,mx[x]) if(v[x][i]) {
		fr(j,i-1,sz[x]) if(tp3[i][j]) 
			ad(f[x][i],tp3[i][j]*1ll*inv[j]%mod*(i-1)%mod),ad(ans,tp[i][j]*1ll*inv[j]%mod*(i-1)%mod);
	}
	return ;
}
inline int pw(int x,int y) {
	int z=1;
	for(;y;y>>=1,x=x*1ll*x%mod) if(y&1) z=z*1ll*x%mod;
	return z;
}
inline void work() {
	scanf("%d",&n);ans=0;
	fr(i,1,n) fr(j,0,n) v[i][j]=0;
	fr(i,1,n) inv[i]=pw(i,mod-2);
	fr(i,1,n) vector<int>().swap(e[i]);
	fr(i,1,n-1) {int x,y;scanf("%d%d",&x,&y);e[x].push_back(y);e[y].push_back(x);}
	dfs(1,0);
	printf("%d\n",ans);
	return ;
}
int main() {
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	scanf("%d%d",&cid,&T);
	while(T--) work();
	return 0;
}
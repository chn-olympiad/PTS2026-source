#include<bits/stdc++.h>
#define ll long long
#define pb push_back
using namespace std;
inline void dd(int &ss){
	ss=0;int ff=1;
	char ch=getchar();
	while(ch>'9'||ch<'0'){
		if(ch=='-') ff=-1;
		ch=getchar();
	}
	while(ch>='0'&&ch<='9') ss=ss*10+ch-'0',ch=getchar();
	ss*=ff;
}
const int N=5005,mod=998244353;
int n;
vector<int> G[N];
int fq[N][N],g[N],fh[N][N],ans,hmi[N],hmx[N],l[N][N],minn[N],maxn[N],siz[N],ny[N];
int ksm(int a,int b){
	int w=1;
	for(;b;b>>=1){
		if(b&1) w=1ll*w*a%mod;
		a=1ll*a*a%mod;
	}
	return w;
}
void add(int &x,int y){
	x=x+y>mod?x+y-mod:x+y;
}
void dfs1(int x,int fa){
	siz[x]=1;
	minn[x]=n+1;
	maxn[x]=1;
	for(int y:G[x]){
		if(y==fa) continue;
		dfs1(y,x);
		siz[x]+=siz[y];
		minn[x]=min(minn[x],minn[y]+1);
		maxn[x]=max(maxn[x],maxn[y]+1);
	}
	if(minn[x]==n+1) minn[x]=1;
}
int h[N];
void dfs2(int x,int fa){
	for(int y:G[x]){
		if(y==fa) continue;
		dfs2(y,x);
	}
	int cnt=0;
	for(int y:G[x]){
		if(y==fa) continue;
		h[++cnt]=y;
	}
	if(cnt==0){
		l[x][1]=1;
		return ;
	}
	// cout<<"RT: "<<x<<endl;
	fh[cnt+1][0]=1;
	hmi[cnt+1]=hmx[cnt+1]=0;
	int mi=0,mx=0;
	for(int i=cnt;i>=1;--i){
		int y=h[i];
		for(int j=mi+minn[y];j<=mx+maxn[y];++j) fh[i][j]=0;
		for(int j=minn[y];j<=maxn[y];++j){
			if(!l[y][j]) continue;
			for(int k=mi;k<=mx;++k){
				add(fh[i][j+k],1ll*fh[i+1][k]*l[y][j]%mod);
			}
		}
		mi+=minn[y],mx+=maxn[y];
		hmi[i]=mi,hmx[i]=mx;
	}
	mi=mx=0;
	fq[0][0]=1;
	for(int i=1;i<=cnt;++i){
		int y=h[i];
		for(int j=mi+hmi[i+1];j<=mx+hmx[i+1];++j) g[j]=0;
		for(int j=mi;j<=mx;++j){
			if(!fq[i-1][j]) continue;
			for(int k=hmi[i+1];k<=hmx[i+1];++k){
				// cout<<j<<"???"<<k<<"KLKLK"<<1ll*fq[i-1][j]*fh[i+1][k]%mod<<endl;
				add(g[j+k],1ll*fq[i-1][j]*fh[i+1][k]%mod);
				// cout<<g[j+k]<<"OOO"<<endl;
			}
		}
		// cout<<i<<" "<<g[1]<<endl;
		for(int j=mi+hmi[i+1];j<=mx+hmx[i+1];++j){
			if(!g[j]) continue;
			for(int k=minn[y];k<=maxn[y];++k){
				int w=1ll*g[j]*l[y][k]%mod*k%mod*ny[j+k]%mod;
				add(l[x][k+1],w);
				add(ans,1ll*w*(siz[x]-siz[y]-1)%mod);
			}
		}
		for(int j=mi+minn[y];j<=mx+maxn[y];++j) fq[i][j]=0;
		for(int j=minn[y];j<=maxn[y];++j){
			if(!l[y][j]) continue;
			for(int k=mi;k<=mx;++k){
				add(fq[i][j+k],1ll*fq[i-1][k]*l[y][j]%mod);
			}
		}
		mi+=minn[y],mx+=maxn[y];
	}
	// cout<<l[x][2]<<" "<<ans<<endl;
}
int TT;
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	for(int i=1;i<=5000;++i) ny[i]=ksm(i,mod-2);
	// int st=clock();
	dd(TT),dd(TT);
	while(TT--){
		dd(n);
		ans=0;
		for(int i=1;i<=n;++i) G[i].clear();
		for(int i=1,x,y;i<n;++i){
			dd(x),dd(y);
			G[x].pb(y),G[y].pb(x);
		}
		dfs1(1,0);
		dfs2(1,0);
		for(int i=1;i<=n;++i){
			for(int j=1;j<=n;++j){
				l[i][j]=0;
			}
		}
		printf("%d\n",ans);
	}
	// cout<<clock()-st<<endl;
}
//g++ recollector.cpp -o recollector -std=c++14 -O2 -static
//diff recollector1.out recollector1.ans 
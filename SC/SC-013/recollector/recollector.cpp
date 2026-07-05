//recollector 7 1.5 1024
#include<bits/stdc++.h>
#define int long long
using namespace std;

const int N=5e3+5;
const int mod=998244353;

int sid,T,n,x,y,ans,now,n1;
int tot,head[N],nex[N*2],to[N*2];
int sz[N],f[N][N],g[N][N],h[N],inv[N];

inline void add(int x,int y){
	tot++;
	nex[tot]=head[x];
	head[x]=tot;
	to[tot]=y;
}

inline int mi(int a,int b=mod-2){
	int ans=1;
	while(b){
		if(b&1) ans=ans*a%mod;
		a=a*a%mod;
		b>>=1;
	}
	return ans;
}

inline void ins(int x,int y,int sx,int sy){
	for(int j=sx+sy;j>=0;--j){
		g[x][j]=0;
		for(int k=max(1ll,j-sx);k<=min(sy,j);++k){
			(g[x][j]+=g[x][j-k]*f[y][k])%=mod;
		}
	}
}

inline void del(int x,int y,int sx,int sy){
	int p=1;
	while(!f[y][p]) p++;
	int inv=mi(f[y][p]);
	for(int i=p;i<=sx+p;++i){
		g[x][i-p]=g[x][i];
		int ed=min(sx,i-p-1);
		for(int j=max(0ll,i-sy);j<=ed;++j){
			(g[x][i-p]+=mod-g[x][j]*f[y][i-j]%mod)%=mod;
		}
		(g[x][i-p]*=inv)%=mod;
	}
	for(int i=sx+1;i<=n;++i) g[x][i]=0;
}

inline void dfs(int x,int fa){
	sz[x]=0;
	g[x][0]=1;
	bool fl=1;
	for(int i=head[x];i;i=nex[i]){
		int y=to[i];
		if(y==fa) continue;
		fl=0;
		dfs(y,x);
		ins(x,y,sz[x],sz[y]);
		sz[x]+=sz[y];
	}
	if(fl){
		f[x][1]=1;
		sz[x]=1;
		return;
	}
	for(int i=head[x];i;i=nex[i]){
		int y=to[i];
		if(y==fa) continue;
		sz[x]-=sz[y];
		del(x,y,sz[x],sz[y]);
		for(int j=1;j<=sz[y];++j){
			if(!f[y][j]) continue;
			n1=f[y][j]*j%mod;
			for(int k=0;k<=sz[x];++k){
				if(!g[x][k]) continue;
				now=n1*g[x][k]%mod*inv[j+k]%mod;
				(h[y]+=now)%=mod;
				(f[x][j]+=now)%=mod;
			}
		}
		ins(x,y,sz[x],sz[y]);
		sz[x]+=sz[y];
	}
	for(int i=n;i;--i) f[x][i]=f[x][i-1];
	f[x][0]=0;
	sz[x]++;
}

signed main(){
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	cin>>sid>>T;
	for(int i=1;i<N;++i) inv[i]=mi(i);
	while(T--){
		cin>>n;
		tot=ans=0;
		for(int i=1;i<=n;++i){
			head[i]=h[i]=0;
			for(int j=0;j<=n;++j) f[i][j]=g[i][j]=0;
		}
		for(int i=1;i<n;++i){
			cin>>x>>y;
			add(x,y),add(y,x);
		}
		dfs(1,0);
		for(int i=2;i<=n;++i) (ans+=(mod+1-h[i])*sz[i]%mod)%=mod;
		cout<<ans<<"\n";
	}
	return 0;
}

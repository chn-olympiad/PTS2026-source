#include<cstdio>
#include<algorithm>
#define ll long long
using namespace std;
const ll mod=998244353;
ll n,m,k,z,x,s,y,maxdep;
ll inv[10005],ans;
ll dp[5005][5005],f[5005][5005],g[5005][5005],sz[5005];
ll tg[10005];
int maxx[5005];
int em,e[10005],nx[10005],lt[5005];
int de[5005],w;
template<typename T>
void read(T &x){
	char ch=getchar();x=0;
	bool fg=0;
	while(ch!='-'&&(ch<'0'||ch>'9')) ch=getchar();
	if(ch=='-') fg=1,ch=getchar();
	while(ch>='0'&&ch<='9')
		x=(x<<3)+(x<<1)+(ch-'0'),ch=getchar();
	x=(fg?-x:x);
	return ;
}
void in(int xx,int yy){
	e[++em]=yy,nx[em]=lt[xx],lt[xx]=em;
	return ;
}
ll mi(ll xx,ll ci){
	if(ci==0) return 1ll;
	ll po=mi(xx,ci>>1);po=po*po%mod;
	return (ci&1?po*xx%mod:po);
}
void dfs(int xx,int fa){
	// maxdep=max(maxdep,s);
	sz[xx]=1,maxx[xx]=0;
	for(int i=lt[xx];i!=0;i=nx[i]){
		if(e[i]==fa) continue;
		// s++;
		dfs(e[i],xx);
		// s--;
		sz[xx]+=sz[e[i]],maxx[xx]=max(maxx[xx],maxx[e[i]]);
	}
	w=0,maxx[xx]++;
	for(int i=lt[xx];i!=0;i=nx[i]){
		if(e[i]==fa) continue;
		de[++w]=e[i];
	}
	if(w==0){
		dp[xx][1]=1;
		return ;
	}
	int cnt=0;
	f[0][0]=1;
	for(int i=1;i<=w;i++){
		for(int j=cnt;j>=0;j--){
			if(f[i-1][j]==0) continue;
			for(int u=1;u<=maxx[de[i]];u++){
				f[i][j+u]=(f[i][j+u]+f[i-1][j]*dp[de[i]][u])%mod;
			}
		}
		cnt+=maxx[de[i]];
	}
	g[w+1][0]=1,cnt=0;
	for(int i=w;i>=1;i--){
		for(int j=0;j<=cnt;j++){
			if(g[i+1][j]==0) continue;
			for(int u=1;u<=maxx[de[i]];u++){
				g[i][j+u]=(g[i][j+u]+g[i+1][j]*dp[de[i]][u])%mod;
			}
		}
		cnt+=maxx[de[i]];
	}
	for(int i=1;i<=w;i++){
		for(int j=0;j<=sz[xx];j++) tg[j]=0;
		for(int u=0;u<=sz[xx];u++){
			if(f[i-1][u]==0) continue;
			for(int v=0;v<=sz[xx];v++){
				if(g[i+1][v]==0) continue;
				tg[u+v]=(tg[u+v]+f[i-1][u]*g[i+1][v])%mod;
			}
		}
		for(int j=0;j<=sz[xx];j++){
			if(tg[j]==0) continue;
			for(int p=1;p<=sz[de[i]];p++){
				if(dp[de[i]][p]==0) continue;
				x=tg[j]*dp[de[i]][p]%mod*inv[j+p]%mod;
				ans=(ans+x*(ll)j%mod*sz[de[i]])%mod;
				dp[xx][p+1]=(dp[xx][p+1]+x*p)%mod;
			}
		}
	}
	for(int i=0;i<=w+1;i++){
		for(int j=0;j<=sz[xx];j++)
			f[i][j]=0,g[i][j]=0;
	}
	return ;
}
int main(){
	//recollector
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	int id,tz;
	read(id),read(tz);
	inv[0]=1;
	for(int i=1;i<=10000;i++) inv[i]=mi(i,mod-2);
	while(tz--){
		ans=0;
		read(n);
		for(int i=1;i<=n;i++) lt[i]=0;
		em=0;
		for(int i=1;i<n;i++){
			read(x),read(y);
			in(x,y),in(y,x);
		}
		for(int i=1;i<=n;i++){
			for(int j=1;j<=n;j++){
				dp[i][j]=0;
			}
		}
		dfs(1,0);
		printf("%lld\n",ans);
	}
	return 0;
}
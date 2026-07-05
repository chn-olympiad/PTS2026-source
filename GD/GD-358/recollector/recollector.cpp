#include<bits/stdc++.h>
using namespace std;
template<typename T>
inline void read(T &x){
	x=0;
	int f=1;
	char ch=getchar();
	while(!isdigit(ch)){
		if(ch=='-') f=-1;
		ch=getchar();
	}
	while(isdigit(ch)) x=(x<<3)+(x<<1)+(ch^48),ch=getchar();
	x*=f;
	return;
}
template<typename T>
inline void write(T x){
	if(x<0) putchar('-'),x=-x;
	if(x>9) write(x/10);
	putchar(x%10+'0'); 
}
typedef long long ll;
typedef pair<int,int> PII;
const int N=5e3+5;
const int mod=998244353;
int n,u,v,f[N][N],g[N],pre[N][N],suf[N][N],cho[N][N][2],Size[N],ans,all,dep[N],inv[N],height[N];
vector<int> G[N],son[N];
inline int fpow(int n,int m){
	int res=1;
	while(m){
		if(m&1) res=1ll*res*n%mod;
		n=1ll*n*n%mod;
		m>>=1;
	}
	return res;
}
#define add(x,y) (x=(x+y)%mod)
void init(int n=5e3){
	for(int i=1;i<=n;i++) inv[i]=fpow(i,mod-2);
}
void dfs(int u,int fa){
	dep[u]=dep[fa]+1;all+=dep[u];
	for(int i=0;i<G[u].size();i++){
		int v=G[u][i];
		if(v==fa) continue;
		dfs(v,u);
		son[u].emplace_back(v);
	}
}
void dfs1(int u){
	if(!son[u].size()) return (void)(height[u]=Size[u]=1,f[u][1]=1);
	int len=son[u].size();
	for(int i=0;i<len;i++) dfs1(son[u][i]);
	cho[0][0][0]=pre[0][0]=suf[len+1][0]=1;
	int ret=0;
	Size[u]=1,height[u]=1;
	for(int i=0;i<len;i++){
		int v=son[u][i];
		for(int j=ret+height[v];j>=0;j--) cho[i+1][j][0]=cho[i+1][j][1]=pre[i+1][j]=0;
		for(int j=ret;j>=0;j--)
			for(int k=height[v];k>=1;k--)
				add(pre[i+1][j+k],1ll*pre[i][j]*f[v][k]%mod);
		for(int j=0;j<=ret;j++)
			for(int k=1;k<=height[v];k++){
				add(cho[i+1][j+k][0],1ll*cho[i][j][0]*f[v][k]%mod);
				add(cho[i+1][j+k][1],1ll*cho[i][j][0]*f[v][k]%mod*k%mod*Size[v]%mod);
				add(cho[i+1][j+k][1],1ll*cho[i][j][1]*f[v][k]%mod);
			}
		Size[u]+=Size[v];
		ret+=height[v];
		height[u]=max(height[u],height[v]+1);
	}
	ret=0;
	for(int i=len-1;i>=0;i--){
		int v=son[u][i];
		for(int j=ret+height[v];j>=0;j--) suf[i+1][j]=0;
		for(int j=ret;j>=0;j--)
			for(int k=height[v];k>=1;k--)
				add(suf[i+1][j+k],1ll*suf[i+2][j]*f[v][k]%mod);
		ret+=height[v];
	}
	int sum=0;
	for(int i=0;i<len;i++){
		int v=son[u][i];
		for(int j=0;j<=ret-height[v];j++) g[j]=0;
		for(int j=0;j<=sum;j++) 
			for(int k=0;k<=ret-height[v]-sum;k++)
				add(g[j+k],1ll*pre[i][j]*suf[i+2][k]%mod);
		for(int j=1;j<=height[v];j++)
			for(int k=0;k<=ret-height[v];k++)
				add(f[u][j+1],1ll*g[k]%mod*f[v][j]%mod*j%mod*inv[j+k]%mod);
		sum+=height[v];	
	}
	for(int i=1;i<=ret;i++) add(ans,1ll*cho[len][i][1]*inv[i]%mod);
}
void solve(){
	read(n);
	for(int i=1;i<n;i++){
		read(u),read(v);
		G[u].emplace_back(v);
		G[v].emplace_back(u);
	}
	int leaf=0;
	for(int i=1;i<=n;i++)
		if(G[i].size()==1) ++leaf;
	if(leaf==n-1){
		write(n-2);
		putchar('\n');
	}
	else{
		all=ans=0;
		dep[0]=-1;
		dfs(1,0);
		dfs1(1);
		write((all-ans+mod)%mod);
		putchar('\n');	
	}
	for(int i=1;i<=n;i++) G[i].clear(),son[i].clear();
	for(int i=0;i<=n;i++)
		for(int j=0;j<=height[i];j++)
			f[i][j]=0;
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	int c=1,T=1;
	read(c);read(T);
	init();
	while(T--) solve();
	return 0;
}

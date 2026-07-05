#include<cstdio>
#include<vector>
typedef long long LL;
const int N=5010;
const LL Mod=998244353;
int n;
LL ans;
std::vector<int> e[N];
int p[N],d[N];
LL inv[N];
LL f[N][N],g[2][N];
inline int read(){
	int x=0,f=1;char ch=getchar();
	while(ch<'0'||ch>'9')ch=='-'?f=0:0,ch=getchar();
	while(ch>='0'&&ch<='9')x=(x<<3)+(x<<1)+(ch^48),ch=getchar();
	return f?x:-x;
}
inline LL add(LL &x,LL y){return (x+=y)>=Mod?x-=Mod:x;}
inline void dfs(int u,int u_f){
	p[u]=1,d[u]=1;
	for(int v:e[u])if(v!=u_f)
		dfs(v,u),p[u]+=p[v],d[u]=std::max(d[u],d[v]+1);
	if(e[u].size()==1&&e[u][0]==u_f)f[u][1]=1;
	int o=1,_=0,s=0;LL t=0;
	for(int v:e[u])if(v!=u_f){
		o=1,s=0,_=0;
		for(int w:e[u])if(w!=v&&w!=u_f){
			if(o)for(int i=1;i<=d[w];++i,o=0)
				g[_^1][i]=f[w][i];
			else for(int i=s;i;--i)for(int j=1;j<=d[w];++j)if(f[w][j])
				add(g[_^1][i+j],g[_][i]*f[w][j]%Mod);
			for(int i=1;i<=s;++i)g[_][i]=0;
			s+=d[w],_^=1;
		}
		if(u!=1&&e[u].size()==2)g[_][0]=1;
		for(int i=1;i<=d[v];++i)if(f[v][i])for(int j=0;j<=s;++j)if(g[_][j]){
			add(f[u][i+1],t=f[v][i]*g[_][j]%Mod*i%Mod*inv[i+j]%Mod);
			add(ans,t*(p[u]-p[v]-1)%Mod);//printf("add %d %d %d %lld\n",v,i,j,t*(p[u]-p[v]-1)%Mod);
		}
		for(int i=0;i<=s;++i)g[0][i]=g[1][i]=0;
	}
//	printf("-- %d %lld\n",u,ans);
//	for(int i=1;i<=p[u];++i)printf("%d %d\n",i,f[u][i]);
}
inline void solve(){
	n=read(),ans=0,p[n]=0;
	for(int i=1,u,v;i<n;++i)
		u=read(),v=read(),e[u].push_back(v),e[v].push_back(u),p[i]=0;
	dfs(1,0);
	printf("%lld\n",ans);
	for(int i=1;i<=n;++i){
		e[i].clear();
		for(int j=1;j<=p[i];++j)f[i][j]=0;
	}
}
int main(){
	freopen("recollector.in","r",stdin),freopen("recollector.out","w",stdout);
	int c=read(),T=read();
	inv[0]=inv[1]=1;
	for(int i=2;i<N;++i)inv[i]=inv[Mod%i]*(Mod-Mod/i)%Mod;
	while(T--)solve();
	return 0;
}
/*
Win@2026SX_Day1#AK!

10:06 小样例
10:10 样例全过！
10:27 优化了以下，感觉有希望过
48～100 pts
*/

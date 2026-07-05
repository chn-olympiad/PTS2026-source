#include<cstdio>
#include<vector>
#include<algorithm>
const int N=1e5+10;
int c,T,n,m;
std::vector<int> e[N];
inline int read(){
	int x=0,f=1;char ch=getchar();
	while(ch<'0'||ch>'9')ch=='-'?f=0:0,ch=getchar();
	while(ch>='0'&&ch<='9')x=(x<<3)+(x<<1)+(ch^48),ch=getchar();
	return f?x:-x;
}
inline void solve1(){
	int R=0,a[4],b[4];
	for(int i=1;i<=n;++i)if(e[i].size()==n-1){
		R=i;
		break;
	}//printf("--%d\n",R);
	m=read();
	for(int _=1,s,t,o1,o2,d,A,B,ans;_<=m;++_){
		s=read(),t=read(),o1=read(),o2=read(),d=read(),A=B=ans=0;
		if(o1){
			a[1]=s,a[2]=t,A=2;
			if(s==t)--A;
			if(s!=R&&t!=R)a[++A]=R;
		}
		else a[A=1]=s;
		if(o2){
			b[1]=s,b[2]=t,B=2;
			if(s==t)--B;
			if(s!=R&&t!=R)b[++B]=R;
		}
		else b[B=1]=t;//printf("%d %d\n",A,B);
		for(int i=1;i<=A;++i)for(int j=1;j<=B;++j)
			ans+=((a[i]==b[j])||((a[i]==R||b[j]==R)&&d>1)||d>2);
		printf("%d\n",ans);
	}
}
const int L=20;
int d[N],lg[N];
int md[N],mdi[N],sd[N],sdi[N];
int dfn[N],tim;
int f[L][N];
inline int dmin(int u,int v){return dfn[u]<dfn[v]?u:v;}
inline void dfs(int u,int u_f){
	md[u]=d[u]=d[u_f]+1,mdi[u]=u,f[0][dfn[u]=++tim]=u_f;
	for(int v:e[u])if(v!=u_f){
		dfs(v,u);
		if(md[u]<md[v])sd[u]=md[u],sdi[u]=mdi[u],md[u]=md[v],mdi[u]=mdi[v];
		else if(sd[u]<md[v])sd[u]=md[v],sdi[u]=mdi[v];
	}
}
inline int LCA(int u,int v){
	if(u==v)return u;
	if((u=dfn[u])>(v=dfn[v]))u^=v^=u^=v;
	int k=lg[v-u];
	return dmin(f[k][u+1],f[k][v-(1<<k)+1]);
}
inline void solve2(){
	for(int i=2;i<=n;++i)lg[i]=lg[i>>1]+1;
	dfs(1,0);
	for(int i=1;i<=lg[n];++i)for(int j=1;j+(1<<i)-1<=n;++j)
		f[i][j]=dmin(f[i-1][j],f[i-1][j+(1<<i-1)]);
	// for(int i=1;i<=n;++i)for(int j=1;j<=n;++j)
	// 	printf("%d %d %d\n",i,j,LCA(i,j));
	m=read();
	for(int _=1,s,t,o1,o2,r,ans,D;_<=m;++_){
		s=read(),t=read(),o1=read(),o2=read(),r=read();
		if(c==2){
			if(!o1&&!o2)printf("%d\n",s==t);
			else if(o1&&o2)printf("%d\n",d[s]+d[t]-d[LCA(s,t)]*2+1);
			else printf("%d\n",1);
		}
		else{
			if(d[s]+d[t]-d[LCA(s,t)]*2+1<=r){
				if(s==t)puts("1");
				else{
					if(d[t]>d[s]){
						puts(md[s]!=md[t]?"0":"1");
					}
					else{
						if(LCA(s,mdi[1])==t)D=d[t]+sd[1]-1;
						else D=d[t]+md[1]-1;
						puts(md[s]-d[t]<=D?"1":"0");
					}
				}
			}
			else puts("0");
		}
	}
}
int main(){
	freopen("industry.in","r",stdin),freopen("industry.out","w",stdout);
	c=read(),n=read();
	for(int i=1,u,v;i<n;++i)
		u=read(),v=read(),e[u].push_back(v),e[v].push_back(u);
	if(c==1)solve1();
	else solve2();
	return 0;
}
/*
12:31 8 pts
*/
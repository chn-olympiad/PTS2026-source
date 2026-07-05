#include<bits/stdc++.h>
using namespace std;
const int maxn=2e5+3;
inline int read(){
	int res=0;
	char c;c=getchar();
	while(c<'0'||c>'9')c=getchar();
	while(c>='0'&&c<='9'){
		res=res*10+c-'0';
		c=getchar();
	}
	return res;
}
int c,n,m;
int first[maxn],nxt[maxn<<1],to[maxn<<1],tot;
void add(int x,int y){
	nxt[++tot]=first[x];first[x]=tot;to[tot]=y;
}
int val[maxn],com[maxn],f[2003][2003];
int ff[maxn][21],dep[maxn];
void dfs(int u,int fa){
	val[u]=1;
	dep[u]=dep[fa]+1;
	for(int i=1;i<=20;i++){
		ff[u][i]=ff[ff[u][i-1]][i-1];
	}
	for(int i=first[u];i;i=nxt[i]){
		int v=to[i];
		if(v==fa)continue;
		ff[v][0]=u;
		dfs(v,u);
		val[u]=max(val[u],val[v]+1);
	}
	com[u]=val[u];
}
int lca(int x,int y){
	if(dep[x]<dep[y])swap(x,y);
	for(int i=20;i>=0;i--){
		if(dep[ff[x][i]]>=dep[y])x=ff[x][i];
	}
	if(x==y)return x;
	for(int i=20;i>=0;i--){
		if(ff[x][i]!=ff[y][i]){
			x=ff[x][i],y=ff[y][i];
		}
	}
	return ff[x][0];
}
int px[maxn],py[maxn],lx,ly;
void init(int s,int t,int ox,int oy){
	lx=0,ly=0;
	int par=lca(s,t);
	if(!ox)px[++lx]=s;
	else{
		int u=s,v=t;
		px[++lx]=s;
		while(u!=par){
			u=ff[u][0];
			px[++lx]=u;
		}
		while(v!=par){
			px[++lx]=v;
			v=ff[v][0];
		}
	}
	if(!oy)py[++ly]=t;
	else{
		int u=s,v=t;
		py[++ly]=s;
		while(u!=par){
			u=ff[u][0];
			py[++ly]=u;
		}
		while(v!=par){
			py[++ly]=v;
			v=ff[v][0];
		}
	}
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	c=read(),n=read();
	for(int i=1;i<n;i++){
		int u,v;
		u=read(),v=read(); 
		add(u,v);add(v,u);
	}
	for(int i=1;i<=n;i++){
		dfs(i,0);
		sort(val+1,val+1+n);
		int len=unique(val+1,val+1+n)-val-1;
		for(int j=1;j<=n;j++){
			f[i][j]=lower_bound(val+1,val+1+len,com[j])-val;
			f[i][j]=len-f[i][j]+1;
		}
	}
	m=read();
	for(int i=1;i<=m;i++){
		int s,t,ox,oy,r;
		s=read(),t=read(),ox=read(),oy=read(),r=read();
		int ans=0;
		init(s,t,ox,oy);
		for(int i=1;i<=lx;i++){
			for(int j=1;j<=ly;j++){
				if(f[px[i]][py[j]]<=r)ans++;
			}
		}
		cout<<ans<<endl;
	}
	fclose(stdin);
	fclose(stdout);
	return 0;
} 

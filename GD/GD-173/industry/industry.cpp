#include<bits/stdc++.h>
using namespace std;
namespace IO{
	template<typename T>void read(T &x){short f=1;x=0;char ch=getchar();
	while(ch<'0'||ch>'9'){if(ch=='-')f=-1;ch=getchar();}
	while(ch>='0'&&ch<='9') x=(x<<3)+(x<<1)+(ch-'0'),ch=getchar();x*=f;return;}
	template<typename T>void out_(T x){if(x>9) out_(x/10);putchar(x%10+'0');return;}
	template<typename T>void out(T x){if(x<0) putchar('-'),x=-x;out_(x),putchar(' ');return;}
	void endl(){putchar('\n');return;}
}using namespace IO;
const int N=1e6+5;
int c,n,q,deg[N],f[N][20],dep[N],Fa[N];
int e[N],ls[N],nx[N],em;
void insert(int x,int y){
	e[++em]=y,nx[em]=ls[x],ls[x]=em;
	return;
}
struct node{
	int s,t,ox,oy,r;
}a[N];
int cf(int x,int y,int rt){
	if(x==rt){
		if(y==rt) return 1;
		return 2;
	}
	if(y==x) return 1;
	if(y==rt) return 2;
	return 3; 
}
void dfs(int x,int fa){
	dep[x]=dep[fa]+1;
	f[x][0]=fa;
	for(int i=1;f[f[x][i-1]][i-1];i++) f[x][i]=f[f[x][i-1]][i-1];
	for(int i=ls[x];i;i=nx[i]){
		int u=e[i];
		if(u==fa) continue;
		dfs(u,x);
	}
	return;
}
int lca(int x,int y){
	if(dep[x]<dep[y]) swap(x,y);
	for(int i=19;i>=0;i--)
		if(dep[f[x][i]]>=dep[y]) x=f[x][i];
	if(x==y) return x;
	for(int i=19;i>=0;i--)
		if(f[x][i]!=f[y][i]) x=f[x][i],y=f[y][i];
	return f[x][0];
}
int dis(int x,int y){
	int t=lca(x,y);
	return dep[x]+dep[y]-2*dep[t];
}
int dist[N];
void dfs1(int x,int fa){
	Fa[x]=fa;
	dist[x]=0;
	for(int i=ls[x];i;i=nx[i]){
		int u=e[i];
		if(u==fa) continue;
		dfs1(u,x);
		dist[x]=max(dist[u]+1,dist[x]);
	}
	return;
}
void dfs2(int x,int fa,vector<int> &now){
	now.push_back(x);
	for(int i=ls[x];i;i=nx[i]){
		int u=e[i];
		if(u==fa) continue;
		dfs2(u,x,now);
	}
	return;
} 
int re[2005][2005],bz[2005][2005];
int f1[2005];vector<int>g1[2005];
int f2[2005];vector<int>g2[2005];
int cmp(int x,int y);
bool Cmp(int x,int y){
	int tx=cmp(x,y);
	if(tx==-1) return 0;
	return tx;
}
int cmp(int x,int y){
	if(bz[x][y]) return re[x][y];
	bz[x][y]=1;
	if(dist[x]!=dist[y]) return dist[x]>dist[y];
	vector<int>a,b;
	if(!f1[x]){
		f1[x]=1;
		for(int i=ls[x];i;i=nx[i]){
			int u=e[i];
			if(u==Fa[x]) continue;
			dfs2(u,x,a);
		}
		for(int i=0;i<a.size();i++)
			for(int j=0;j<a.size()-1;j++)
				if(cmp(a[j],a[j+1])!=1) swap(a[j],a[j+1]); 
		g1[x]=a;
	}
	else a=g1[x];
	if(!f2[y]){
		for(int i=ls[y];i;i=nx[i]){
			int u=e[i];
			if(u==Fa[y]) continue;
			dfs2(u,y,b);
		}
		for(int i=0;i<b.size();i++)
			for(int j=0;j<b.size()-1;j++)
				if(cmp(b[j],b[j+1])!=1) swap(b[j],b[j+1]); 
		g2[y]=b;
	}
	else b=g2[y];
	int l=min((int)a.size(),(int)b.size());
	for(int i=0;i<l;i++){
		if(cmp(a[i],b[i])==1) return re[x][y]=1;
		else if(cmp(b[i],a[i])==0) return re[x][y]=0;
	}
	if((int)a.size()!=(int)b.size()) return re[x][y]=(a.size()>b.size());
	return re[x][y]=-1;
}
int id[N];
signed main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	read(c),read(n);
	for(int i=1;i<n;i++){
		int x,y;
		read(x),read(y);
		deg[x]++,deg[y]++;
		insert(x,y),insert(y,x);
	}
	dfs(1,0);
	read(q);
	for(int i=1;i<=q;i++){
		read(a[i].s),read(a[i].t),read(a[i].ox),read(a[i].oy),read(a[i].r);
	}
	if(c==1){
		int rt=0;
		for(int i=1;i<=n;i++) 
			if(deg[i]==n-1){
				rt=i;
				break;
			}
		for(int i=1;i<=q;i++){
			vector<int>tmp1;
			vector<int>tmp2;
			int ans=0;
			if(a[i].ox==0) tmp1.push_back(a[i].s);
			else{
				if(a[i].s==rt){
					tmp1.push_back(a[i].s); 
					if(a[i].t!=rt) tmp1.push_back(a[i].t);
				}
				else{
					tmp1.push_back(a[i].s);
					tmp1.push_back(rt);
					if(a[i].t!=rt) tmp1.push_back(a[i].t);
				}
			}
			if(a[i].oy==0) tmp2.push_back(a[i].t);
			else{
				if(a[i].s==rt){
					tmp2.push_back(a[i].s); 
					if(a[i].t!=rt) tmp2.push_back(a[i].t);
				}
				else{
					tmp2.push_back(a[i].s);
					tmp2.push_back(rt);
					if(a[i].t!=rt) tmp2.push_back(a[i].t);
				}
			}
			for(int j=0;j<tmp1.size();j++) 
				for(int k=0;k<tmp2.size();k++)
					ans+=(cf(tmp1[j],tmp2[k],rt)<=a[i].r);
			out_(ans),endl();
		}		
	}
	else if(c==2){
		for(int i=1;i<=q;i++){
			if(a[i].ox==0&&a[i].oy==0) out_(a[i].s==a[i].t),endl();
			else if(a[i].ox==0) out_(1),endl();
			else if(a[i].oy==0) out_(1),endl();
			else out_(dis(a[i].s,a[i].t)+1),endl();
		}
	}
	else{
		for(int i=1;i<=q;i++){
			int x=a[i].s,y=a[i].t;
			dfs1(x,0);
			int res=0,res1=1;
			for(int j=1;j<=n;j++){
				if(dist[y]<=dist[j]) res++;
				if(dist[y]<dist[j]) res1++;
			}
			if(res<=a[i].r) out_(1),endl();
			else if(res1>a[i].r) out_(0),endl();
			else{
				int pos=1;
				for(int j=1;j<=n;j++)
					if(cmp(j,y)==1) pos++;
				if(pos<=a[i].r) out_(1),endl();
				else out_(0),endl();
			}
		}		
	}
	return 0;
} 

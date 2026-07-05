#include<bits/stdc++.h>
#define mid ((l+r)>>1)
#define rs ((k<<1)|1)
using namespace std;
const int N=8e5+5;
const int M=2e3+5;
#define ls (k<<1)
int read(){
	int x=0,f=1;
	char c=getchar();
	while(!isdigit(c)){
		if(c=='-')
			f=-1;
		c=getchar(); 
	}while(isdigit(c)){
		x=(x<<1)+(x<<3)+(c^48);
		c=getchar();
	}return x*f;
}void write(int x){
	if(x<0)
		putchar('-'),x=-x;
	if(x<10)
		putchar(x+'0');
	else
		write(x/10),putchar(x%10+'0');
	return;
}int CNT,h[N],to[N],nxt[N];
void add(int a,int b){
	nxt[++CNT]=h[a];
	to[CNT]=b;
	h[a]=CNT;
}struct Node{
	int dep,siz,id;
}vec[M];
bool cmp(Node a,Node b){
	if(a.dep!=b.dep)
		return a.dep<b.dep;
	return a.siz<b.siz;
}int CUR;
bool used[N];
int siz[N],dep[N];
void dfs(int u,int f){
	siz[u]=1;
	dep[u]=dep[f]+1;
	for(int i=h[u];i;i=nxt[i]){
		int v=to[i];
		if(v==f)
			continue;
		dfs(v,u);
		siz[u]+=siz[v];
		if(!used[v])
			vec[++CUR].dep=dep[v],
			vec[CUR].siz=siz[v],
			vec[CUR].id=v,
			used[v]=1;
	}return;
}int fa[N],son[N];
void dfs1(int u,int f){
	fa[u]=f;
	siz[u]=1;
	dep[u]=dep[f]+1;
	for(int i=h[u];i;i=nxt[i]){
		int v=to[i];
		if(v!=f){
			dfs1(v,u);
			siz[u]+=siz[v];
			if(siz[v]>siz[son[u]])
				son[u]=v;
		}
	}return;
}int cur,seg[N];
int idx[N],top[N];
void dfs2(int u,int t){
	top[u]=t;
	idx[u]=++cur;
	if(!son[u])
		return;
	dfs2(son[u],t);
	for(int i=h[u];i;i=nxt[i])
		if(to[i]!=son[u]&&to[i]!=fa[u])
			dfs2(to[i],to[i]);
}int tree[N];
void pushup(int k){
	tree[k]=tree[ls]+tree[rs];
}void build(int k,int l,int r){
	if(l==r){
		tree[k]=1;
		return;
	}build(ls,l,mid),build(rs,mid+1,r),pushup(k);
}int query(int k,int l,int r,int x,int y){
	if(l>=x&&r<=y)
		return tree[k];
	int ans=0;
	if(x<=mid)
		ans+=query(ls,l,mid,x,y);
	if(mid<y)
		ans+=query(rs,mid+1,r,x,y);
	return ans;
}int c,n,u,v,m;
int s,t,ox,oy,r;
int pathsum(int x,int y){
	int sum=0,ans=0;
	while(top[x]!=top[y]){
		if(dep[top[x]]<dep[top[y]])
			swap(x,y);
		ans=query(1,1,n,idx[top[x]],idx[x]);
		sum+=ans;
		x=fa[top[x]];
	}if(dep[x]>dep[y])
		swap(x,y);
	sum+=query(1,1,n,idx[x],idx[y]);
	return sum;
}int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	c=read(),n=read();
	for(int i=1;i<n;++i)
		u=read(),v=read(),add(u,v),add(v,u);
	m=read();
	if(c==2){
		dfs1(1,0);
		dfs2(1,1);
		build(1,1,n);
		for(int i=1;i<=m;++i){
			int ans=0;
			s=read(),t=read();
			ox=read(),oy=read(),r=read();
			if(oy==0&&ox==0){
				if(s==t)
					ans=1;
			}else if(ox==0||oy==0)
				ans=1;
			else if(ox==1&&oy==1)
				ans=pathsum(t,s);
			write(ans),putchar('\n');
		}
	}else{
		for(int i=1;i<=m;++i){
			CUR=0;
			int ans=0;
			s=read(),t=read();
			ox=read(),oy=read(),r=read();
			if(s==t)
				ans=1;
			int cnt=r-1;
			for(int i=1;i<=n;++i)
				used[i]=dep[i]=siz[i]=0;
			dfs(s,0);
			sort(vec+1,vec+1+CUR,cmp);
			for(int i=1;i<=CUR;++i){
				if((vec[i].dep!=vec[i-1].dep||vec[i].siz!=vec[i-1].siz)&&i!=1)
					--cnt;
				if(cnt==0)
					break;
				if(vec[i].id==t)
					ans=1;
			}write(ans),putchar('\n');
		}
	}return 0;
}

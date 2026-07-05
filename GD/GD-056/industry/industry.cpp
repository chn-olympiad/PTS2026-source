#include<bits/stdc++.h>
#define pii pair<int,int>
#define fi first
#define se second
#define MP make_pair
#define ep emplace
#define eb emplace_back
#define SZ(x) (int)x.size()
#define ALL(x) x.begin(),x.end()
#define rep(i,j,k) for(int i=j;i<=k;i++)
#define per(i,j,k) for(int i=j;i>=k;i--) 
typedef long long ll;
using namespace std;
bool Mbe;

template<typename T>void chkmax(T&x,T y){if(x<y)x=y;}
template<typename T>void chkmin(T&x,T y){if(y<x)x=y;}
int read(){
	int s=0;
	char c=getchar();
	while(c<'0'||c>'9')c=getchar();
	while(c>='0'&&c<='9')s=s*10+c-'0',c=getchar();
	return s;
}
const int N=100005;
int n,m,C;
vector<int>e[N];
void Sub1(){
	int rt=0;
	rep(i,1,n)if(SZ(e[i])==n-1)rt=i;
	rep(i,1,m){
		int s=read(),t=read(),ox=read(),oy=read(),r=read();
		vector<int>vx,vy;
		if(ox){
			vx.eb(s);
			if(s!=t)vx.eb(t);
			if(s!=rt&&t!=rt&&s!=t)vx.eb(rt);
		}else vx.eb(s);
		if(oy){
			vy.eb(s);
			if(s!=t)vy.eb(t);
			if(s!=rt&&t!=rt&&s!=t)vy.eb(rt);
		}else vy.eb(t);
		int res=0;
		for(int x:vx)for(int y:vy){
			if(x==rt){
				if(y==rt)res++;
				else res+=r>1;
			}else{
				if(y==x)res++;
				else if(y==rt)res+=r>1;
				else res+=r>2;
			}
		}
		printf("%d\n",res);
	}
}
int fa[N][20],dep[N];
void dfs(int u,int fat){
	dep[u]=dep[fat]+1,fa[u][0]=fat;
	rep(i,1,18)fa[u][i]=fa[fa[u][i-1]][i-1];
	for(int v:e[u])if(v!=fat)dfs(v,u);
}
int LCA(int u,int v){
	if(dep[u]<dep[v])swap(u,v);
	per(i,18,0)if(dep[fa[u][i]]>=dep[v])u=fa[u][i];
	if(u==v)return u;
	per(i,18,0)if(fa[u][i]!=fa[v][i])u=fa[u][i],v=fa[v][i];
	return fa[u][0];
}
int DIS(int u,int v){
	return dep[u]+dep[v]-2*dep[LCA(u,v)];
}
void Sub2(){
	dfs(1,0);
	rep(i,1,m){
		int s=read(),t=read(),ox=read(),oy=read();read();
		if(!ox&&!oy&&s!=t)printf("0\n");
		else if(ox&&oy)printf("%d\n",DIS(s,t)+1);
		else printf("1\n");
	}
}
int mxd[N],pa[N];
vector<int>son[N];
int dfs6(int u,int v){
	if(u==v)return 0;
	if(mxd[u]>mxd[v])return 1;
	if(mxd[u]<mxd[v])return -1;
	int cu=0,cv=0;
	int szu=SZ(son[u]),szv=SZ(son[v]);
	while(cu<szu&&cv<szv){
		if(son[u][cu]==pa[u]){
			cu++;
			continue;
		}
		if(son[v][cv]==pa[v]){
			cv++;
			continue;
		}
		int x=dfs6(son[u][cu++],son[v][cv++]);
		if(x)return x;
	}
	if(cu<szu&&son[u][cu]==pa[u])cu++;
	if(cv<szv&&son[v][cv]==pa[v])cv++;
	if(cu<szu)return 1;
	if(cv<szv)return -1;
	return 0;
}
void dfs5(int u,int fat){
	mxd[u]=0,son[u].clear(),pa[u]=fat;
	for(int v:e[u])if(v!=fat){
		dfs5(v,u),son[u].eb(v);
		chkmax(mxd[u],mxd[v]+1);
	}
	sort(ALL(son[u]),[](int x,int y){return dfs6(x,y)>=0;});
}
mt19937 rnd(time(0));
struct node{
	int ls,rs,val,pri,sz;
}tr[N];
void pushup(int u){
	tr[u].sz=tr[tr[u].ls].sz+tr[tr[u].rs].sz+1;
}
int merge(int u,int v){
	if(!u||!v)return u|v;
	if(tr[u].pri>tr[v].pri)return tr[u].rs=merge(tr[u].rs,v),pushup(u),u;
	else return tr[v].ls=merge(u,tr[v].ls),pushup(v),v;
}
void split1(int u,int k,int&l,int&r){
	if(!u)return l=r=0,void();
	if(dfs6(u,k)==1)l=u,split1(tr[u].rs,k,tr[l].rs,r);
	else r=u,split1(tr[u].ls,k,l,tr[r].ls);
	pushup(u);
}
void split2(int u,int k,int&l,int&r){
	if(!u)return l=r=0,void();
	if(dfs6(u,k)==1||(dfs6(u,k)==0&&u<k))l=u,split2(tr[u].rs,k,tr[l].rs,r);
	else r=u,split2(tr[u].ls,k,l,tr[r].ls);
	pushup(u);
}
void split3(int u,int k,int&l,int&r){
	if(!u)return l=r=0,void();
	if(tr[tr[u].ls].sz>=k)r=u,split3(tr[u].ls,k,l,tr[r].ls);
	else l=u,split3(tr[u].rs,k-tr[tr[u].ls].sz-1,tr[l].rs,r);
	pushup(u);
}
int rt;
void ins(int u){
	int x,y;
	split2(rt,u,x,y);
	rt=merge(merge(x,u),y);
}
void del(int u){
	int x,y,z;
	split2(rt,u,x,y);
	split3(y,1,y,z);
	rt=merge(x,z);
}
vector<pair<pii,int>>qry[N];
int ans[N],tot;
void dfs7(int u,int fat,int ud){
//	fprintf(stderr,"(%d %d %d)\n",u,fat,ud);
	for(auto&it:qry[u]){
		int v=it.fi.fi,r=it.fi.se,id=it.se;
		int x,y;
		split1(rt,v,x,y);
		ans[id]=tr[x].sz+1<=r;
		rt=merge(x,y);
	}
	for(int v:e[u])if(v!=fat){
		del(u),del(v);
		int pud=mxd[u],pvd=mxd[v];
		son[v].eb(u),pa[v]=0,pa[u]=v;
		mxd[u]=ud;
		for(int vv:e[u])if(vv!=v)chkmax(mxd[u],mxd[vv]+1);
		chkmax(mxd[v],mxd[u]+1);
		sort(ALL(son[v]),[](int x,int y){return dfs6(x,y)>=0;});
		ins(u),ins(v);
		
		dfs7(v,u,mxd[u]+1);
		
		del(u),del(v);
		pa[v]=u,pa[u]=fa[u][0];
		mxd[u]=pud,mxd[v]=pvd;
		ins(u),ins(v);
	}
}
void Sub5(){
	dfs5(1,0);
	rep(i,1,m){
		int s=read(),t=read();read(),read();
		int r=read();
		qry[s].eb(MP(MP(t,r),i));
	}
	rep(i,1,n)tr[i]=node{0,0,i,(int)rnd(),1},ins(i);
//	cout<<tr[rt].sz<<"WTF\n";
	dfs7(1,0,0);
	rep(i,1,m)printf("%d\n",ans[i]);
}

bool Med;
signed main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
//	freopen("industry13.in","r",stdin);
//	freopen("my.out","w",stdout);
	fprintf(stderr,"%.3lfMb\n",(&Mbe-&Med)/1024./1024.);
	C=read(),n=read();
	rep(i,1,n-1){
		int u=read(),v=read();
		e[u].eb(v),e[v].eb(u);
	}
	m=read();
	if(C==1)Sub1();
	else if(C==2)Sub2();
	else Sub5();
	return 0;
}

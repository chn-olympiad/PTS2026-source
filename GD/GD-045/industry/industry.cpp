#include<algorithm>
#include<iostream>
#include<assert.h>
#include<cstring>
#include<cstdlib>
#include<vector>
#include<cstdio>
#include<bitset>
#include<queue>
#include<ctime>
#include<cmath>
#include<set>
#include<map>
#define infile(filename) freopen(filename".in","r",stdin)
#define outfile(filename) freopen(filename".out","w",stdout)
#define usefile(filename) infile(filename),outfile(filename)
using namespace std; typedef long long ll; typedef unsigned long long ull;
inline char gc() { static const int BUF=1<<20; static char ch[BUF]={},*l=ch,*r=ch; return (l==r&&(r=(l=ch)+fread(ch,1,BUF,stdin),l==r))?EOF:*l++; }
template <typename T> void read(T &a) { static char ch,fushu; a=fushu=0; do ch=gc(); while(ch!='-'&&(ch<48||ch>57)); if(ch=='-') fushu=1,ch=gc(); do a=(a<<1)+(a<<3)+(ch^48),ch=gc(); while(ch>47&&ch<58); if(fushu) a=-a; return ; }
template <typename T,typename ...Args> void read(T &a,Args &...args) { read(a),read(args...); }
template <typename T> void ckmax(T &a,T b) { if(a<b) a=b; }
template <typename T> void ckmin(T &a,T b) { if(b<a) a=b; }
const int N=100099,LogN=19;
bool ST;
int TID,n,q; vector<int> G[N];
int dfn[N]={},tdfn=0,d[N]={},fa[N]={},sz[N]={},deep[N]={};
int minn[N][LogN]={};
int depmin(int x,int y) { return deep[x]<deep[y]?x:y; }
int lca(int x,int y) {
	if(x==y) return x;
	if(dfn[x]>dfn[y]) swap(x,y);
	int k=__lg(dfn[y]-dfn[x]);
	return fa[depmin(minn[dfn[x]+1][k],minn[dfn[y]-(1<<k)+1][k])];
}
void initlca() {
	/* must have inited: fa, dfn, deep */
	int i,j;
	for(i=1;i<=n;++i) minn[dfn[i]][0]=i;
	for(j=1;(1<<j)<=n;++j)
		for(i=1;i+(1<<j)-1<=n;++i)
			minn[i][j]=depmin(minn[i][j-1],minn[i+(1<<j-1)][j-1]);
	return ;
}
int dis(int x,int y) { return deep[x]+deep[y]-2*deep[lca(x,y)]; }
namespace taskBF {
	int h[N*2]={},p[N*2]={},tp,vl[N*2]={},tvl=0,use[N]={};
	vector<int> H[2*N]; int ans[N]={},tr[N*2]={};
	struct ASK { int x,r,id; }; vector<ASK> ask[N];
	void setup(int x) {
		h[x]=1,d[dfn[x]=++tdfn]=x,sz[x]=1;
		for(auto y:G[x]) if(y!=fa[x])
			fa[y]=x,setup(y),ckmax(h[x],h[y]+1),sz[x]+=sz[y];
		return ;
	}
	void setup2(int x) {
		int maxn=0,maxp=0,secn=0;
		for(auto y:G[x]) if(y!=fa[x]) {
			if(maxn<h[y]) secn=maxn,maxn=h[y],maxp=y;
			else ckmax(secn,h[y]);
		}
		for(auto y:G[x]) if(y!=fa[x]) {
			if(y==maxp) h[y+n]=max(h[x+n],secn)+1;
			else h[y+n]=max(h[x+n],maxn)+1;
			setup2(y);
		}
		return ;
	}
	void add(int x,int v) { while(x) tr[x]+=v,x-=x&-x; return ; }
	int get(int x) { int rey=0; while(x<=tvl+1) rey+=tr[x],x+=x&-x; return rey; }
	void dfs(int x) {
		add(use[x],-1),use[x]=tvl+1,add(use[x],1);
		for(auto q:ask[x])
			ans[q.id]=(1+get(use[q.x]+1))<=q.r;
		for(auto y:G[x]) if(y!=fa[x]) {
			add(use[x],-1),use[x]=vl[y+n],add(use[x],1);
			dfs(y);
		}
		add(use[x],-1),use[x]=vl[x],add(use[x],1);
		return ;
	}
	void solve() {
		int i,j,k,x;
		setup(1),setup2(1);
		for(i=1;i<=n;++i) p[++tp]=i;
		for(i=2;i<=n;++i) p[++tp]=i+n;
		sort(p+1,p+1+tp,[&](int x,int y){return h[x]<h[y];});
		for(i=1;i<=tp;i=j+1) {
			j=i; while(j<tp&&h[p[j+1]]==h[p[i]]) ++j;
			for(k=i;x=p[k],k<=j;++k) {
				if(x<=n) {
					for(auto v:G[x]) if(v!=fa[x])
						H[x].push_back(vl[v]);
				} else {
					for(auto v:G[fa[x-n]]) if(v!=fa[fa[x-n]]&&v!=x-n)
						H[x].push_back(vl[v]);
					if(fa[x-n]!=1) H[x].push_back(vl[fa[x-n]]);
				}
				sort(H[x].begin(),H[x].end(),greater<int>());
			}
			sort(p+i,p+j+1,[&](int x,int y){
				int i;
				for(i=0;i<min(H[x].size(),H[y].size());++i)
					if(H[x][i]!=H[y][i])
						return H[x][i]<H[y][i];
				return H[x].size()<H[y].size();
			});
			for(k=i;k<=j;++k)
				if(k>i&&H[p[k-1]]==H[p[k]]) vl[p[k]]=tvl;
				else vl[p[k]]=++tvl;
			for(k=i;k<=j;++k) vector<int>().swap(H[p[k]]);
		}
		// printf("vl: "); for(i=1;i<=n+n;++i) printf("%d ",vl[i]); printf("\n");
		int s,t,ox,oy,r;
		for(i=1;i<=q;++i) read(s,t,ox,oy,r),ask[s].push_back((ASK){t,r,i});
		for(i=1;i<=n;++i) use[i]=vl[i],add(use[i],1);
		dfs(1);
		for(i=1;i<=q;++i) printf("%d\n",ans[i]);
		return ;
	}
}
namespace task1 {
	void solve() {
		int rt=0,i,s,t,ox,oy,r,gt,ans=0; vector<int> X,Y,path;
		for(i=1;i<=n;++i) if(G[i].size()==n-1) rt=i;
		loop : --q;
		read(s,t,ox,oy,r);
		if(s==t) path=vector<int>{s};
		else if(s==rt||t==rt) path=vector<int>{s,t};
		else path=vector<int>{s,t,rt};
		if(ox==0) X=vector<int>{s};
		else X=path;
		if(oy==0) Y=vector<int>{t};
		else Y=path;
		ans=0;
		for(auto x:X) for(auto y:Y) {
			if(x==y) gt=1;
			else if(x==rt) gt=2;
			else {
				if(y==rt) gt=2;
				else gt=3;
			}
			ans+=gt<=r;
		}
		printf("%d\n",ans);
		if(q) goto loop;
		return ;
	}
}
namespace task2 {
	void setup(int x) {
		d[dfn[x]=++tdfn]=x,sz[x]=1;
		for(auto y:G[x]) if(y!=fa[x])
			fa[y]=x,deep[y]=deep[x]+1,setup(y),sz[x]+=sz[y];
	}
	void solve() {
		int i,s,t,ox,oy,r,gt;
		setup(1);
		initlca();
		loop : --q;
		read(s,t,ox,oy,r);
		if(ox==0&&oy==0) gt=s==t;
		else if(ox==1&&oy==1) gt=dis(s,t)+1;
		else gt=1;
		printf("%d\n",gt);
		if(q) goto loop;
		return ;
	}
}
bool ED;
int main()
{
	usefile("industry");
	// cerr<<"Use memory: "<<((&ED)-(&ST))/1048576.0<<"MiB"<<endl;
	int i,x,y;
	read(TID,n);
	for(i=1;i<n;++i) read(x,y),
		G[x].push_back(y),
		G[y].push_back(x);
	read(q);
	if(TID==1) {
		task1::solve();
	} else if(TID==2) {
		task2::solve();
	} else {
		taskBF::solve();
	}
	// cerr<<"Use time: "<<(double)clock()/CLOCKS_PER_SEC*1000.0<<"ms"<<endl;
	return 0;
}
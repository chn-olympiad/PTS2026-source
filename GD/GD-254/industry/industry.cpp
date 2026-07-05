#include<bits/stdc++.h>
#define rd read()
using namespace std;
inline int read(){
	int x=0,s=1,ch=getchar();
	while((ch<'0'||ch>'9')&&ch!='-')ch=getchar();
	if(ch=='-')s=-1,ch=getchar();
	while(ch>='0'&&ch<='9')x=x*10+(ch^48),ch=getchar();
	return s*x;
}
const int N=100005,B=0;
int c,n,m,cnt,h[N],dep[N],fr[N],F[N],ans[N],d[N];
vector<int> v[N],g[N],pos;
int T[N],R[N];bitset<N> is;
inline void dfs(int x,int f){
	F[x]=f,dep[x]=dep[f]+1,d[++cnt]=x;
	for(int i:v[x])if(i!=f)dfs(i,x);
}
inline int LCA(int x,int y){
	while(x!=y)dep[x]<dep[y]?y=F[y]:x=F[x];
	return x;
}
vector<int> son[N];
int nw[N],sa[N],rk[N];
inline int cmp(int x,int y){
	if(h[x]!=h[y])
		if(h[x]>h[y])return 1;
		else return -1;
	int sz=min(son[x].size(),son[y].size());
	for(int i=0;i<sz;++i){
		int op=cmp(son[x][i],son[y][i]);
		if(op)return op;
	}
	if(son[x].size()==son[y].size())return 0;
	if(son[x].size()<son[y].size())return -1;
	if(son[x].size()>son[y].size())return 1;
}
inline bool Cmp(int x,int y){
	if(!is[x]&&!is[y])return rk[x]<rk[y];
	return cmp(x,y)>0;
}
inline void DFS(int x,int f){
	if(fr[x]==f)return;
	fr[x]=f,son[x].clear(),is[x]=1;
	if(!is[x])pos.push_back(x);
	h[x]=0;
	for(int i:v[x])if(i!=f)
		son[x].push_back(i),DFS(i,x),h[x]=max(h[i]+1,h[x]);
	sort(son[x].begin(),son[x].end(),Cmp);
}
inline void init(int rt){
	DFS(rt,0),stable_sort(sa+1,sa+n+1,Cmp),rk[sa[1]]=1;
	for(int i=2;i<=n;++i)
		if(!cmp(sa[i],sa[i-1]))rk[sa[i]]=rk[sa[i-1]];
		else rk[sa[i]]=i;
	for(int i:pos)is[i]=0;pos.clear();
}
signed main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	c=rd,n=rd;
	for(int i=1;i<=n;++i)fr[i]=-1,sa[i]=i;
	for(int i=1,x,y;i<n;++i)
		x=rd,y=rd,v[x].push_back(y),v[y].push_back(x);
	dfs(1,0),m=rd;
	if(c==2){
		for(int i=1,s,t,ox,oy,r;i<=m;++i){
			s=rd,t=rd,ox=rd,oy=rd,r=rd;
			if(!ox&&!oy)cout<<(s==t)<<'\n';
			else if(!ox||!oy)cout<<1<<'\n';
			else if(ox&&oy)cout<<dep[s]+dep[t]-2*dep[LCA(s,t)]+1<<'\n';
		}
		return 0;
	}
	for(int i=1,s;i<=m;++i)
		s=rd,T[i]=rd,rd,rd,R[i]=rd,g[s].push_back(i);
	for(int i=1;i<=n;++i){
		int I=d[i];if(!g[I].size())continue;init(I);
		for(int id:g[I])ans[id]=(rk[T[id]]<=R[id]);
	}
	for(int i=1;i<=m;++i)cout<<ans[i]<<'\n';return 0;
}

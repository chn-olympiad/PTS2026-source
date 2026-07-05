#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;
const int N=1e5+10,lgN=20;
int c,n,q,x,y,ox,oy,r,dep[N],dfn[N],id[N],fa[N],sz[N],tot;
vector<int>e[N];
struct STtable{
	int st[lgN][N],lg[N];
	inline int Mymin(const int u,const int v){return dep[u]<dep[v]?u:v;}
	inline void init(int num[]){
		for(int i=2;i<=n;++i)lg[i]=lg[i>>1]+1;
		for(int i=1;i<=n;++i)st[0][i]=num[i];
		for(int i=0;i<lg[n];++i)
			for(int j=1;j+(1<<i)<=n;++j)
				st[i+1][j]=Mymin(st[i][j],st[i][j+(1<<i)]);
	}
	inline int qmin(const int l,const int r){
		static int tmp;tmp=lg[r-l+1];
		return Mymin(st[tmp][l],st[tmp][r-(1<<tmp)+1]);
	}
}st;
inline int lca(const int u,const int v){return u==v?u:fa[dfn[u]<dfn[v]?st.qmin(dfn[u]+1,dfn[v]):st.qmin(dfn[v]+1,dfn[u])];}
inline int dis(const int u,const int v){return dep[u]+dep[v]-(dep[lca(u,v)]<<1)+1;}
inline void dfs(const int u){
	dfn[u]=++tot,id[tot]=u,sz[u]=1;
	for(int v:e[u])if(v!=fa[u])fa[v]=u,dep[v]=dep[u]+1,dfs(v),sz[u]+=sz[v];
}
namespace SP{
	int rt=0;
	inline void Pre(){for(int i=1;i<=n;++i)if((int)e[i].size()==n-1)return void(rt=i);}
	inline void solve(){
		vector<int>X,Y;int ans=0,rk;
		if(ox && x!=y){
			X.push_back(x);X.push_back(y);X.push_back(rt);
			sort(X.begin(),X.end());X.erase(unique(X.begin(),X.end()),X.end());
		}else X.push_back(x);
		if(oy && x!=y){
			Y.push_back(x);Y.push_back(y);Y.push_back(rt);
			sort(Y.begin(),Y.end());Y.erase(unique(Y.begin(),Y.end()),Y.end());
		}else Y.push_back(y);
		for(int x:X)for(int y:Y){
			if(x==rt)rk=(y==x?1:2);
			else rk=(y==x?1:(y==rt?2:3));
			if(rk<=r)++ans;
		}
		printf("%d\n",ans);
	}
}
namespace SP2{
	inline void solve(){
		int ans;
		if(!ox && !oy)ans=(x==y);
		else if(!ox || !oy)ans=1;
		else ans=dis(x,y);
		printf("%d\n",ans);
	}
}
namespace baoli{
	int p[N];
	struct set{
		vector<set>vec;
		inline bool operator != (const set &_)const{
			int n=vec.size(),m=_.vec.size();
			if(n!=m)return 1;
			for(int i=0;i<n;++i)if(vec[i]!=_.vec[i])return 1;
			return 0;
		}
		inline bool operator == (const set &_)const{
			int n=vec.size(),m=_.vec.size();
			if(n!=m)return 0;
			for(int i=0;i<n;++i)if(vec[i]!=_.vec[i])return 0;
			return 1;
		}
		inline bool operator < (const set &_)const{
			int n=vec.size(),m=_.vec.size(),s=min(n,m);
			for(int i=0;i<s;++i)if(vec[i]!=_.vec[i])return vec[i]<_.vec[i];
			return n<m;
		}
		inline void clear(){vector<set>().swap(vec);}
		inline void init(){sort(vec.begin(),vec.end(),[](const set &a,const set &b){return b<a;});}
	}s[N];
	inline void dfs(const int u){
		s[u].clear();
		for(int v:e[u])if(v!=fa[u])dfs(v);
		for(int i=dfn[u]+1;i<=dfn[u]+sz[u]-1;++i)s[u].vec.push_back(s[id[i]]);
		s[u].init();
	}
	inline void solve(){
		dfs(x);
		for(int i=1;i<=n;++i)p[i]=i;
		sort(p+1,p+n+1,[&](const int u,const int v){return s[v]<s[u];});
		for(int i=1,pd=0;pd<=r && i<=n;++i){
			if(i==1 || s[p[i]]!=s[p[i-1]])pd=i;
			if(p[i]==y){printf("%d\n",pd<=r);return;}
		}
		printf("0\n");
		return;
	}
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	scanf("%d%d",&c,&n);
	for(int i=1,u,v;i<n;++i){
		scanf("%d%d",&u,&v);
		e[u].push_back(v);
		e[v].push_back(u);
	}
	dfs(1);st.init(id);
	if(c==1)SP::Pre();
	scanf("%d",&q);
	while(q--){
		scanf("%d%d%d%d%d",&x,&y,&ox,&oy,&r);
		if(c==1)SP::solve();
		else if(r==1)SP2::solve();
		else if(n<=10)baoli::solve();
		else printf("0\n");
	}
	return 0;
}

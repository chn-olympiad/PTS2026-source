#include<bits/stdc++.h>
#include<ext/pb_ds/assoc_container.hpp>
#include<ext/pb_ds/hash_policy.hpp>
#define PY puts("Yes")
#define PN puts("No")
#define PW puts("-1")
#define P0 puts("0")
#define PU puts("--------------------")
#define P__ puts("")
#define deb(val) cerr<<#val<<'='<<val<<' '
#define debl(val) cerr<<#val<<'='<<val<<'\n'
#define rep(a,b,c) for(int a=(b);a<=(c);++a)
#define per(a,b,c) for(int a=(b);a>=(c);--a)
#define reprange(a,b,c,d) for(int a=(b);a<=(c);a+=(d))
#define perrange(a,b,c,d) for(int a=(b);a>=(c);a-=(d))
#define graph(i,j,k,l) for(int i=k[j];i;i=l[i].nxt)
#define mp make_pair
#define fi first
#define se second
#define pc putchar
#define il inline
#define pb emplace_back
#define lowb lower_bound
#define uppb upper_bound
#define popc __builtin_popcountll
#define un using namespace
#define all(x) x.begin(),x.end()
#define mem(x,y) mem(x,y,sizeof x)
#define lson(p) ((p)<<1)
#define rson(p) ((p)<<1|1)
#define lowbit(p) ((p)&-(p))
//#define double long double
//#define int long long
//#define int __int128
using namespace std;
using namespace __gnu_pbds;
using pii=pair<int,int>;
using i64=long long;
using u64=unsigned long long;
using i128=__int128;
template<typename T1,typename T2>inline bool ckmx(T1 &x,T2 y){return x>=y?0:(x=y,1);}
template<typename T1,typename T2>inline bool ckmn(T1 &x,T2 y){return x<=y?0:(x=y,1);}
inline auto rd(){
	int x=0,f=1;char ch=getchar();
	while(ch<'0'||ch>'9'){if(ch=='-')f=-1;ch=getchar();}
	while(ch>='0'&&ch<='9'){x=(x<<1)+(x<<3)+(ch^48);ch=getchar();}return x*f;
}
template<typename T>inline void write(T x,char ch='\n'){
	if(x<0)x=-x,putchar('-');
	int y=0;static char z[40];
	while(x||!y)z[y++]=x%10+48,x/=10;
	while(y--)putchar(z[y]);if(ch)putchar(ch);
}
bool Mbg;
mt19937_64 rnd(chrono::steady_clock::now().time_since_epoch().count());
const int mod=998244353;
template<typename T1,typename T2>inline void adder(T1 &x,T2 y){x+=y,(x>=mod)&&(x-=mod);}
template<typename T1,typename T2>inline void suber(T1 &x,T2 y){x-=y,(x<0)&&(x+=mod);}
const int maxn=1e5+5,inf=0x3f3f3f3f,Inf=0x7fffffff;
const i64 llinf=0x3f3f3f3f3f3f3f3f;
int ID;
int n,Q;
vector<int>G[maxn];
namespace sub1{
	void main(){
		int r=0;
		rep(i,1,n)if((int)G[i].size()>=n-1)r=i;
		while(Q--){
			int x=rd(),y=rd(),ox=rd(),oy=rd(),k=rd();
			int ans=0;
			vector<int>v;
			v.pb(x);
			if(x!=y){
				v.pb(y);
				if(x!=r&&y!=r)v.pb(r);
			}
			vector<int>vx,vy;
			if(!ox)vx.pb(x);
			else vx=v;
			if(!oy)vy.pb(y);
			else vy=v;
			for(int i:vx){
				for(int j:vy){
					int num;
					if(i==r){
						if(j==i)num=1;
						else num=2;
					}else{
						if(j==i)num=1;
						else if(j==r)num=2;
						else num=3;
					}
					if(num<=k)++ans;
				}
			}
			write(ans);
		}
	}
}
namespace sub2{
	int dep[maxn],dfn[maxn],dfncnt,fa[maxn];
	int f[maxn][20],lg[maxn];
	int gmn(int x,int y){return dep[x]<dep[y]?x:y;}
	void dfs(int x,int y){
		dep[x]=dep[y]+1,fa[x]=y,dfn[x]=++dfncnt,f[dfncnt][0]=x;
		for(int u:G[x])if(u^y)dfs(u,x);
	}
	int lca(int x,int y){
		if(x==y)return x;
		int l=min(dfn[x],dfn[y])+1,r=max(dfn[x],dfn[y]),p=lg[r-l+1];
		return fa[gmn(f[l][p],f[r-(1<<p)+1][p])];
	}
	int dis(int x,int y){
		return dep[x]+dep[y]-2*dep[lca(x,y)]+1;
	}
	void main(){
		dfs(1,0);
		rep(i,2,n)lg[i]=lg[i>>1]+1;
		rep(j,1,lg[n])rep(i,1,n-(1<<j)+1)f[i][j]=gmn(f[i][j-1],f[i+(1<<(j-1))][j-1]);
		while(Q--){
			int x=rd(),y=rd(),ox=rd(),oy=rd();rd();
			if(ox&&oy)write(dis(x,y));
			else if(!ox&&!oy)write(x==y);
			else puts("1");
		}
	}
}
namespace sub3{
	const int MAXN=2e3+5;
	int ans[MAXN][MAXN];
	//rk smaller rankings bigger
	int rk[MAXN];
	vector<int>vec[MAXN],son[MAXN];
	int len[maxn];
	void dfs(int x,int y){
		len[x]=1;
		for(int u:G[x])if(u^y)dfs(u,x),ckmx(len[x],len[u]+1),son[x].pb(u);
	}
	int cmp(int x,int y){
		int res=0;
		int mn=min(son[x].size(),son[y].size());
		rep(i,0,mn-1){
			int a=son[x][i],b=son[y][i];
			if(len[a]!=len[b]){res=len[a]>len[b]?1:-1;break;}
			else if(rk[a]!=rk[b]){res=rk[a]<rk[b]?1:-1;break;}
		}
		if(!res&&son[x].size()!=son[y].size())res=son[x].size()>son[y].size()?1:-1;
		return res;
	}
	bool real_cmp(int x,int y){
		int t=cmp(x,y);
		return t==1||(t==0&&x>y);
	}
	void main(){
		rep(r,1,n){
			rep(i,1,n)vec[i].clear(),son[i].clear();
			dfs(r,0);
			rep(i,1,n)vec[len[i]].pb(i);
			rep(d,1,len[r]){
				for(int i:vec[d]){
					sort(all(son[i]),[](int x,int y){
						if(len[x]!=len[y])return len[x]>len[y];
						return rk[x]<rk[y];
					});	
				}
				sort(all(vec[d]),real_cmp);
				int lst=-1,cur=0;
				for(int i:vec[d]){
					if(lst==-1||!cmp(i,lst))rk[i]=cur;
					else rk[i]=++cur;
					lst=i;
				}
			}
			int tot=0;
			per(d,len[r],1){
				int lst=-1,cur=0;
				for(int i:vec[d]){
					if(lst==-1||rk[i]==rk[lst])ans[r][i]=tot+1,++cur;
					else tot+=cur,ans[r][i]=tot+1,cur=1;
					lst=i;
				}
				tot+=cur;
			}
		}
		while(Q--){
			int x=rd(),y=rd(),r=rd();r=rd(),r=rd();
			write(ans[x][y]<=r);
		}
	}
}
namespace sub4{
	pii operator+(pii x,int y){return mp(x.fi+y,x.se);}
	int sec[maxn];
	int fa[maxn];
	pii f[maxn],g[maxn];
	void dfs1(int x,int y){
		f[x]=mp(1,0),fa[x]=y;
		int son=0;
		for(int u:G[x])if(u^y)dfs1(u,x),ckmx(f[x],f[u]+1),++son;
		if(f[x].fi==2)f[x].se=son;
	}
	void dfs2(int x,int y){
		multiset<pii,greater<pii>>s;
		s.insert(mp(0,0));
		for(int u:G[x]){
			if(u==y)s.insert(g[u]);
			else s.insert(f[u]);
		}
		for(int u:G[x])if(u^y){
			s.erase(s.find(f[u]));
			g[u]=*s.begin()+1;
			dfs2(u,x);
			s.insert(f[u]);
		}
	}
	void main(){
		dfs1(1,0);
		g[1]=mp(0,0);
		dfs2(1,0);
		rep(x,1,n){
			int p=fa[x];
			pii mx=g[x];
			for(int u:G[x])if(u^fa[x])if(ckmx(mx,f[u]))p=u;
			sec[x]=p;
		}
		while(Q--){
			int x=rd(),y=rd();rd(),rd(),rd();
			if(x==y||sec[x]==y)puts("1");
			else puts("0");
		}
	}
}
inline void solve_the_problem(){
	n=rd();
	rep(i,2,n){
		int x=rd(),y=rd();
		G[x].pb(y),G[y].pb(x);
	}
	Q=rd();
	if(ID==1)return sub1::main();
	if(ID==2)return sub2::main();
	if(5<=ID&&ID<=8)return sub3::main();
	if(ID==3||ID==4)return sub4::main();
}
bool Med;
signed main(){
	freopen("industry.in","r",stdin);freopen("industry.out","w",stdout);
	fprintf(stderr,"%.3lfMB\n",(&Mbg-&Med)/1048576.0);
	ID=rd();int _=1;
	rep(__,1,_)solve_the_problem();
}
/*

*/


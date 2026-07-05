// 华风夏韵，洛水天依！
// 天依宝宝可爱！

#include<bits/stdc++.h>
#define int long long
#define il inline
#define rep(i,a,b) for(int i=(a),i##_END=(b);i<=i##_END;++i)
#define rpe(i,a,b) for(int i=(a),i##_END=(b);i>=i##_END;--i)
#define pii pair<long long,long long>
#define st first
#define nd second
#define mp make_pair
#define pb push_back

using namespace std;
bool mem_bg;

const int N=1e5+5,M=6e5+5,V=6e5+5,mod=998244353;
const double eps=1e-9;
const int dx[10]={0,0,0,1,-1,1,1,-1,-1},dy[10]={0,1,-1,0,0,1,-1,1,-1};
int __T=1,test_id;

// === / 无论如何谢谢你陪我踉跄走过 / ===
// === / 是一百种曲折 亦是热泪暗涌凋零的命题 本就无法被印证 / ===
// === / 因为无惧此刻 鲜花开出名号却难做赤诚 / ===

int n,Q;
vector <int> p[N];

namespace lca // log=17
{
	int dep[N],fa[N],top[N],son[N],siz[N];
	
	il void dfs1(int u,int ufa)
	{
		fa[u]=ufa,dep[u]=dep[ufa]+1,siz[u]=1;
		for(int v:p[u]) v^ufa&&(dfs1(v,u),siz[u]+=siz[v],siz[v]>siz[son[u]]&&(son[u]=v));
	}
	
	il void dfs2(int u,int utp)
	{
		top[u]=utp;
		son[u]&&(dfs2(son[u],utp),1);
		for(int v:p[u]) v^fa[u]&&v^son[u]&&(dfs2(v,v),1);
	}
	
	il int dist(int u,int v)
	{
		int ans=0;
		while(top[u]^top[v])
		{
			dep[top[u]]<dep[top[v]]&&(swap(u,v),1);
			ans+=dep[u]-dep[top[u]]+1;
			u=fa[top[u]];
		}
		ans+=abs(dep[u]-dep[v]);
//		cerr<<ans;
		return ans+1;
	}
}

namespace _sub_A // 4pts on 13:01
{
	int rt;
	
	il void solve()
	{
		rep(i,1,n) p[i].size()==n-1&&(rt=i);
		
		int s,t,ox,oy,r,c1,c2,c3,cc;
		while(Q--)
		{
			scanf("%lld %lld %lld %lld %lld",&s,&t,&ox,&oy,&r);
			if(r==0) {printf("0\n"); continue;}
			
			if(s==t) c1=1,c2=c3=0;
			
			else if(s==rt&&t!=rt)
			{
				if(ox==0&&oy==0) c1=0,c2=1,c3=0;
				else if(ox==0&&oy==1) c1=1,c2=1,c3=0;
				else if(ox==1&&oy==0) c1=1,c2=1,c3=0;
				else if(ox==1&&oy==1) c1=2,c2=2,c3=0;
			}
			
			else if(s!=rt&&t==rt)
			{
				if(ox==0&&oy==0) c1=0,c2=1,c3=0;
				else if(ox==0&&oy==1) c1=1,c2=1,c3=0;
				else if(ox==1&&oy==0) c1=1,c2=1,c3=0;
				else if(ox==1&&oy==1) c1=2,c2=2,c3=0;
			}
			
			else if(s!=rt&&t!=rt)
			{
				if(ox==0&&oy==0) c1=0,c2=0,c3=1;
				else if(ox==0&&oy==1) c1=1,c2=1,c3=1;
				else if(ox==1&&oy==0) c1=1,c2=1,c3=1;
				else if(ox==1&&oy==1) c1=3,c2=4,c3=2;
			}
			
			cc=0;
			r>=1&&(cc+=c1),r>=2&&(cc+=c2),r>=3&&(cc+=c3);
			printf("%lld\n",cc);
		}
	}
}

namespace _test_2 // 4pts on 12:37
{
	il void solve()
	{
		int s,t,ox,oy,r;
		while(Q--)
		{
			scanf("%lld %lld %lld %lld %lld",&s,&t,&ox,&oy,&r);
			if(r==0) {printf("0\n"); continue;}
			
			if(!ox&&!oy)
			{
				if(s==t) printf("1\n");
				else printf("0\n");
			}
			else if(ox&&oy) printf("%lld\n",lca::dist(s,t));
			else printf("1\n");
		}
	}
}

namespace _test_34 // 8pts 不会做 
{
	il void solve()
	{
		int s,t,ox,oy,r;
		while(Q--)
		{
			scanf("%lld %lld %lld %lld %lld",&s,&t,&ox,&oy,&r);
			if(r==0) {printf("0\n"); continue;}
			if(lca::dist(s,t)<=r) printf("1\n");
			else printf("0\n");
		}
	}
}

il void solve()
{
	scanf("%lld",&n); {int u,v; rep(i,1,n-1) scanf("%lld %lld",&u,&v),p[u].pb(v),p[v].pb(u);}
	scanf("%lld",&Q);
	lca::dfs1(1,0),lca::dfs2(1,1);
	if(test_id==2) _test_2::solve();
	else if(test_id==3||test_id==4) _test_34::solve();
	else _sub_A::solve();
}

il void init()
{

}

bool mem_ed;
signed main()
{
	freopen("industry.in","r",stdin),freopen("industry.out","w",stdout);
//	ios::sync_with_stdio(0);
//	fprintf(stderr,"memory = %.3lf MB\n",abs(&mem_bg-&mem_ed)/1048576.);
	init(); scanf("%lld",&test_id);
	rep(__Ti,1,__T) solve();
//	fprintf(stderr,"time = %.3lf ms\n\n",clock()*1e3/CLOCKS_PER_SEC);
	return 0;
}

// 竞选来打省选的最菜锦依卫喵。
// 我可以在这里许愿高考 712 吗（虽然这并不可能
// I love CCF 

// 32.5 + 0 + 8 = 40.5

// whk 加油！ 

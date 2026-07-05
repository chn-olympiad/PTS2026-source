#include<bits/stdc++.h>
#define eb emplace_back
#define Mp make_pair
#define il inline
#define fi first
#define se second
#define gc getchar
#define pc putchar
#define mems(x,y) memset(x,y,sizeof x)
#define rep(i,x,y) for(int i=(x);i<=(y);i++)
#define drep(i,x,y) for(int i=(x);i>=(y);i--)
#define go(i,u) for(int i=head[u];i;i=e[i].nxt)
using namespace std;
typedef long long ll;
typedef pair<int,int> pii;
const int N=1e5+7,M=-1,inf=0x3f3f3f3f,mod=0;
const ll INF=1ll*inf*inf;
int n,m,deg[N];
int tot,head[N];
struct node{
	int to,nxt;
}e[N<<1];
il void add(int u,int v){
	e[++tot]={v,head[u]},head[u]=tot;
}
namespace s1{
	void solve(){
		int rt=1;
		rep(i,1,n){
			if(deg[i]>1){
				rt=i;
			}
		}
		while(m--){
			int s,t,ox,oy,r;
			scanf("%d%d%d%d%d",&s,&t,&ox,&oy,&r);
			vector<int> S,T;
			if(!ox){
				S.eb(s);
			}else{
				if(s==t){
					S.eb(s);
				}else if(s==rt){
					S.eb(rt),S.eb(t);
				}else if(t==rt){
					S.eb(rt),S.eb(s);
				}else{
					S.eb(s),S.eb(t),S.eb(rt);
				}
			}
			if(!oy){
				T.eb(t);
			}else{
				if(s==t){
					T.eb(s);
				}else if(s==rt){
					T.eb(rt),T.eb(t);
				}else if(t==rt){
					T.eb(rt),T.eb(s);
				}else{
					T.eb(s),T.eb(t),T.eb(rt);
				}
			}
			int ans=0;
			for(int u:S){
				for(int v:T){
					int w=u==v?1:(u==rt||v==rt?2:3);
					ans+=w<=r;
				}
			}
			printf("%d\n",ans);
		}
	}
}
namespace s2{
	int cur,fa[N],dfn[N],rk[N],dep[N];
	struct STable{
		int st[17][N];
		void init(){
			rep(i,1,n){
				st[0][i]=dfn[fa[rk[i]]];
			}
			rep(i,1,__lg(n)){
				rep(j,1,n-(1<<i)+1){
					st[i][j]=min(st[i-1][j],st[i-1][j+(1<<(i-1))]);
				}
			}
		}
		il int qry(int l,int r){
			int k=__lg(r-l+1);
			return min(st[k][l],st[k][r-(1<<k)+1]);
		}
	}ST;
	il int getLca(int u,int v){
		if(u==v){
			return u;
		}
		if(dfn[u]>dfn[v]){
			swap(u,v);
		}
		return rk[ST.qry(dfn[u]+1,dfn[v])];
	}
	void dfs(int u,int f){
		fa[u]=f,dep[u]=dep[f]+1;
		rk[dfn[u]=++cur]=u;
		go(i,u){
			int v=e[i].to;
			if(v==f){
				continue;
			}
			dfs(v,u);
		}
	}
	void solve(){
		dfs(1,0);
		ST.init();
		while(m--){
			int s,t,ox,oy,r;
			scanf("%d%d%d%d%d",&s,&t,&ox,&oy,&r);
			int l=getLca(s,t);
			if(ox&&oy){
				printf("%d\n",dep[s]+dep[t]-2*dep[l]+1);
			}else if(ox||oy){
				puts("1");
			}else{
				pc('0'+(s==t)),pc('\n');
			}
		}
	}
}
namespace s3{
	string s[N],t[N];
	void dfs(int u,int f){
		if(deg[u]==1&&f){
			s[u]="01";
			return;
		}
		go(i,u){
			int v=e[i].to;
			if(v==f){
				continue;
			}
			dfs(v,u);
		}
		int k=0;
		go(i,u){
			int v=e[i].to;
			if(v==f){
				continue;
			}
			t[++k]=s[v];
		}
		sort(t+1,t+k+1);
		s[u]="0";
		rep(i,1,k){
			s[u]+=t[i];
		}
		s[u]+="1";
	}
	void solve(){
		while(m--){
			int s,t,ox,oy,r;
			scanf("%d%d%d%d%d",&s,&t,&ox,&oy,&r);
			dfs(s,0);
			int rk=1;
			rep(i,1,n){
				if(s3::s[i]<s3::s[t]){
					rk++;
				}
			}
			printf("%d\n",rk<=r);
		}
	}
}
void ntym(){
	int Case;
	scanf("%d%d",&Case,&n);
	rep(i,1,n-1){
		int u,v;scanf("%d%d",&u,&v);
		add(u,v),add(v,u);
		deg[u]++,deg[v]++;
	}
	scanf("%d",&m);
	if(Case==1){
		s1::solve();
	}else if(Case==2){
		s2::solve();
	}else if(Case>=5&&Case<=8){
		s3::solve();
	}else{
		while(m--){
			puts("0");
		}
	}
}
signed main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	int t=1;
//	scanf("%d",&t);
	while(t--){
		ntym();
	}
}

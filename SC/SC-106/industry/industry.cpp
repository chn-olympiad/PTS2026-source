#include<bits/stdc++.h>
#define wl while
#define rep(i,l,r,x) for(int i=l;i<=r;i+=x)
#define tep(ch,cr) for(auto ch:cr)
#define fi first
#define se second
#define pb push_back
#define me(a,b) memset(a,b,sizeof(a))
#define sr sort
#define bk break
#define ce continue
#define Edl std::cout<<endl
#define int long long
using namespace std;
const int M=1e5+110;
inline int read(){
	int sum=0,k=1;char c=getchar();
	wl(c>'9'||c<'0'){if(c=='-')k=-1;c=getchar();}
	wl(c>='0'&&c<='9'){sum=sum*10+c-48;c=getchar();}
	return sum*k;
}
inline void wr(int x){cout<<x;}
int c;
namespace tempA{//菊花图
//	int n,m;int vs[M],h;
//	vector<int>Ed[M];
//	inline void work(void){
//		n=read();me(vs,0);
//		rep(i,2,n,1){
//			int a=read(),b=read();
//			Ed[a].pb(b);Ed[b].pb(a);
//			vs[a]++;vs[b]++;
//			if(vs[a]==n-1) h=a;
//			if(vs[b]==n-1) h=b;
//		}
//		m=read();
//		wl(m--){
//#define c1 cout<<1<<'\n'
//#define c0 cout<<0<<'\n'
//			int s=read(),t=read(),ox=read(),oy=read(),r=read();
//			if(ox==0&&oy==0){//都是一个点
//				if(s==t){
//					if(r==1) c1;
//					else c0;
//				}else if(s==h||t==h){
//					if(r==2) cout<<1<<'\n';
//					else cout<<0<<'\n';
//				}else if(r==3) cout<<1<<'\n';
//				else cout<<0<<'\n';
//			}else if(ox==1&&oy==1){
//				if(s==h||t==h){
//					
//					if(r==1||r==2) cout<<2<<'\n';
//					else cout<<0<<'\n';
//				}else{
//					if(r==1)cout<<3<<'\n';
//					else if(r==2) cout<<4<<'\n';
//					else if(r==3) cout<<2<<'\n';
//					else cout<<0<<'\n';
//				}
//			}else if(ox==1){
//				if(s==h){
//					if(r==1||r==2) cout<<1<<'\n';
//					else cout<<0<<'\n';
//				}
//			}
//		}
//		
//	}
}
namespace r1{
	int n,m;
	vector<int>Ed[M];
	int Top[M],Deep[M],Fa[M],Siz[M],Son[M];
	inline void dfs1(int u,int f){
		Deep[u]=Deep[f]+1;
		Siz[u]=1;
		tep(v,Ed[u]) if(v!=f){
			Fa[v]=u;dfs1(v,u);
			Siz[u]+=Siz[v];
			if(Siz[Son[u]]<Siz[v])
				Son[u]=v;
		}
	}
	inline void dfs2(int u,int topf){
		Top[u]=topf;
		if(!Son[u]) return void();
		dfs2(Son[u],topf);
		tep(v,Ed[u]) if(v!=Fa[u]&&v!=Son[u])
			dfs2(v,v);
	}
	inline int LCA(int a,int b){
		wl(Top[a]!=Top[b]){
//			cout<<"a:"<<a<<" b:"<<b<<" top[a]:"<<Top[a]<<" top[b]:"<<Top[b]<<'\n';
			if(Deep[Top[a]]<=Deep[Top[b]]) swap(a,b);
			a=Fa[Top[a]];
		}
		return Deep[a]>Deep[b]?b:a;
	}
	inline void work(void){
		n=read();
		rep(i,2,n,1){
			int x=read(),y=read();
			Ed[x].pb(y);Ed[y].pb(x);
		}
		Deep[0]=-1;
		dfs1(1,0);dfs2(1,1);
		m=read();
		wl(m--){
			int s=read(),t=read(),ox=read(),oy=read(),r=read();
			if(ox==0&&oy==0){
				if(s==t&&r==1) cout<<1<<'\n';
				else cout<<0<<'\n';
			}else if(ox==1&&oy==1){
				int lca=LCA(s,t);
//				cout<<"s:"<<s<<" t:"<<t<<" lca:"<<lca<<'\n';
				int dis=Deep[s]+Deep[t]-(2*Deep[lca])+1;
				cout<<dis<<'\n';
			}else cout<<1<<'\n';
		}
	}
}
namespace aaa{
	int n,m;vector<int>Ed[M];
	struct node{
		int v;
		inline bool operator<(const node &y)const{
			return v>y.v;
		}
	};
	struct Node{
		multiset<node>a[2005];
		inline bool cp(int x,int y){
			auto xx=a[x].begin(),yy=a[y].begin();
			wl(1){
				if((*xx).v<(*yy).v) return 0;
				if((*xx).v>(*yy).v) return 1;
				if(xx==a[x].end()) return 0;
				if(yy==a[y].end()) return 1;
				xx++;yy++;
			}
		}
	}op[2005];
	int len[2005];
	inline void dfs(int u,int f,int rt){
		if(Ed[u].size()==1) return len[u]=0,op[rt].a[u].insert(node{0}),void();
		tep(v,Ed[u]) if(v!=f){
			dfs(v,u,rt);
			len[u]=max(len[u],len[v]+1);
			tep(x,op[rt].a[v]) op[rt].a[u].insert(x);
		}
		op[rt].a[u].insert(node{len[u]});
	}
	inline void work(void){
		n=read();
		rep(i,2,n,1){
			int o=read(),oo=read();
			Ed[o].pb(oo),Ed[oo].pb(o);
		}
		rep(i,1,n,1){
			me(len,0);
			dfs(i,0,i);
		}
		m=read();
		wl(m--){
			int s=read(),t=read(),o=read(),oo=read(),r=read();
			int cnt=0;
			for(int i=1;i<=n;i++){
				cnt+=op[s].cp(i,t);
			}
//			cout<<cnt<<'\n';
			if(cnt==r) cout<<1<<'\n';
			else cout<<0<<'\n';
		}
	}
}
signed main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	c=read();
	if(c==1){
		using namespace aaa;
		aaa::work();
		return 0;
	}
	if(c==2){
		using namespace r1;
		r1::work();
		return 0;
	}
	using namespace aaa;
	aaa::work();
	
	return 0;
}
/*
不管了，来开t3的暴力
t2一点思路都没有，暴力都不会打了
给一颗内向有根树。。。。。。
我来指定一个根 x 。。。。。。
设备接收所有后代的产物
产物输出到所有祖先的可重集中
？？？
怎么改题了？？？
啥神秘东西
询问用人类语言描述就应该是：
求有多少 x\in X,y \in Y 满足以x为根的树中，Y的产物a(x,y)满足当时的排名小于r
先看数据
特殊性质A：。。。。。
其实也就是一张菊花图？？？
菊花图里面一个根，一个一级儿子，其他全部是末级儿子
等等，都错题了，关键信息没有读到
其实判断两个两个点的大小，首先判断深度，然后判断每个儿子的个数


*/

/*
2
10
1 2
2 3
3 4
3 7
2 5
5 6
1 9
9 8
9 10
5
1 6 1 1 1
4 8 1 1 1
3 3 1 1 1
4 10 1 1 1
2 5 1 1 1
*/
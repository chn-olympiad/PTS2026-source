/*#include <bits/stdc++.h>
#include "starmap.h"

namespace grader {
	int n, k, p, m, c;
	struct Bitset {
		std::vector<uint64_t> b;
		Bitset(int n) {b.resize((n + 63) >> 6);}
		void set(int x) {b[x >> 6] |= 1ull << (x & 63);}
		void reset(int x) {b[x >> 6] &= ~(1ull << (x & 63));}
		int ask(int x) {return b[x >> 6] >> (x & 63) & 1;}
		void operator^=(const Bitset &B) {
			for (size_t i = 0; i < b.size(); i++)
				b[i] ^= B.b[i];
		}
		int count() {
			int r = 0;
			for (size_t i = 0; i < b.size(); i++)
				r += __builtin_popcountll(b[i]);
			return r;
		}
	};
	std::vector<Bitset> B;
	void ensure(bool expr) {
		if (!expr) {
			std::cout << "Invalid operation." << std::endl;
			exit(0);
		}
	}
	void init() {
		m = 0;
		c = -1;
		B.assign(n, n);
	}
	void add(int u, int v) {
		B[--u].set(--v);
	}
	void report(int c) {
		ensure(grader::c == -1);
		ensure(0 <= c and c <= n * (n - 1) / 2);
		grader::c = c;
	}
	void invert(const std::vector<int> &s) {
		ensure(c != -1);
		ensure(static_cast<int>(s.size()) == k);
		ensure(m < p);
		m++;
		Bitset F(n);
		for (int i = 0; i < k; i++) {
			ensure(1 <= s[i] and s[i] <= n and !F.ask(s[i] - 1));
			F.set(s[i] - 1);
		}
		for (int i = 0; i < n; i++)
			if (F.ask(i)) {
				F.reset(i);
				B[i] ^= F;
			}
	}
	void output() {
		int r = 0;
		for (int i = 0; i < n; i++)
			r += B[i].count();
		std::cout << c << ' ' << (r == c) << std::endl;
	}
}
void report(int c) {
	grader::report(c);
}
void invert(std::vector<int> s) {
	grader::invert(s);
}
*/
/* copy your code here */

#include "starmap.h"
#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef __int128 I;
namespace {
	const int N=509;
	int TID,T;
	bool has[N][N]={};
	namespace taskK3 {
		vector<int> G[N];
		int du[N]={},plan[N]={};
		vector<int> cir; bool ind[N]={};
		void getcir(int x) {
			int y;
			while(!G[x].empty()) {
				y=G[x].back(),G[x].pop_back();
				if(has[x][y]) continue;
				cir.push_back(y);
				has[x][y]=has[y][x]=true;
				x=y;
			}
			return ;
		}
		void solve(int n,int m,int p,vector<int> &U,vector<int> &V) {
			int i,j,k;
			for(i=1;i<=n;++i) vector<int>().swap(G[i]);
			for(i=1;i<=n;++i) for(j=1;j<=n;++j) has[i][j]=false;
			for(i=0;i<m;++i) has[U[i]][V[i]]=has[V[i]][U[i]]=true;
			for(i=1,plan[0]=0;i<=n;++i) {
				for(du[i]=n-1,j=1;j<=n;++j)
					du[i]-=has[i][j];
				if(du[i]&1) plan[++plan[0]]=i;
			}
			// printf("ans=%d\n",n*(n-1)/2-(plan[0]>>1));
			report(n*(n-1)/2-(plan[0]>>1));
			for(i=2;i<=plan[0];i+=2)
				has[plan[i-1]][plan[i]]=has[plan[i]][plan[i-1]]^=1;
			for(i=1;i<=n;++i) for(j=1;j<=n;++j) if(i!=j&&!has[i][j]) G[i].push_back(j);
			for(i=1;i<=n;++i) {
				cir=vector<int>{i};
				getcir(i);
				// printf("cir[%d]: ",i); for(auto v:cir) printf("%d ",v); printf("\n");
				memset(ind,false,(n+1));
				vector<int> zhan;
				for(j=0;j<int(cir.size());++j) {
					if(ind[cir[j]]) {
						vector<int> tmp;
						do tmp.push_back(zhan.back()),zhan.pop_back(),ind[tmp.back()]=false;
						while(tmp.back()!=cir[j]);
						assert(tmp.size()>=3);
						// printf("tmp: "); for(auto v:tmp) printf("%d ",v); printf("\n");
						for(k=2;k<int(tmp.size());++k)
							invert(vector<int>{tmp[0],tmp[k-1],tmp[k]});
					}
					zhan.push_back(cir[j]),ind[cir[j]]=true;
				}
			}
			return ;
		}
	}
	namespace taskK2 {
		void solve(int n,int m,int p,vector<int> &U,vector<int> &V) {
			int i,j;
			for(i=1;i<=n;++i) for(j=1;j<=n;++j) has[i][j]=false;
			for(i=0;i<m;++i) has[U[i]][V[i]]=has[V[i]][U[i]]=true;
			report(n*(n-1)/2);
			for(i=1;i<=n;++i) for(j=i+1;j<=n;++j)
				if(!has[i][j]) invert(vector<int>{i,j});
			return ;
		}
	}
	namespace taskShenMi {
		int du[N]={};
		void solve(int n,int m,int k,int p,vector<int> &U,vector<int> &V) {
			int i,ans;
			if(k&1) {
				for(i=1;i<=n;++i) du[i]=n-1;
				for(i=0;i<m;++i) --du[U[i]],--du[V[i]];
				for(i=1,ans=0;i<=n;++i)
					if(du[i]&1) ++ans;
				ans=n*(n-1)/2-(ans>>1);
			} else if(k%4==0) {
				ans=n*(n-1)/2-(((n*(n-1)/2)&1)!=(m&1));
			} else {
				ans=n*(n-1)/2;
			}
			report(ans);
			return ;
		}
	}
	namespace taskSmall {
		int n,K,id[N][N]={},tid=0,p[N]={},tp=0;
		vector<int> gt; vector<vector<int>> opt;
		int ji[N]={},o[N]={},to=0; I cur[N]={};
		int sum[1<<27]={};
		void dg(int x) {
			if(tp==K) {
				int rey=0; int i,j;
				for(i=1;i<=tp;++i)
					for(j=i+1;j<=tp;++j)
						rey|=1<<id[p[i]][p[j]];
				vector<int> oo;
				for(i=1;i<=tp;++i) oo.push_back(p[i]);
				gt.push_back(rey);
				opt.push_back(oo);
				return ;
			}
			if(x>n) return ;
			p[++tp]=x,dg(x+1);
			p[tp--]=0,dg(x+1);
			return ;
		}
		void ins(int v,I u) {
			for(int i=tid-1;i>=0;--i)
				if(v>>i&1) {
					if(!ji[i]) return ji[i]=v,cur[i]=u,void();
					else v^=ji[i],u^=cur[i];
				}
			return ;
		}
		void solve(int _n,int m,int _k,int p,vector<int> &U,vector<int> &V) {
			n=_n,K=_k;
			int i,j,S,ans=-1,ans2=0,mask=0;
			for(i=1,tid=0;i<=n;++i)
				for(j=i+1;j<=n;++j)
					id[i][j]=tid++;
			for(i=0;i<m;++i) mask^=id[min(U[i],V[i])][max(U[i],V[i])];
			for(i=0;i<=tid;++i) ji[i]=cur[i]=0;
			dg(1);
			for(i=0;i<int(gt.size());++i) ins(gt[i],I(1)<<i);
			for(i=to=0;i<tid;++i) if(ji[i]) o[to++]=i;
			for(S=0;S<(1<<to);++S) {
				if(S) {
					i=__lg(S&-S);
					sum[S]=sum[S^(1<<i)]^ji[o[i]];
				}
				i=__builtin_popcount(sum[S]^mask);
				if(i>ans) ans=i,ans2=S;
			}
			report(ans);
			I uu=0;
			for(i=0;i<to;++i) if(ans2>>i&1) uu^=cur[o[i]];
			for(i=0;i<int(gt.size());++i) if(uu>>i&1)
				invert(opt[i]);
			return ;
		}
	}
}
void init(int c, int t) {
	TID=c,T=t;
	return;
}
void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v) {
	if(k==3) taskK3::solve(n,m,p,u,v);
	else if(k==2) taskK2::solve(n,m,p,u,v);
	else
		if(n<=8) taskSmall::solve(n,m,k,p,u,v);
	else taskShenMi::solve(n,m,k,p,u,v);
}

/* end of the code */

/*signed main() {
	freopen("starmap.in","r",stdin);
	freopen("starmap.out","w",stdout);
	cerr<<"Use memory: "<<sizeof(taskSmall::sum)/1048576.0<<"MiB"<<endl;
	int c, t;
	std::cin >> c >> t;
	init(c, t);
	for (int i = 1; i <= t; i++) {
		int n, m, k, p;
		std::cin >> n >> m >> k >> p;
		grader::n = n;
		grader::k = k;
		grader::p = p;
		std::vector<int> u(m), v(m);
		grader::init();
		for (int j = 0; j < m; j++)
			std::cin >> u[j] >> v[j], grader::add(u[j], v[j]);
		starmap(n, m, k, p, u, v);
		grader::output();
	}
	return 0;
}
*/
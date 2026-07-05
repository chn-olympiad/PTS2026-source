//#define zjh "perm"
#ifdef zjh
#include "perm.h"
#endif // zjh
#include<bits/stdc++.h>
#define INF 0x3f3f3f3f
#define ll long long
#define Vi vector<int>
#define RCL(a,b,c,d) memset(a,b,sizeof(c)*(d))
#define tomin(a,...) ((a)=min({(a),__VA_ARGS__}))
#define tomax(a,...) ((a)=max({(a),__VA_ARGS__}))
#define FOR(i,a,b) for(int i(a); i<=(int)(b); ++i)
#define DOR(i,a,b) for(int i(a); i>=(int)(b); --i)
#define EDGE(g,i,x,y) for(int i(g.h[x]),y(g[i].v); ~i; y=g[i=g[i].nxt].v)
using namespace std;
constexpr int N(3e4+10);

struct Ecat {
#define DE(...) E(#__VA_ARGS__,__VA_ARGS__)
	template<class T>void operator ()(const char *fmt,T a) { cerr<<fmt<<':'<<a<<endl; }

	template<class T,class...Types>void operator ()(const char *fmt,T a,Types...args) {
		while(*fmt^',')cerr<<*fmt++;
		return cerr<<':'<<a<<", ",(*this)(++fmt,args...);
	}
} E;

void init(int _ID,int _Cas);

vector<int> perm(int n);

#ifndef zjh
namespace grader {
    int n, m;
    std::vector<int> p;
    int ask(std::vector<int> w) {
        std::vector<int> s(n);
        for (int x: w) s[x] = 1;
        for (int i = 0; i < n; i++)
            if (!s[i])
                return i;
        return n;
    }
    int query(int l, int r) {
        if (l < 0 or r > n - 1 or l > r) {
            std::cerr << "l,r:Invalid operation." << std::endl;
            exit(1);
        }
        m++;
        return ask(std::vector<int>(p.begin() + l, p.begin() + r + 1));
    }
}

int query (int l, int r) {
    return grader::query(l, r);
}

signed main() {
	int TB(clock());
	freopen("In.txt","r",stdin);
	int c, t, m = 0;
    std::cin >> c >> t;
    init(c, t);
    for (int i = 1; i <= t; i++) {
        int n;
        std::cin >> n;
        std::vector<int> p(n);
        for (int j = 0; j < n; j++) std::cin >> p[j];
        grader::n = n;
        grader::m = 0;
        grader::p = p;
        auto q = perm(n);

        DE(n,m,"Input:p");
        FOR(i,0,n-1)cerr<<p[i]<<' ';
        cerr<<endl;

        DE(n,m,"Output:q");
        FOR(i,0,n-1)cerr<<q[i]<<' ';
        cerr<<endl;

        if (static_cast<int>(q.size()) != n) {
            std::cerr << "length:Invalid operation." << std::endl;
            exit(1);
        }
        std::vector<int> f(n,0);
        for (int j = 0; j < n; j++) {
//			DE(j,q[j]);
            if (q[j] < 0 or q[j] > n - 1 or f[q[j]]) {
//				DE(j,q[j],f[q[j]]);
                std::cerr << "Perm:Wrong answer." << std::endl;
				exit(1);
            }
            f[q[j]] = 1;
//			DE(j,q[j]);
        }
        for (int l = 0; l < n; l++)
            for (int r = l + 1; r < n; r++) {
                int resp = grader::ask(std::vector<int>(p.begin() + l, p.begin() + r + 1));
                int resq = grader::ask(std::vector<int>(q.begin() + l, q.begin() + r + 1));
                if (resp != resq) {
                    std::cerr << "Number:Wrong answer." << std::endl;
					exit(1);
                }
            }
        m = std::max(m, grader::m);
    }
    std::cerr << "Correct.\n" << m << std::endl;

    int TE(clock());
    cerr<<"TIME:"<<(TE-TB)/1000<<endl;
    return 0;
}
#endif // zjh

int ID,Cas,n;

void init(int _ID,int _Cas) { ID=_ID,Cas=_Cas; }

namespace Sub1 {
	constexpr int N(10+10);

	bool Check() {
		if(1<=ID&&ID<=3)return true;
		return !ID&&n<=10;
	}

	bool Ans;
	bool vis[N];
	int res[N];
	int f[N][N];

	void dfs(int u) {
		if(u>=n) {
			Ans=true;
//			DE("Ans:");
//			FOR(i,0,n-1)cerr<<res[i]<<' ';
//			cerr<<endl;
			return;
		}
		FOR(i,0,n-1)if(!vis[i]) {
			res[u]=i;

			bool flag(true);
			static bool mark[N];
			FOR(j,0,n)mark[j]=false;
			int it(0);
			DOR(j,u,0) {
				mark[res[j]]=true;
				while(mark[it])++it;
				if(f[j][u]!=it) {
					flag=false;
					break;
				}
			}
			if(!flag)continue;

			vis[i]=true,dfs(u+1),vis[i]=false;

			if(Ans)return;
		}
	}

	Vi Main() {
//		DE("Sub1");
		FOR(l,0,n-1)FOR(r,l,n-1)f[l][r]=query(l,r);

		Ans=false,dfs(0);

		return vector<int>(res,res+n);
	}
}

namespace SubA {
	int f[N];

	bool Check() {
		if(9<=ID&&ID<=10)return true;
		return false;
	}

	Vi Main() {
		f[0]=1;
		FOR(i,1,n-1)f[i]=query(0,i);

		int lst(0);
		Vi ans(n,-1);
		ans[0]=0;
		FOR(i,1,n-1)if(f[i]!=f[i-1]) {
			ans[i]=f[i-1];
			FOR(j,f[i-1]+1,f[i]-1) {
				while(~ans[lst])++lst;
				ans[lst]=j;
			}
		}
		FOR(j,f[n-1]+1,n-1) {
			while(~ans[lst])++lst;
			ans[lst]=j;
		}

		return ans;
	}
}

int Find(int l=0,int r=n-1) {
	if(l==r)return l;
	int mid((l+r)>>1);
	return query(l,mid)?Find(l,mid):Find(mid+1,r);
}

namespace Sub {
	int pos;

	Vi Main() {
		pos=Find();

		int l(pos),r(pos),nl(pos),nr(pos),cur(1);
		Vi ans(n,-1);
		ans[pos]=0;

		int lstr(-1),tmp(-1);
		while(l>0||r<n-1) {
			int nxt(-1);
			if(r!=lstr)tmp=query(0,lstr=r);
			if(l>0&&tmp!=cur) {
				while(l>1) {
					nxt=query(--l,r);
					if(nxt!=cur) {
						ans[l]=cur;
						break;
					}
				}
				if(!~nxt||nxt==cur)ans[l=0]=cur,nxt=tmp;
			} else {
				while(r<n-1) {
					nxt=query(l,++r);
					if(nxt!=cur) {
						ans[r]=cur;
						break;
					}
				}
			}

			FOR(i,cur+1,nxt-1) {
				while(~ans[nr]&&nr+1<r)++nr;
				if(!~ans[nr]) {
					ans[nr]=i;
					continue;
				}
				while(~ans[nl]&&nl-1>l)--nl;
				ans[nl]=i;
			}

			cur=nxt;
		}
		FOR(i,cur+1,n-1) {
			while(~ans[nr]&&nr<n-1)++nr;
			if(nr<n&&!~ans[nr]) {
				ans[nr]=i;
				continue;
			}
			while(~ans[nl]&&nl>0)--nl;
			ans[nl]=i;
		}

		return ans;
	}
}

Vi perm(int _n) {
	n=_n;

	if(Sub1::Check())return Sub1::Main();
	if(SubA::Check())return SubA::Main();
	return Sub::Main();

	Vi ans(n,0);
	iota(ans.begin(),ans.end(),0);
	return ans;
}

// g++ grader.cpp perm.cpp -o perm -std=gnu++14 -O2 -static
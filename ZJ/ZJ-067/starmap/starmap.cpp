#define zjh "starmap"
#ifdef zjh
#include "starmap.h"
#endif // zjh
#include<bits/stdc++.h>
#define INF 0x3f3f3f3f
#define ll long long
#define RCL(a,b,c,d) memset(a,b,sizeof(c)*(d))
#define tomin(a,...) ((a)=min({(a),__VA_ARGS__}))
#define tomax(a,...) ((a)=max({(a),__VA_ARGS__}))
#define FOR(i,a,b) for(int i(a); i<=(int)(b); ++i)
#define DOR(i,a,b) for(int i(a); i>=(int)(b); --i)
#define EDGE(g,i,x,y) for(int i(g.h[x]),y(g[i].v); ~i; y=g[i=g[i].nxt].v)
using namespace std;
constexpr int N(500+10);

struct Ecat {
#define DE(...) E(#__VA_ARGS__,__VA_ARGS__)
	template<class T>void operator ()(const char *fmt,T a) { cerr<<fmt<<':'<<a<<endl; }

	template<class T,class...Types>void operator ()(const char *fmt,T a,Types...args) {
		while(*fmt^',')cerr<<*fmt++;
		return cerr<<':'<<a<<", ",(*this)(++fmt,args...);
	}
} E;

void init(int _ID,int _Cas);

void starmap(int _n, int _m, int _k, int _p, std::vector<int> _u, std::vector<int> _v);

#ifndef zjh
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
//		FOR(i,0,n-1) {
//			FOR(j,i+1,n-1)cerr<<B[i].ask(j);
//			cerr<<endl;
//		}
        std::cout << c << ' ' << (r == c) << std::endl;
    }
}
void report(int c) {
    grader::report(c);
}
void invert(std::vector<int> s) {
    grader::invert(s);
}

signed main() {
	freopen("starmap4.in","r",stdin);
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
#endif

bitset<N> e[N];
int ID,Cas,n,m,K,P;

void init(int _ID,int _Cas) { ID=_ID,Cas=_Cas; }

vector< vector<int> > _Inv;

int cnt0[N];

void Invert(vector<int> &s) {
	_Inv.push_back(s);
	bitset<N> tmp;
	for(int j:s)tmp[j]=1;
	for(int i:s) {
		e[i]^=tmp,cnt0[i]=0;
		FOR(j,max(i+1,m+1),n)cnt0[i]+=!e[i][j];
	}
}

int Count() {
//	FOR(i,1,n) {
//		FOR(j,i+1,n)cerr<<e[i][j];
//		cerr<<endl;
//	}

	int cnt(0);
	FOR(i,1,n)FOR(j,i+1,n)cnt+=e[i][j];
//	DE(cnt);
	return cnt;
}

void Output() {
	report(Count());
	for(auto x:_Inv)invert(x);
}

namespace Sub3 {
	bool Check() { return K==3; }

	void Main() {
		vector<int> s;
		FOR(i,1,n-1)if(!e[i][n]) {
			s.push_back(i);
			if((int)s.size()>=2)s.push_back(n),Invert(s),s.clear();
		}

		Output();
	}
}

namespace Sub {
	bool vis[N];
	int idx[N];

	vector<pair<int,int> > vec;

	void Main() {
		vector<int> s;
		FOR(i,m+1,n)s.push_back(i);

		FOR(i,1,m)idx[i]=i;
		sort(idx+1,idx+m+1,[](int x,int y) { return cnt0[x]>cnt0[y]; });

		FOR(i,1,m-1) {
			int u(idx[i]),v(idx[i+1]);
			if(vis[u]||vis[v])continue;
			if(2*(cnt0[u]+cnt0[v])>2*K-3) {
				vis[u]=vis[v]=true;
				vec.push_back({u,v});
			}
		}

		FOR(i,0,vec.size()-2) {
			auto p(vec[i]);
			int u(p.first),v(p.second);
			s.push_back(u),s.push_back(v);
			Invert(s);
			s.pop_back(),s.pop_back();
		}

		if(!vec.empty()) {
			int Cnt0(0);
			FOR(i,m+1,n)FOR(j,i+1,n)Cnt0+=e[i][j];

			int u(vec.back().first),v(vec.back().second);
			Cnt0+=cnt0[u]+cnt0[v];
			if(Cnt0*2>K*(K-1)/2) {
				s.push_back(u),s.push_back(v);
				Invert(s);
				s.pop_back(),s.pop_back();
			}
		}

		Output();
		vec.clear();
		FOR(i,1,m)vis[i]=false;
	}
}

void starmap(int _n, int _m, int _k, int _p, std::vector<int> _u, std::vector<int> _v) {
	n=_n,m=_m,K=_k,P=_p;
	FOR(i,1,n)FOR(j,1,n)e[i][j]=false;
	FOR(i,0,m-1) {
		int u(_u[i]),v(_v[i]);
		e[u][v]=e[u][v]=1;
	}

	m=n-(K-2);
	FOR(i,1,n)cnt0[i]=0;
	FOR(i,1,n)FOR(j,max(i+1,m+1),n)cnt0[i]+=!e[i][j];

	_Inv.clear();

	FOR(i,1,n) {
		int it(i+1);
		while(true) {
			vector<int> s {i};
			while(it<=n) {
				if(!e[i][it])s.push_back(it);
				++it;
				if((int)s.size()>=K)break;
			}
			if((int)s.size()==K) {
				Invert(s);
				continue;
			}
			if((int)s.size()<=1)break;
			DOR(j,n,max(i+1,n-(K-2)+1))if(e[i][j]) {
				s.push_back(j);
				if((int)s.size()>=K)break;
			}
			if((int)s.size()==K)Invert(s);
			break;
		}
	}

	if(Sub3::Check())return Sub3::Main();
	return Sub::Main();
}
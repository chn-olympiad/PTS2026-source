// last dance.
#include<bits/stdc++.h>
using namespace std;
// #define int long long
#define F(i, l, r) for(int i = (l); i <= (r); ++i)
#define dF(i, r, l) for(int i = (r); i >= (l); --i)
#define pb push_back
#define fi first 
#define se second
#define vi vector<int>
#define pii pair<int, int>

template<typename T> void debug(string s, T x) {
	cerr<<"["<<s<<"] = [" << x << "]\n";
}
template<typename T, typename... Args> void debug(string s, T x, Args... args) {
	int t = 0;
	F(i, 0, (int)s.size()-1) if(s[i] == '(') t++;
	else if(s[i] == ')') t--;
	else if(s[i] == ',' && !t) {
		cerr<<"["<<s.substr(0, i)<<"] = [" << x << "] | ";
		debug(s.substr(s.find_first_not_of(' ', i + 1)), args...);
		break;
	}
}

#ifdef orzz
#define Debug(...) debug(#__VA_ARGS__, __VA_ARGS__)
#else
#define Debug(...)
#endif

int ri() {
	int x = 0, f = 1;
	char c = getchar();
	while(c<'0'||c>'9') {
		if(c == '-') f = -1;
		c = getchar();
	}
	while(c>='0'&&c<='9') {
		x=x*10+c-48;
		c = getchar();
	} return x *f;
}

const int _ = 2e5+5;
const int mod = 998244353;

#include "starmap.h"

int C, n, m, k, p;

void init(int c, int t) {
	C = c;
    return;
}

int du[_]; bitset<505> vs[505];

namespace part1 {
	void solve() {
		int ans = n*(n-1)/2;
		int res = 0;
		F(i, 1, n) res+=(du[i]%2);
		report(ans-res/2);
		Debug(ans-res/2);
		while(1) {
			bool flg = 0;
			F(i, 1, n) if(vs[i].count() > 1) {
				int v1 = vs[i]._Find_first();
				int v2 = vs[i]._Find_next(v1);
				assert(v1 != v2 && vs[i][v1] && vs[i][v2]);
				// Debug(v1, v2, i);
				invert(vi{v1, v2, i});
				vs[i].flip(v1), vs[i].flip(v2), vs[v1].flip(v2);
				vs[v1].flip(i), vs[v2].flip(i), vs[v2].flip(v1);
				flg = 1;
				// break;
			}
			if(!flg) break;
		}
	}
}

mt19937 rnd(chrono::steady_clock::now().time_since_epoch().count());

namespace part2 {
	vector<vi> Ans;
	bitset<505> Cur, Cur2;
	void solve() {
		Ans.clear();
		vector<vi> A;
		auto work = [&](vi s) -> void {
			for(int v1:s) for(int v2:s) if(v1!=v2) vs[v1].flip(v2);
		};
		F(s, 0, (1<<n) -1) if(__builtin_popcount(s) == k) {
			vi B;
			F(j, 1, n) if(s>>(j-1)&1) B.pb(j);
			A.pb(B);
			// if(rnd()%100==0) Ans.pb(B), work(B);
		}
		while(1) {
			auto chk = [&](vi s) -> bool {
				Cur.reset();
				for(int v : s) Cur.set(v);
				int num = 0;
				for(int j : s) {
					Cur2 = Cur;
					Cur2 &= vs[j];
					num += Cur2.count();
				}
				assert(num%2==0);
				if(num/2 > k*(k-1)/2/2) return 1;
				return 0;
			};
			bool flg = 0;
			for(auto s : A) if(chk(s)) {
				Ans.pb(s);
				// for(int v : s) cerr<<v<<' '; cerr << " @@\n";
				work(s);
				flg = 1;
				break;
			}
			if(!flg) break;
		}
		int ans = 0;
		F(i, 1, n) ans += vs[i].count();
		// Debug(ans);
		ans=n*(n-1)/2-ans/2;
		// Debug("2", ans);
		report(ans);
		for(vi s : Ans) {
			invert(s);
		}
	}
}

void starmap(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v) {
	::n = n, ::m = m, ::k = k, ::p = p;
	F(i, 1, n) vs[i].reset();
	F(i, 1, n) F(j, 1, n) if(i != j) vs[i][j] = 1;
	F(i, 1, n) du[i] = (n-1);
	F(i, 0, m - 1) {
		vs[u[i]][v[i]] = 0;
		vs[v[i]][u[i]] = 0;
		du[u[i]]--, du[v[i]]--;
	}
	if(k == 3) part1::solve();
	else part2::solve();
	// if(C >=5&&C<=7) {
		// part1::solve();
	// } else 
		// part2::solve();
	
	// invert(std::vector<int>{1, 3});
    // invert(std::vector<int>{1, 4});
    // invert(std::vector<int>{2, 4});
    // invert(std::vector<int>{3, 4});
	// Debug(ans, res, n-res);
}


#ifdef orzz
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
    	// Debug("add", u, v);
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
    	// Debug("invert");
        m++;
        Bitset G(n);
        for (int i = 0; i < k; i++) {
            ensure(1 <= s[i] and s[i] <= n and !G.ask(s[i] - 1));
            G.set(s[i] - 1);
        }
        for (int i = 0; i < n; i++)
            if (G.ask(i)) {
                G.reset(i);
                B[i] ^= G;
            }
    }
    void output() {
        int r = 0;
        for (int i = 0; i < n; i++)
            r += B[i].count();
        Debug(r);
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
	// freopen("starmap1.in", "r", stdin);
    int c, t;
    std::cin >> c >> t;
    init(c, t);
    for (int i = 1; i <= t; i++) {
        int n, m, k, p;
        std::cin >> n >> m >> k >> p;
        Debug(n, m, k, p);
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
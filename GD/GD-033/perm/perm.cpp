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

#include "perm.h"

void init(int c, int t) {
    return;
}

map<pii, int> mp;

int N;

int qry(int l, int r) {
	if(l==0&&r==N-1) return N;
	if(mp.find({l, r}) != mp.end()) return mp[{l, r}];
	return mp[{l, r}] = query(l, r);
}

std::vector<int> perm(int n) {
	::N = n;
	mp.clear();
	int p0 = -1, pl = 0, pr = n-1;
	F(i, 1, (n+1)/2) {
		if(qry(0, pr)==0) {
			p0 = pr+1;
			break;
		}
		if(qry(pl, n - 1)==0){
			p0 = pl-1;
			break;
		}
		pl++, pr--;
	}
	// {
	// 	int L = 0, R = n - 1, mid;
	// 	while(L <= R) {
	// 		mid = (L+R)>>1;
	// 		if(qry(0, mid)>0) p0 = mid, R = mid - 1;
	// 		else L = mid+1;
	// 	}
	// }
	assert(~p0);
	vi ans(n, 0);
	static bool vis[_];
	F(i, 0, n - 1) vis[i] = 0;
	vis[0] = 1;
	vector<pii> A;
	int l = p0, r = p0, nw = qry(l, n - 1);
	while(l != 0) {
		l--;
		int w = qry(l, n - 1);
		if(w > nw) {
			vis[nw] = 1;
			ans[l] = nw;
			A.pb({l, 1});
			nw = w;
		}
	}
	nw = qry(0, r);
	while(r != n-1) {
		r++;
		int w = qry(0, r);
		if(w>nw) {
			vis[nw] = 1;
			ans[r] = nw;
			A.pb({r, 2});
			nw = w;
		}
	}
	sort(A.begin(), A.end(), [&](pii x, pii y) { return ans[x.fi]<ans[y.fi]; });
	vi B;
	F(i, 0, n - 1) if(!vis[i]) B.pb(i);
	reverse(B.begin(), B.end());
	// for(int v : B) Debug("B", v);
	l = p0, r = p0;
	for(auto [b, a] : A) {
		if(a==2) {
			while(r + 1 <= b) {
				r++;
				if(!ans[r]) {
					assert(!B.empty());
					ans[r] = B.back();
					B.pop_back();
				}
			}
		} else {
			while(l-1>=b) {
				l--;
				if(!ans[l]) {
					// Debug("P", l);
					assert(!B.empty());
					ans[l] = B.back();
					B.pop_back();
				}
			}
		}
	}
	// F(i, 0, n - 1) Debug(i, ans[i]);
	return ans;
}

#ifdef orzz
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
            std::cout << "Invalid operation." << std::endl;
            exit(0);
        }
        m++;
        return ask(std::vector<int>(p.begin() + l, p.begin() + r + 1));
    }
}
int query (int l, int r) {
    return grader::query(l, r);
}

signed main() {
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
        if (static_cast<int>(q.size()) != n) {
            std::cout << "Invalid operation." << std::endl;
            return 0;
        }
        std::vector<int> f(n);
        for (int j = 0; j < n; j++) {
            if (q[j] < 0 or q[j] > n - 1 or f[q[j]]) {
                std::cout << "Wrong answer." << std::endl;
                return 0;
            }
            f[q[j]] = 1;
        }
        for (int l = 0; l < n; l++)
            for (int r = l + 1; r < n; r++) {
                int resp = grader::ask(std::vector<int>(p.begin() + l, p.begin() + r + 1));
                int resq = grader::ask(std::vector<int>(q.begin() + l, q.begin() + r + 1));
                if (resp != resq) {
                    std::cout << "Wrong answer." << std::endl;
                    return 0;
                }
            }
        m = std::max(m, grader::m);
    }
    std::cout << "Correct.\n" << m << std::endl;
    return 0;
}
#endif
#include <bits/stdc++.h>
#include "perm.h"
auto ckmin = [](auto& lhs, const auto& rhs) {
	return rhs < lhs ? lhs = rhs, true : false;
};
auto ckmax = [](auto& lhs, const auto& rhs) {
	return lhs < rhs ? lhs = rhs, true : false;
};
auto binarySearch = [](auto lo, auto up, auto&& pred) {
	lo--, up++;
	while (lo + 1 < up) {
		auto mid = (lo + up) >> 1;
		(pred(mid) ? up : lo) = mid;
	}
	return up;
};
#define F(i, j, k) for (int i = (j); i <= (k); i++)
#define DF(i, j, k) for (int i = (j); i >= (k); i--)
#define fir(i, j, k) for (int i = (j); i < (k); i++)
#define all(x) begin(x), end(x)
#define all1(x) begin(x) + 1, end(x)
#define Range(x, l, r) begin(x) + l, begin(x) + r + 1
#define MP(...) make_pair(__VA_ARGS__)
#define sz(x) int(x.size())
using namespace std;
using i64 = long long;
using u64 = unsigned long long;
using uint = unsigned;
using lf = double;
using i128 = __int128_t;
using u128 = unsigned __int128_t;
using pii = pair<int, int>;
using vi = vector<int>;
#define vla vector
#define pb emplace_back
template <typename T1, typename T2>
ostream& operator << (ostream& os, pair<T1, T2> a) {
	return os << "(" << a.first << ", " << a.second << ")";
}
template <typename T>
ostream& operator << (ostream& os, vla<T> a) {
	os << "{";
	fir (i, 0, sz(a)) {
		os << (i == 0 ? "" : ", ");
		os << a[i];
	}
	return os << "}";
}
#ifdef LOCAL
void debugg(auto&& ... x) {
	int tot = 0;
	((cerr << (tot++ ? ", " : "") << x), ...);
}
#define debug(...) cerr << "#" << __LINE__ << ": {", debugg(#__VA_ARGS__), cerr << "} = {", debugg(__VA_ARGS__), cerr << "}\n"
#else
#define debug(...) void(0)
#endif

void init(int c, int t) {

}
vi perm(int n) {
	vi q0(n, -1), qn(n, -1);
	auto safequery = [&](int l, int r) {
		#ifdef LOCAL
			assert(l >= 0);
			assert(r < n);
		#endif
		if (l > r) return 0;
		if (l == 0 && r == n - 1) return n;
		if (l == 0) {
			if (q0[r] != -1) return q0[r];
			return q0[r] = query(l, r);
		} else {
			#ifdef LOCAL
				assert(r == n - 1);
			#endif
			if (qn[l] != -1) return qn[l];
			return qn[l] = query(l, r);
		}
	};
	int p = 0;
	while (p < n && safequery(p, n - 1)) p++;
	p--;
	vi pre_min(n), suf_min(n), ans(n, -1);
	F (i, 0, p - 1) {
		pre_min[i] = safequery(i + 1, n - 1);
	}
	F (i, p + 1, n - 1) {
		suf_min[i] = safequery(0, i - 1);
	}
	vla<pii> pos;
	vi vis(n);
	vis[0] = true;
	ans[p] = 0;
	F (i, 0, p - 1) {
		if (i == 0 || pre_min[i] != pre_min[i - 1]) vis[pre_min[i]] = true, ans[i] = pre_min[i];
	}
	DF (i, n - 1, p + 1) {
		if (i == n - 1 || suf_min[i] != suf_min[i + 1]) vis[suf_min[i]] = true, ans[i] = suf_min[i];
	} 
	// F (i, 0, p - 1) cerr << pre_min[i] << " \n"[i == p - 1];
	// F (i, p + 1, n - 1) cerr << suf_min[i] << " \n"[i == n - 1];
	F (i, 0, p - 1) {
		if (ans[i] == -1) {
			pos.pb(pre_min[i], i);
		}
	}
	F (i, p + 1, n - 1) {
		if (ans[i] == -1) {
			pos.pb(suf_min[i], i);
		}
	}
	sort(all(pos));
	int tot = n - 1;
	DF (i, sz(pos) - 1, 0) {
		while (tot >= 0 && vis[tot]) tot--;
		ans[pos[i].second] = tot;
		vis[tot] = true;
	}
	// debug(ans, n);
	return ans;
}

#ifdef LOCAL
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
int main() {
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
            assert(false);
            return 0;
        }
        std::vector<int> f(n);
        for (int j = 0; j < n; j++) {
            if (q[j] < 0 or q[j] > n - 1 or f[q[j]]) {
                std::cout << "Wrong answer. NOT Perm :( by rhineofts" << std::endl;
	            assert(false);
                return 0;
            }
            f[q[j]] = 1;
        }
        for (int l = 0; l < n; l++)
            for (int r = l + 1; r < n; r++) {
                int resp = grader::ask(std::vector<int>(p.begin() + l, p.begin() + r + 1));
                int resq = grader::ask(std::vector<int>(q.begin() + l, q.begin() + r + 1));
                if (resp != resq) {
                	debug(l, r, "WA!");
                	debug(vi(Range(p, l, r)), resp);
                	debug(vi(Range(q, l, r)), resq);
                    std::cout << "Wrong answer. NOT same :(" << std::endl;
		            assert(false);
                    return 0;
                }
            }
        m = std::max(m, grader::m);
	    assert(grader::m <= n);
    }
    std::cout << "Correct.\n" << m << std::endl;
    return 0;
}
#endif
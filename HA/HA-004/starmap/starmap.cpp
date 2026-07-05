#include "starmap.h"
#include <bits/stdc++.h>
using namespace std;
namespace ns {
    int n, k, p, m;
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
        B.assign(n, n);
    }
    void add(int u, int v) {
        B[--u].set(--v);
    }
    void invert(const std::vector<int> &s) {
        ensure(static_cast<int>(s.size()) == k);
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
    int get() {
        int r = 0;
        for (int i = 0; i < n; i++)
            r += B[i].count();
        return r;
    }
}
void init(int c, int t) {
    return;
}
void starmap(int n, int m, int k, int p, vector<int> u, vector<int> v) {
    ns::n = n, ns::k = k, ns::p = p;
    ns::init();
    for (int j = 0; j < m; j++)
        ns::add(u[j], v[j]);
    vector<vector<int>> res;
    while (true) {
    	vector<int> vec; bool flag = false;
	    function<void(int, int)> dfs = [&](int p, int num) {
	    	if (flag) return;
	    	if (p == k + 1) {
	    		int ans0 = ns::get();
	    		ns::invert(vec);
	    		int ans1 = ns::get();
	    		if (ans1 > ans0) flag = true, res.push_back(vec);
	    		else ns::invert(vec);
	    		return;
			}
			for (int i = num; i <= n; i++) {
				vec.push_back(i);
				dfs(p + 1, i + 1);
				vec.pop_back();
				if (flag) return;
			}
		};
		dfs(1, 1);
		if (!flag) break;
	}
    report(ns::get());
    for (auto &vec : res)
    	invert(vec);
}

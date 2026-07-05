#include <bits/stdc++.h>
#include "starmap.h"
#define ll long long
using namespace std;
const int N = 100 + 10;

ll nn,mm,kk,pp;

vector<ll> adj[N];
vector<bitset<64>> ch;

bool f[N][N];

void init(int c, int t) {
    return;
}

void dfsch(ll p, bitset<64> a) {
    if(a.count() == kk) {
        ch.push_back(a);
        return;
    }

    if(a.count() > kk) {
        return;
    }

    if(p == nn + 1) {
        return;
    }

    dfsch(p+1, a);
    a[p] = 1;
    dfsch(p+1, a);
}

struct node {
    int cost;
    bitset<64> bs;

    bool operator < (const node& nd) const {
        return cost < nd.cost;
    }
};

vector<int> getords(bitset<64> bs)  {
    vector<int> res;
    for(int i=1;i<=nn;i++) {
        if(bs[i])
            res.push_back(i);
    }
    return res;
}

int getcost(vector<int> ords) {
    int cost = 0;
    for(int i=0;i<ords.size();i++) {
        for(int j=i+1;j<ords.size();j++) {
            int u = ords[i], v=ords[j];
            if(f[u][v] == false) {
                cost++;
            } else {
                cost--;
            }
        }
    }

    return cost;
}

void apply(vector<int> ords) {
    for(int i=0;i<ords.size();i++) {
        for(int j=i+1;j<ords.size();j++) {
            int u = ords[i], v=ords[j];
            if(f[u][v] == false) {
                f[u][v] = true;
            } else {
                f[u][v] = false;
            }
        }
    }
}

void starmap(int n, int m, int k, int p, vector<int> u, vector<int> v) {
    nn = n;
    mm = m;
    kk = k;
    pp = p;

    for(int i=0;i<N;i++) {
        adj[i].clear();
    }
    ch.clear();

    memset(f, 0, sizeof f);

    for(int i=0;i<m;i++) {
        adj[u[i]].push_back(v[i]);
        adj[v[i]].push_back(u[i]);
    }

    dfsch(1, bitset<64>(0));

    // for(auto c:ch) {
    //     for(int i=1;i<=n;i++) {
    //         cerr<<c[i];
    //     }
    //     cerr<<"\n";
    // }

    int ans = 0;
    for(int i=1;i<=p;i++) {
        priority_queue<node> pq;

        for(auto c:ch) {
            vector<int> ords = getords(c);
            int cost = getcost(ords);

            pq.push({cost, c});
        }

        auto tmp = pq.top();
        pq.pop();

        if(tmp.cost <= 0) {
            break;
        }

        auto ords = getords(tmp.bs);
        ans += tmp.cost;

        apply(ords);

        // cerr<<i<<" "<<ans<<" ";
        // for(int i=1;i<=n;i++) {
        //     cerr<<tmp.bs[i];
        // }
        // cerr<<"\n";
    }

    report(ans);
}

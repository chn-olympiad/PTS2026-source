#include<bits/stdc++.h>
#include "starmap.h"

int tid;

void init(int c, int t) {
    tid = c;
    return;
}

int cnt_sta;
std::vector<int> state;
std::vector<int> son[50000];
int siz[50000];
void bbq(int n, int k) {
    state.clear();
    int tll = -1;
    cnt_sta = 0;
    for(int i = 0, j, cnt; i < (1 << n); i ++) {
        j = i;
        cnt = 0;
        while(j) {
            cnt ++;
            j &= j - 1;
        }
        if(cnt == k) {
            cnt_sta ++;
            state.push_back(i);
            tll ++;
            son[tll].clear();
            siz[tll] = 0;
            for(j = 1; j <= n; j ++) if((i >> (j - 1)) & 1) {
                son[tll].push_back(j);
                siz[tll] ++;
            }
        }
    }
    //std::cout << cnt_sta << '\n';
}

constexpr int maxn = 505;
int mp[maxn][maxn];
int deg[maxn];
std::set<int> st[3];
bool link(int x, int y) {
    if(x > y) std::swap(x, y);
    return mp[x][y];
}

struct Move {
    int x, y, z;
    Move(int _x = 0, int _y = 0, int _z = 0) : x(_x), y(_y), z(_z) {}
} stak[2000000];
int topS;

int cur_stak[2000000];

void starmap(int n, int m, int k, int p, std::vector<int> u, std::vector<int> v) {
    if(k == 3) {
        for(int i = 1; i < n; i ++) for(int j = i + 1; j <= n; j ++) mp[i][j] = 1;
        for(int i = 0, uu, vv; i < m; i ++) {
            uu = u[i], vv = v[i];
            if(uu > vv) std::swap(uu, vv);
            mp[uu][vv] = 0;
        }
        for(int i = 1; i <= n; i ++) deg[i] = 0;
        for(int i = 1; i < n; i ++) for(int j = i + 1; j <= n; j ++) if(mp[i][j]) deg[i] ++, deg[j] ++;
        st[0].clear();
        st[1].clear();
        st[2].clear();
        topS = 0;
        for(int i = 1, bel; i <= n; i ++) {
            st[bel = (deg[i] > 2 ? 2 : deg[i])].insert(i);
            //std::cout << "i:" << i << ", bel:" << bel << '\n';
        } //std::cout << '\n';
        int poi = 0, v1 = 0, v2 = 0;
        while(!st[2].empty()) {
            //cerr << 1;
            poi = *st[2].begin();
            v1 = v2 = 0;
            for(int i = 1; i <= n; i ++) {
                if(link(i, poi)) {
                    if(v1) {
                        v2 = i;
                        break;
                    }
                    else v1 = i;
                }
            }
            st[2].erase(poi);
            st[(deg[v1] > 2 ? 2 : deg[v1])].erase(v1);
            st[(deg[v2] > 2 ? 2 : deg[v2])].erase(v2);
            deg[poi] -= mp[std::min(poi, v1)][std::max(poi, v1)] + mp[std::min(poi, v2)][std::max(poi, v2)];
            deg[v1] -= mp[std::min(poi, v1)][std::max(poi, v1)] + mp[std::min(v1, v2)][std::max(v1, v2)];
            deg[v2] -= mp[std::min(poi, v2)][std::max(poi, v2)] + mp[std::min(v1, v2)][std::max(v1, v2)];
            mp[std::min(poi, v1)][std::max(poi, v1)] ^= 1;
            mp[std::min(poi, v2)][std::max(poi, v2)] ^= 1;
            mp[std::min(v1, v2)][std::max(v1, v2)] ^= 1;
            deg[poi] += mp[std::min(poi, v1)][std::max(poi, v1)] + mp[std::min(poi, v2)][std::max(poi, v2)];
            deg[v1] += mp[std::min(poi, v1)][std::max(poi, v1)] + mp[std::min(v1, v2)][std::max(v1, v2)];
            deg[v2] += mp[std::min(poi, v2)][std::max(poi, v2)] + mp[std::min(v1, v2)][std::max(v1, v2)];
            st[(deg[poi] > 2 ? 2 : deg[poi])].insert(poi);
            st[(deg[v1] > 2 ? 2 : deg[v1])].insert(v1);
            st[(deg[v2] > 2 ? 2 : deg[v2])].insert(v2);
            stak[++ topS] = Move(poi, v1, v2);
        }
        int ans = 0;
        for(int i = 1; i < n; i ++) for(int j = i + 1; j <= n; j ++) ans += !mp[i][j];
        report(ans);
        for(int x, y, z, i = 1; i <= topS; i ++) {
            x = stak[i].x, y = stak[i].y, z = stak[i].z;
            invert(std::vector<int> {x, y, z});
        }
    }
    else if(tid <= 4) {
        bbq(n, k);
        for(int i = 1; i < n; i ++) for(int j = i + 1; j <= n; j ++) mp[i][j] = 0;
        for(int i = 0, uu, vv; i < m; i ++) {
            uu = u[i], vv = v[i];
            if(uu > vv) std::swap(uu, vv);
            mp[uu][vv] = 1;
        }
        int maxdel, maxid;
        topS = 0;
        while(1) {
            maxdel = 0, maxid = -1;
            for(int i = 0, del; i < cnt_sta; i ++) {
                del = 0;
                for(int j = 1; j < siz[i]; j ++) {
                    for(int k = 0; k < j; k ++) {
                        if(mp[son[i][k]][son[i][j]]) del --;
                        else del ++;
                    }
                }
                if(del > maxdel) {
                    maxdel = del;
                    maxid = i;
                }
            }
            if(!maxdel) break;
            cur_stak[++ topS] = maxid;
            for(int j = 1; j < siz[maxid]; j ++) {
                for(int k = 0; k < j; k ++) {
                    mp[son[maxid][k]][son[maxid][j]] ^= 1;
                }
            }
        }
        int ans = 0;
        for(int i = 1; i < n; i ++) for(int j = i + 1; j <= n; j ++) ans += mp[i][j];
        report(ans);
        for(int i = 1; i <= topS; i ++) {
            invert(son[cur_stak[i]]);
        }
    }
    else {
        int ans = (n * (n - 1)) >> 1;
        report(ans);
    }
}
// g++ grader.cpp main.cpp -o starmap -std=gnu++14 -O2 -static

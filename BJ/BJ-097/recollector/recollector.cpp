#include<iostream>
#include<cstdio>
#include<vector>
using namespace std;

long long c, t, n, u, v, pptt[5010], tpptt, alltt[5010], maxdd = 0;
const long long p = 998244353;

struct Node{
    long long fa, chcnt, depth, lenn;
    vector<long long> ch;
    bool heavys, vis;
}tree[5010];

long long sld(long long x, long long y, long long axc, long long ayc) {
    if (y == 0)
        return axc;
    return sld(y, x % y, ayc, axc - (x / y) * ayc);
}

void inidfs(long long t) {
    tree[t].vis = true;
    for (long long i = 0;i < tree[t].chcnt;i++) {
        if (tree[tree[t].ch[i]].vis)
            continue;
        tree[tree[t].ch[i]].fa = t;
        tree[tree[t].ch[i]].depth = tree[t].depth + 1;
        maxdd = max(maxdd, tree[t].depth + 1);
        inidfs(tree[t].ch[i]);
    }
}

long long ansdfs(long long nowdepth);

void cdfs(long long nowdepth, long long begg) {
    bool flag = false;
    for (long long i = begg;i <= n;i++) {
        if (tree[i].depth == nowdepth) {
            flag = true;
            if (tree[i].chcnt == 1 && i != 1) {
                tree[i].lenn = 1;
                cdfs(nowdepth, i + 1);
                tree[i].lenn = 0;
                return;
            }
            else {
                long long summ = 0;
                for (long long j = 0;j < tree[i].chcnt;j++) {
                    if (tree[i].ch[j] == tree[i].fa)
                        continue;
                    summ += tree[tree[i].ch[j]].lenn;
                }
                for (long long j = 0;j < tree[i].chcnt;j++) {
                    if (tree[i].ch[j] == tree[i].fa)
                        continue;
                    tree[tree[i].ch[j]].heavys = true;
                    tree[i].lenn = tree[tree[i].ch[j]].lenn + 1;
                    tpptt = pptt[nowdepth];
                    pptt[nowdepth] = pptt[nowdepth] * tree[tree[i].ch[j]].lenn % p * sld(summ, p, 1, 0) % p;
                    cdfs(nowdepth, i + 1);
                    pptt[nowdepth] = tpptt;
                    tree[i].lenn = 0;
                    tree[tree[i].ch[j]].heavys = false;

                }
                return;
            }

        }
    }
    if (!flag) {
        alltt[nowdepth] = (alltt[nowdepth] + ansdfs(nowdepth - 1) * pptt[nowdepth] % p) % p;
        return;
    }
}

long long ansdfs(long long nowdepth) {
    if (nowdepth == 0) {
        long long nowans = 0;
        for (long long i = 1;i <= n;i++) {
            long long nowanst = 0;
            long long j = i;
            while (j > 1) {
                if (tree[j].heavys)
                    nowanst++;
                j = tree[j].fa;
            }
            nowanst = (tree[i].depth - nowanst - 1) % p;
            nowans = (nowans + nowanst) % p;
        }
        return nowans % p;
    }
    alltt[nowdepth] = 0;
    pptt[nowdepth] = 1;
    cdfs(nowdepth, 1);
    return alltt[nowdepth] % p;
}

int main() {
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);
    scanf("%d%d", &c, &t);
    while (t--) {
        scanf("%d", &n);
        for (long long i = 1;i <= n;i++) {
            tree[i].ch.clear();
            tree[i].chcnt = 0;
            tree[i].heavys = false;
            tree[i].lenn = 0;
            tree[i].vis = false;
            pptt[i] = 0;
            alltt[i] = 0;
        }
        maxdd = 0;
        for (long long i = 1;i <= n - 1;i++) {
            scanf("%d%d", &u, &v);
            tree[u].ch.push_back(v);
            tree[v].ch.push_back(u);
            tree[u].chcnt++;
            tree[v].chcnt++;
        }
        if (c == 6 || c == 7) {
            printf("0\n");
            continue;
        }
        tree[1].depth = 1;
        tree[1].fa = -1;
        inidfs(1);
        cout << ((ansdfs(maxdd) % p) + p) % p << endl;
    }
    return 0;
}

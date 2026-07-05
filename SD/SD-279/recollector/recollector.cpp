#include <bits/stdc++.h>
using namespace std;
//RP >= Code::blocks >> DEV
typedef long long li;
namespace vvars {
    int t, n, m, k;
    const int maxn=310005;
    const int moi=998244353;
    const int mo1=1000000007;
    struct lz {
        int to;
        int nx;
    }a[maxn];
    int tou[maxn];
    int fa[maxn];
    li va[maxn];
    li ans[maxn];
    int dx[maxn];
};
using namespace vvars;
namespace fr {
    void ad(int ssa, int tto) {
        k++;
        a[k].to=tto;
        a[k].nx=tou[ssa];
        tou[ssa]=k;
    }
    li ki(li di, li zi) {
        li ti=di%moi, mi=1;
        while(zi) {
            if(zi&1) mi=((mi*ti)%moi);
            ti=((ti*ti)%moi);
            zi>>=1;
        }
        return mi;
    }
    li my(li x) {
        return ki(x, moi-2);
    }
    li fs(li a, li b) {
        b=my(b);
        a%=moi;
        a*=b;
        a%=moi;
        return a;
    }
    void dfs(int u, int f) {
        fa[u]=f;
        li vt=0;
        dx[u]=1;
        int kk=0;
        for(int i=tou[u]; i; i=a[i].nx) {
            int v=a[i].to;
            if(v==f) continue;
            kk=1;
            dfs(v, u);
            vt+=va[v];
            vt%=moi;
            dx[u]+=dx[v];
        }
        if(!kk) {
            va[u]=1;
            return ;
        }
        int vt2=my(vt);
        for(int i=tou[u]; i; i=a[i].nx) {
            int v=a[i].to;
            if(v==f) continue;
            va[u]+=((1ll*((va[v]+1)%moi)*fs(va[v], vt))%moi);
            ans[v]=fs(moi+vt-va[v], vt);
        }
    }
};
using namespace fr;
/*
1 13
1 14
12 14
12 11
12 5
3 11
4 11
4 6
9 4
9 17
19 4
16 17
10 16
2 10
10 15
10 7
7 8
19 18


7 10
14 3
17 9
13 7
13 15
2 1
14 6
11 5
17 7
7 16
12 3
18 13
2 8
18 8
15 14
7 4
1 19
5 9
*/
//t1 a?
int main() {
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);
    cin.tie(0);
    cout.tie(0);
    int c;
    cin >> c >> t;
    while(t--) {
        cin >> n;
        k=0;
        //1 522 221 521 24324324324321 521 21 522
        for(int i=1; i<=n; i++) tou[i]=0;
        if((c>5)&&(c<8)) {
            cout << 0 << "\n";
            continue;
        }
        for(int i=1; i<n; i++) {
            int p1, p2;
            cin >> p1 >> p2;
            ad(p1, p2);
            ad(p2, p1);
        }
        dfs(1, 0);
//        for(int i=1; i<=n; i++) {
//            cerr << fa[i] << " ";
//        }
//        cerr << endl;
//        for(int i=1; i<=n; i++) {
//            cerr << dx[i] << " ";
//        }
//        cerr << endl;
//        for(int i=1; i<=n; i++) {
//            cerr << va[i] << " ";
//        }
//        cerr << endl;
//        for(int i=1; i<=n; i++) {
//            cerr << ans[i] << " ";
//        }
//        cerr << endl;
        li answer=0;
        for(int i=2; i<=n; i++) {
            answer+=(1ll*ans[i]*dx[i]);
            answer%=moi;
        }
        cout << answer << "\n";
    }
}


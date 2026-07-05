
#include <bits/stdc++.h>
#include "perm.h"

using namespace std;

//int query(int l, int r){
//    cerr << "?" << l << " " << r << "\n";
//    int x; cin >> x; return x;
//}

void init(int c, int t) {
    return;
}

vector<int> ans;
struct segv{int l, r, v, s, u; };//l,r;val,val on side s:0l/1r, unknown numb
vector<segv> sg;
segv gl, gr;

const int N = 3e4 + 100;
int pre[N], nxt[N];

void del(int x){nxt[pre[x]] = nxt[x]; pre[nxt[x]] = pre[x]; }

vector<int> perm(int n) {
    ans.clear(); sg.clear();
    for(int i = 0; i < n; i ++)ans.push_back(-1);

    int pl = 0, pr = n - 1, vl = query(1, n - 1), vr = query(0, n - 2), va = n;

    while(1){

//        cerr << pl << "," << pr << "->" << vl << "," << vr << "\n";

        if(pl == pr)break;

        if(vl < vr){
            sg.push_back({pl, pr, vr, 1, va}); va = vr;
            if(pl == pr - 1){pr --; break; }
            int pp = pr - 2;
            while(1){
                if(pp < pl){pr = pl; break; }
                int tv = query(pl, pp);
                if(tv < va){vr = tv, pr = pp + 1; break; }
                pp --;
            }
        }
        else{
            sg.push_back({pl, pr, vl, 0, va}); va = vl;
            if(pl + 1 == pr){pl ++; break; }
            int pp = pl + 2;
            while(1){
                if(pp > pr){pl = pr; break; }
                int tv = query(pp, pr);
                if(tv < va){vl = tv, pl = pp - 1; break; }
                pp ++;
            }
        }
    }

//    cerr << "P0:" << pl << "\n";

    int nv = 0;
    for(int i = 0; i <= n + 1; i ++)nxt[i] = i + 1, pre[i] = i - 1;

    int gv = 0;
    sg.push_back({pl, pl, 0, 0, 1});
    for(int i = sg.size() - 1; i >= 0 ; i --){
        int l = sg[i].l + 1, r = sg[i].r + 1, p;

//        cerr << l << "," << r << ":" << sg[i].v << "," << sg[i].s << "," << sg[i].u << "\n";

        if(sg[i].s){
            p = r;
            for(gv = sg[i].v; gv < sg[i].u; gv ++)ans[p - 1] = gv, del(p), p = pre[p];
        }
        else{
            p = l;
            for(gv = sg[i].v; gv < sg[i].u; gv ++)ans[p - 1] = gv, del(p), p = nxt[p];
        }
    }

//    for(int i = 0; i < ans.size(); i ++)cerr << ans[i] << " ";
//    cerr << "\n";

    return ans;
}

//signed main(){
//    int n; cin >> n;
//    perm(n);
//
//    return 0;
//}

//#include "perm.h"
//
//void init(int c, int t) {
//    return;
//}
//std::vector<int> perm(int n) {
//    query(0, 3);
//    query(3, 4);
//    query(1, 5);
//    query(3, 5);
//    return std::vector<int>{4, 2, 5, 3, 0, 1};
//}


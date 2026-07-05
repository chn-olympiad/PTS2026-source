#include <bits/stdc++.h>
#include "perm.h"
using namespace std;

const int N = 3e4+5;

void init(int c, int t) {

    return;
}
vector<int> perm(int n) {
    vector<int> ans;
    bitset<N> bk;

    ans.resize(n);
    bk = 0;
    for(int i = 0; i < n; i++) bk[i] = 1;
    int flag_p = 0;

    int l = 0, r = n-1;
    while(l <= r){
        int mid = (l+r) >> 1;
        if(query(l, mid) > 0){
            flag_p = mid;
            r = mid-1;
        }else l = mid+1;
    }

    ans[flag_p] = 0;
    bk[flag_p] = 0;
    int st = flag_p;
    int ansl = flag_p, ansr = flag_p;
    int ma = 0;
    while(!(ansl == 0 && ansr == n-1)){
        int flag_num = 0;
        if(query(0, ansr) <= ma+1){
            l = ansl+1, r = n-1;
            while(l <= r){
                int mid = (l+r) >> 1;
                int res = query(ansl, mid);
                if(res > ma+1){
                    flag_p = mid;
                    flag_num = res;
                    r = mid-1;
                }else l = mid+1;
            }
            if(!flag_num) break;

            ans[flag_p] = ++ma;
            bk[flag_p] = 0;
            for(int i = bk._Find_next(ansl-1); i < flag_p && ma < flag_num-1; i = bk._Find_next(i)){
                ans[i] = ++ma;
                bk[i] = 0;
            }
            // ma = flag_num;
            ansr = flag_p;
        }else{
            l = 0, r = ansr-1;
            while(l <= r){
                int mid = (l+r) >> 1;
                int res = query(mid, ansr);
                if(res > ma+1){
                    flag_p = mid;
                    flag_num = res;
                    l = mid+1;
                }else r = mid-1;
            }

            ans[flag_p] = ++ma;
            bk[flag_p] = 0;
            for(int i = bk._Find_next(flag_p); i <= ansr && ma < flag_num-1; i = bk._Find_next(i)){
                ans[i] = ++ma;
                bk[i] = 0;
            }
            // ma = flag_num;
            ansl = flag_p;
        }
    }
    for(int i = 0; i < n && ma < n; i++){
        if(i == st) continue;
        if(!ans[i]) ans[i] = ++ma;
    }
    // cout << ma << '\n';
    // for(int i:ans) printf("%d ", i);
    // puts("");
    // for(int i = 0; i < n; i++) printf("%c ", '0'+bk[i]);
    // puts("");
    // puts("done");
    return ans;
}

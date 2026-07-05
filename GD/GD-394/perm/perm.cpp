#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N = 3e4 + 10;

int Testid;
int ans[N];
bitset <N> vis;

vector<int> perm(int n){
    set <int> id;
    for(int i = 0; i <= n; i ++) ans[i] = -1, vis[i] = 0;
    for(int i = 0; i < n; i ++) id.insert(i);

    int L = 0, R = n - 1;
    int cur = 0;
    while(cur < n){
        int l = 0, r = L - 1, pos = -1, mex = n;
        if(cur == 0) l = 0, r = n - 1;
        while(l <= r){
            int mid = (l + r) >> 1;
            int res = query(mid, R);
            if(res > cur){
                pos = mid;
                mex = res;
                l = mid + 1;
            }
            else r = mid - 1;
        }

        if(pos == -1){
            l = R + 1, r = n - 1;
            if(cur == 0) l = 0, r = n - 1;
            while(l <= r){
                int mid = (l + r) >> 1;
                int res = query(L, mid);
                if(res > cur){
                    pos = mid;
                    mex = res;
                    r = mid - 1;
                }
                else l = mid + 1;
            }
        }
        if(cur == 0) L = R = pos;
        else{
            L = min(L, pos);
            R = max(R, pos);
        }
        
        ans[pos] = cur; id.erase(pos);
        vis[cur] = 1;
        if(cur != 0){
            auto it = id.lower_bound(L);
            for(int i = cur + 1; i < mex; i ++){
                if(vis[i]) continue;
                vis[i] = 1;
                ans[*it] = i;
                it = id.erase(it);
            }
        }

        if(cur != 0) cur = mex;
        else cur = 1;
    }
    vector <int> p;
    for(int i = 0; i < n; i ++) p.push_back(ans[i]);

    return p;
}

void init(int c, int t){
    Testid = c;
    return;
}

// int main(){
//     freopen("perm3.in", "r", stdin);
//     freopen("myans.txt", "w", stdout);
//     int c, t;
//     cin >>c>>t;
//     while(t --){
//         cin >>nn;
//         for(int i = 0; i < nn; i ++){
//             cin >>resp[i];
//         }
//         auto pp = perm(nn);
//         for(int i : pp) cout <<i<<" ";
//         cout <<"\n";
//     }
// }


/* cd D:\GD-394\perm
g++ grader.cpp perm.cpp -o perm -std=gnu++14 -O2 -static
.\perm.exe < perm3.in

*/
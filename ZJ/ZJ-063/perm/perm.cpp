// Why does the competition end at 13:45?
// I can't stand wasting my valuable life for more 15 minutes.
#include <bits/stdc++.h>
#include "perm.h"
#define mp std::make_pair
#define fo(i , x , y) for(int i = x ; i <= y ; i++)
#define go(i , x , y) for(int i = x ; i >= y ; i--)
using namespace std;
const int maxn = 30000;
void init(int c , int t){
}
struct node{
    int l , r;
}num[maxn + 5];
vector<pair<int , int>> a[maxn + 5];
priority_queue<pair<int , int> , vector<pair<int , int>> , greater<pair<int , int>>> q;
vector<int> perm(int n){
    int l = 0 , r = n - 1;
    while(l < r){
        int mid = (l + r) / 2;
        if(query(l , mid) == 0) l = mid + 1;
        else r = mid;
    }
    num[0].l = num[0].r = l;
    int cur = 1;
    while(cur <= n - 1){
        if(0 <= l - 1 and query(0 , r) > cur){ // in left
            // cerr << "in left\n";
            int idl = 0 , idr = l - 1;
            while(idl < idr){
                int tmpr = idr;
                for(int i = 0 ; tmpr + 1 - (1 << i) >= 0 ; i++){
                    if(query(tmpr + 1 - (1 << i) , r) > cur){
                        idl = tmpr + 1 - (1 << i);
                        break;
                    }
                    idr = tmpr - (1 << i);
                }
            }
            num[cur] = {idl , idl};
            int nxtcur = query(idl , r);
            fo(i , cur + 1 , nxtcur - 1)
                num[i] = {idl , r};
            cur = nxtcur , l = idl;
        }
        else{ // in right
            int idl = r + 1 , idr = n - 1;
            while(idl < idr){
                int tmpl = idl;
                for(int i = 0 ; tmpl - 1 + (1 << i) <= n - 1 ; i++){
                    if(query(l , tmpl - 1 + (1 << i)) > cur){
                        idr = tmpl - 1 + (1 << i);
                        break;
                    }
                    idl = tmpl + (1 << i);
                }
            }
            num[cur] = {idl , idl};
            int nxtcur = query(l , idl);
            fo(i , cur + 1 , nxtcur - 1)
                num[i] = {l , idl};
            cur = nxtcur , r = idl;
        }
    }
    fo(i , 0 , n - 1){
        a[num[i].l].push_back(mp(num[i].r , i));
    }
    std::vector<int> ans(n , 0);
    fo(i , 0 , n - 1){
        for(auto x : a[i]){
            q.push(x);
        }
        auto x = q.top();
        q.pop();
        ans[i] = x.second;
    }
    while(q.size()) q.pop();
    fo(i , 0 , n - 1)
        a[i].clear();
    /*
    for(int x : ans)
        std::cout << x << " ";
    std::cout << "\n";
    */
    return ans;
}

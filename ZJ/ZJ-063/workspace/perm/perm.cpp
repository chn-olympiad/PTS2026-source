#include <bits/stdc++.h>
#define mp std::make_pair
#define fo(i , x , y) for(int i = x ; i <= y ; i++)
#define go(i , x , y) for(int i = x ; i >= y ; i--)
//#include "perm.h"
using namespace std;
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
        // cout << "query:" << l << " " << r << "\n";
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
const int maxn = 30000;
void init(int c , int t){
}
struct node{
    int l , r;
}num[maxn + 5];
vector<pair<int , int>> a[maxn + 5];
priority_queue<pair<int , int> , vector<pair<int , int>> , greater<pair<int , int>>> q;
int cnt = 0;
vector<int> perm(int n){
    cnt++;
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
signed main() {
    freopen("data.in" , "r" , stdin);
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
            return 0;
        }
        std::vector<int> f(n);
        for (int j = 0; j < n; j++) {
            if (q[j] < 0 or q[j] > n - 1 or f[q[j]]) {
                std::cout << "Wrong answer." << std::endl;
                /*
                fo(l , 0 , n - 1)
                    cerr << q[l] << " ";
                cerr << "\n";
                */
                return 0;
            }
            f[q[j]] = 1;
        }
        for (int l = 0; l < n; l++)
            for (int r = l + 1; r < n; r++) {
                int resp = grader::ask(std::vector<int>(p.begin() + l, p.begin() + r + 1));
                int resq = grader::ask(std::vector<int>(q.begin() + l, q.begin() + r + 1));
                if (resp != resq) {
                    std::cout << "Wrong answer." << std::endl;
                    return 0;
                }
            }
        m = std::max(m, grader::m);
    }
    std::cout << "Correct.\n" << m << std::endl;
    return 0;
}
/*
thank you for listening Unhappy Refrain
I wish you a happy day
*/

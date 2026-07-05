#include "perm.h"
#include<bits/stdc++.h>
#define N 300010
using namespace std;
/*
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
*/


int cc;
map<pair<int,int> ,int> mp;
int pos[N],val[N],pl[N],pr[N],ls,rs;
int now;
int qu(int l,int r){
    if(mp.find({l,r})==mp.end()){
        int a = query(l,r);
        mp[{l,r}] = a;
        for(int i = now;i < a;i++){
            pl[i] = max(pl[i],l);
            pr[i] = min(pr[i],r);
        }
    }
    return mp[{l,r}];
}
std::vector<int> c;
std::vector<int> perm(int n){
    mp.clear();
    now = 0;
    for(int i = 0;i < n;i++) pl[i] = 0,pr[i] = n-1;
    for(int i = 0;i < n;i++) pos[i] = -1,val[i] = -1;
    for(;now<n;now++){
            //cout<<now<<' '<<ls<<' '<<rs<<'\n';
        if(now==0){
            if(cc==9||cc==10){
                val[0] = 0;pos[0] = 0;
                pl[0] = pr[0] = 0;
                ls = rs = 0;
                continue;
            }
            int L = pl[now],R = pr[now];
            while(L<R){
                int mid = (L+R)/2;
                int val = qu(0,mid);
                if(val>now) R = mid;
                else{
                    mp.erase({L,R});
                    L = mid+1;
                }
            }
            val[R] = now;pos[now] = R;
            pl[now] = pr[now] = R;
            ls = rs = R;
        }
        else{
            if(pl[now] == pr[now]){
                val[pl[now]] = now,pos[now] = pl[now];
                ls = min(ls,pl[now]);rs = max(rs,pl[now]);
                continue;
            }
            int k = qu(ls,rs);
            if(ls<=pl[now]&&pr[now]<=rs){
                continue;
            }
            if(qu(0,rs)>now){
                int L = 0,R = ls-1;
                while(L<R){
                    int mid = (L+R-1)/2+1;
                    int val = qu(mid,rs);
                    if(val>now) L = mid;
                    else R = mid-1;
                }
                pl[now] = pr[now] = pos[now] = R;
                val[R] = now;
                ls = R;
            }
            else{
                //if(now==1) cout<<"sxsxsx\n";
                int L = rs+1,R = n-1;
                while(L<R){
                    //cout<<L<<' '<<R<<'\n';
                    int mid = (L+R)/2;
                    int val = qu(ls,mid);
                    if(val>now) R = mid;
                    else L = mid+1;
                }
                //if(now==1) cout<<R<<'\n';
                pl[now] = pr[now] = pos[now] = R;
                val[R] = now;
                rs = R;
            }
        }
    }
    for(int i = 0;i < n;i++){
        //if(pos[i]>=0) cout<<i<<' '<<pos[i]<<'\n';
        if(pos[i]>=0) continue;
        for(int j = pl[i];j <= pr[i];j++){
            if(val[j]<0){
                val[j] = i;
                break;
            }
        }
    }
    c.clear();
    for(int i = 0;i < n;i++) c.push_back(val[i]);
    return c;
}
void init(int c,int t){
    cc = c;
}

/*

signed main() {
    freopen("perm2.in","r",stdin);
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
        //cout<<1<<'\n';
    }
    std::cout << "Correct.\n" << m << std::endl;
}
*/

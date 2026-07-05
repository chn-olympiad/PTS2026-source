#include<bits/stdc++.h>
#define rep(i, l, r) for(int i(l);i<=(r);++i)
#define per(i, r, l) for(int i(r);i>=(l);--i)
#define print(a) cerr<<#a<<"="<<(a)<<endl
using namespace std;


template <typename T>
inline void read(T &x){
    x = 0;
    static char c;
    static bool f;
    c = getchar(), f = 0;
    while(c<'0'||c>'9'){ if(c == '-')f = 1; c = getchar(); }
    while('0'<=c&&c<='9')x = (x << 3)+(x << 1)+(c^48), c = getchar();
    x = f ? -x : x;
}

const int N = 255;
int n, a[N], b[N], m;

namespace sub1{
    void solve(){
        read(n), read(m);
        rep(i, 1, n)read(a[i]);
        rep(i, 1, m)read(b[i]);
        int res = 0;
        rep(i, 1, n)res ^= a[i];
        if(res ^ b[1])puts("No");
        else{
            puts("Yes");
            rep(i, 1, n-m)puts("1");
        }
    }
}

namespace sub2{

    deque<int> s;
    vector<int> stk;
    bool dfs(int p){
        if(!p){
            deque<int> kp = s;
            rep(i, 1, m){
                if(kp.front() != b[i])return false;
                kp.pop_front();
            }
            return true;
        }
        deque<int> kp = s;

        int a = s.front(); s.pop_front();
        int b = s.front(); s.pop_front();
        s.push_back(a ^ b); stk.push_back(1);
        if(dfs(p-1))return true;
        stk.pop_back(); s = kp;

        a = s.back(); s.pop_back();
        b = s.back(); s.pop_back();
        s.push_front(a ^ b); stk.push_back(2);
        if(dfs(p-1))return true;
        stk.pop_back(); s = kp;
        return false;
    }


    void solve(){
        read(n), read(m);
        rep(i, 1, n)read(a[i]);
        rep(i, 1, m)read(b[i]);


        if(n == m){
            bool fl = 1;
            rep(i, 1, n)fl &= (a[i] == b[i]);
            if(fl){
                puts("Yes");
                puts("");
                return ;
            }else{
                puts("No");
                return ;
            }
        }

        s.clear(), stk.clear();
        rep(i, 1, n)s.push_back(a[i]);
        if(dfs(n-m)){
            puts("Yes");
            for(int x : stk)printf("%d ",x);
            puts("");
        }else puts("No");
    }
}

int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    int c, t; read(c), read(t);
    if(c == 3){
        while(t--)sub1::solve();
        return 0;
    }
    if(c <= 2){
        while(t--)sub2::solve();
        return 0;
    }
    return 0;
}

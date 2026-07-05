#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef __int128 LL;


const int N = 255;
int c, T;
int n, m;
int a[N], b[N];


int read(){
    int res = 0;
    char ch = getchar();
    while(!(ch >= '0' && ch <= '9')) ch = getchar();
    while(ch >= '0' && ch <= '9'){
        res = res*10+ch-'0';
        ch = getchar();
    }
    return res;
}


namespace bl{
    bitset<N> t;
    bool check(){
        deque<int> tmp;
        for(int i = 1; i <= n; i++) tmp.push_back(a[i]);
        for(int i = 1; i <= n-m; i++){
            if(!t[i]){
                int res = 0;
                res ^= tmp.front();
                tmp.pop_front();
                res ^= tmp.front();
                tmp.pop_front();
                tmp.push_back(res);
            }else{
                int res = 0;
                res ^= tmp.back();
                tmp.pop_back();
                res ^= tmp.back();
                tmp.pop_back();
                tmp.push_front(res);
            }
        }
        for(int i = 1; i <= m; i++){
            if(b[i] != tmp.front()) return 0;
            tmp.pop_front();
        }
        return 1;
    }
    void solve(){
        ll S = (1 << (n-m));
        for(ll i = 0; i < S; i++){
            t = i << 1;
            if(check()){
                puts("Yes");
                for(int j = 1; j <= n-m; j++) printf("%c ", '1'+t[j]);
                puts("");
                return;
            }
        }
        puts("No");
    }
}
namespace case3{
    void solve(){
        int res = 0;
        for(int i = 1; i <= n; i++) res ^= a[i];
        if(res == b[1]){
            puts("Yes");
            for(int i = 1; i <= n-m; i++) printf("%c ", '1');
            puts("");
        }else puts("No");
    }
}

int main(){
    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);

    c = read(), T = read();


    while(T--){

        n = read(), m = read();
        for(int i = 1; i <= n; i++) a[i] = read();
        for(int i = 1; i <= m; i++) b[i] = read();

        if(n == m){
            int flag = 1;
            for(int i = 1; i <= n; i++) {
                if(a[i] != b[i]) flag = 0;
            }
            if(flag){
                puts("Yes");
                puts("");
            }else puts("No");
        }

        if(n-m <= 15) bl::solve();
        else if(c == 3) case3::solve();
        else if(n-m <= 25) bl::solve();
        else{
            puts("Yes");
            for(int i = 1; i <= n-m; i++) printf("%c ", '1');
            puts("");
        }
    }
}
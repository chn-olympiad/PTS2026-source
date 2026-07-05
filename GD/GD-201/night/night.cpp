#include <bits/stdc++.h>
#define int long long
#define LL long long
using namespace std;
char gc(){return getchar(); }
LL read(){
    LL x = 0, s = 1;
    scanf("%lld", &x); return x;
    char ch = gc();
    while(ch < '0' || ch > '9')s = ch == '-' ? -1 : s, ch = gc();
    while('0' <= ch && ch <= '9')x = (x << 1ll) + (x << 3ll) + (ch ^ 48), ch = gc();
    return x * s;
}

const int N = 300;


int n, m;
int a[N], b[N];

int ans;
deque<int> q;
void check(int s){
    q.clear();
    for(int i = 1; i <= n; i ++)q.push_back(a[i]);

    for(int i = 0; i < n - m; i ++){
        int v = 0;
        if(1 & (s >> i)){
            for(int o = 1; o <= 2; o ++)v ^= q.back(), q.pop_back();
            q.push_front(v);
        }
        else{
            for(int o = 1; o <= 2; o ++)v ^= q.front(), q.pop_front();
            q.push_back(v);
        }
    }

    int gv = 1;
    for(int i = 1; i <= m; i ++){
        if(q.front() != b[i]){gv = 0; break; }
        q.pop_front();
    }
    if(gv)ans = s;
}


void solve(int tid){
    ans = -1;

    n = read(); m = read();
    for(int i = 1; i <= n; i ++)a[i] = read();
    for(int i = 1; i <= m; i ++)b[i] = read();

    if(n == m){
        int gv = 1;
        for(int i = 1; i <= n; i ++)
            if(a[i] != b[i])gv = 0;
        if(gv)puts("YES"), puts("");
        else puts("NO");
        return ;
    }
    if(n == 1){puts("NO"); return ; }

    for(int s = 0; s < (1 << (n - m)); s ++){
        check(s);
        if(ans != -1)break;
    }

    if(ans == -1)puts("NO");
    else{
        puts("YES");
        for(int i = 0; i < (n - m); i ++)putchar('1' + (1 & (ans >> i))), putchar(' ');
        putchar('\n');
    }
}

signed main(){
    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);

    read(); int tii = read();
    for(int z = 1; z <= tii; z ++)solve(z);
    return 0;
}

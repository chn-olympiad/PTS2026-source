#include<bits/stdc++.h>

using namespace std;

const int N = 205, M = 3009;

int Tid;
int n, v;
int m;
char ts[N];
int a[N], b[N];

string sst(int c[], int l, int r){
    string s = "";
    for(int i = l; i <= r; i++){
        s += char(c[i]+'0');
    }
    return s;
}

bool check(){
    bool fg = 0;
    string stra = sst(a, 1, n);
    for(int i = 1; i <= m-n+1 && !fg; i++){
        fg |= (sst(b, i, i+n-1) == stra);
    }
    if(!fg) return 0;
    int cnt = 0;
    for(int i = 1; i <= m; i++){
        string tt = "";
        for(int j = i; j <= m; j++){
            tt += char(b[j]+'0');
            cnt += (tt < stra);
        }
    }
    // cerr<<cnt<<endl;
    return (cnt==v);
}

bool check2(){
    int cnt = 0;
    string stra = sst(a, 1, n);
    for(int i = 1; i <= m; i++){
        string tt = "";
        for(int j = i; j <= m; j++){
            tt += char(b[j]+'0');
            cnt += (tt < stra);
        }
    }
    return (cnt==v);
}

namespace SBT2{

string zans;
int f[2003], p[2003];
int c[99], d[99], cm;

void pt(int x){
    if(!x) return ;
    assert(p[x]);
    if(p[x] == cm){
        zans = '0' + zans;
    }else{
        // cerr<<"zou"<<p[x]<<endl;
        zans += '1';
        for(int i = 1; i <= p[x]; i++){
            zans += '0';
        }
    }
    pt(x-c[p[x]]);
}

void mymain(){
    zans = "";
    cm = 0;
    if(n == 1){
        puts("Impossible");
        return ;
    }
    v -= ((n*(n+1))/2-1);
    if(v < 0){
        puts("Impossible");
        return ;
    }
    if(v == 0){
        for(int i = 1; i <= n; i++){
            printf("%d", a[i]);
        }
        puts("");
        return ;
    }
    memset(f, 0x3f, sizeof(f));
    memset(p, 0x3f, sizeof(p));
    f[0] = 0;
    for(int i = 1; i*(i+1)/2 <= v && i <= n-1; i++){
        c[++cm] = (i*(i+1)/2);
        d[cm] = i+1;
    }
    c[++cm] = n-1;
    d[cm] = 1;
    for(int i = 1; i <= cm; i++){
        for(int j = c[i]; j <= v; j++){
            if(f[j] > f[j-c[i]]+d[i]){
                f[j] = f[j-c[i]]+d[i];
                p[j] = i;
            }
        }
    }
    for(int i = 1; i <= n; i++){
        zans += char(a[i]+'0');
    }
    pt(v);
    printf("%s\n", zans.c_str());
}

}

namespace SBT3{

string zans;

// bool check2(){
//     int cnt = 0;
//     string stra = sst(a, 1, n);
//     for(int i = 1; i <= m; i++){
//         string tt = "";
//         for(int j = i; j <= m; j++){
//             tt += char(b[j]+'0');
//             cnt += (tt < stra);
//         }
//     }
//     return (cnt==v);
// }

const int L = 65, M = 2003;

int f[L][L][M];
// int p[L][L][M];

void chmin(int &x, int y){
    x = min(x, y);
}

void mymain(){
    zans = "";
    // if(n == 1){
    //     puts("Impossible");
    //     return ;
    // }
    v -= ((n*(n+1))/2-1);
    if(v < 0){
        puts("Impossible");
        return ;
    }
    if(v == 0){
        for(int i = 1; i <= n; i++){
            printf("%d", a[i]);
        }
        puts("");
        return ;
    }
    for(int i = 1; i <= n; i++){
        zans += char(a[i]+'0');
    }
    memset(f, 0x3f, sizeof(f));
    // memset(p, 0, sizeof(p));
    f[0][0][0] = 0;
    // puts("a");
    for(int i = 0; i < L; i++){
        for(int j = 0; j < L; j++){
            for(int k = 0; k <= v; k++){
                if(f[i][j][k] > 1e9) continue;
                // printf("%d %d %d\n", i, j, k);
                if(k+(n+i+1) <= v) chmin(f[i+1][j][k+(n+i+1)], f[i][j][k]+1);
                if(k+i+j+1 + max(0, n-1-j) <= v) chmin(f[i][j+1][k+i+j+1 + n-1], f[i][j][k]+1);
            }
        }
    }
    int p1 = 0, p2 = 0;
    for(int i = 0; i < L; i++){
        for(int j = 0; j < L; j++){
            if(f[i][j][v] < f[p1][p2][v]){
                p1 = i; p2 = j;
            }
        }
    }
    if(f[p1][p2][v] > 1e9){
        puts("Impossible");
        return ;
    }
    for(int i = 0; i < p1; i++) zans = '0' + zans;
    for(int i = 0; i < p2; i++) zans += '0';

    // for(int i = n; i <= v; i++){
    //     zans = '0' + zans;
    // }
    m = zans.size();
    for(int i = 0; i < zans.size(); i++) b[i+1] = zans[i]-'0';
    v += ((n*(n+1))/2-1);
    // cerr<<check()<<endl;
    // cerr<<v<<endl;
    // cerr<<endl;
    printf("%s\n", zans.c_str());
}

}

void W(){
    scanf("%d%d", &n, &v);
    scanf("%s", ts+1);
    for(int i = 1; i <= n; i++){
        a[i] = ts[i]-'0';
    }
    if(1 <= Tid && Tid <= 3){
        for(int i = n; i <= 15; i++){
            m = i;
            for(int j = 0; j < (1<<i); j++){
                for(int k = 0; k < i; k++){
                    b[k+1] = ((j>>k)&1);
                }
                if(check()){
                    for(int k = 1; k <= i; k++){
                        printf("%d", b[k]);
                    }
                    puts("");
                    return ;
                }
            }
        }
        puts("Impossible");
        return ;
    }
    if(4 <= Tid && Tid <= 6){
        SBT2::mymain();
        return ;
    }
    if(7 <= Tid && Tid <= 9){
        SBT3::mymain();
        return ;
    }
    puts("Impossible");
}

int main(){

    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);

    scanf("%d", &Tid);
    int T = 0;
    scanf("%d", &T);
    while(T--) W();

    return 0;
}
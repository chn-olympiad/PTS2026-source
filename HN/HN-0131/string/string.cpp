#include<bits/stdc++.h>
#define ll long long
#define ull unsigned long long
#define ld long double
#define N (int)(2e2 + 5)
#define M (int)(3e3 + 5)
#define inf (int)(1e9)
#define mod (int)(1e9 + 7)
#define qwe(i, l, r) for(int i = l; i <= r; i++)
#define ewq(i, r, l) for(int i = r; i >= l; i--)
#define P pair<int, int>
#define MP make_pair
#define fi first
#define se second
using namespace std;
int Case, T = 1;
inline int read(){
    int x = 0, f = 1;
    char ch = getchar();
    while(ch < '0' || '9' < ch){
        f = ch == '-' ? -f : f;
        ch = getchar();
    }
    while('0' <= ch && ch <= '9'){
        x = (x << 1) + (x << 3) + (ch ^ 48);
        ch = getchar();
    }
    return x * f;
}
int n, k;
int a[N];
string Ans;
char s[N];
bool Check(int l, int r){
    bool flag = 1;
    qwe(i, l, r) if(a[i] != s[i - l + 1] - '0') return 0;
    return 1;
}
bool check(int l, int r){
    bool flag = 0;
    qwe(i, l, r){
        if(a[i] < s[i - l + 1] - '0') return 1;
        if(a[i] > s[i - l + 1] - '0') return 0;
    }
    return (r - l + 1 < n);
}
void Solve(){
    n = read(), k = read();
    scanf("%s", s + 1);
    if(0 <= Case && Case <= 3){
        qwe(m, n, 15){
            qwe(mask, 0, (1 << m) - 1){
                //printf("%d %d\n", m, mask);
                int cnt = 0;
                qwe(i, 1, m) a[i] = (mask >> (i - 1)) & 1;
                //qwe(i, 1, m) printf("%d ", a[i]);
                //puts("");
                bool flag = 0;
                qwe(l, 1, m - n + 1){
                    int r = l + n - 1;
                    if(Check(l, r)){
                        flag = 1;
                        break;
                    }
                }
                if(!flag) continue;
                //printf("%d\n", flag);
                qwe(len, 1, m){
                    qwe(l, 1, m - len + 1){
                        int r = l + len - 1;
                        if(check(l, r)) cnt++;
                        //printf("%d %d %d\n", l, r, cnt);
                    }
                }
                if(cnt == k){
                    qwe(i, 1, m) printf("%d", a[i]);
                    puts("");
                    return;
                }
            }
        }
        puts("Impossible");
    }
    else if(4 <= Case && Case <= 6){
        if(k < n * (n + 1) / 2){
            puts("Impossible");
            return;
        }
        int m = n * (n + 1) / 2 - 1, R = (k - m) / (n - 1), mn = inf;
        Ans = "";
//        printf("%d %d\n", m, r);
        qwe(r, R - 10, R){
            string ans = "";
            bool flag = 1;
            int k2 = k;
            qwe(i, 1, n + r) ans = ans + "0";
            k2 -= m + r * (n - 1);
    //        printf("%d\n", k);
            while(k2){
                int len = 1;
                while(len * (len + 1) / 2 <= k2 && len < n) len++;
                len--;
                if(!len){
                    flag = 0;
                    break;
                }
                ans = ans + "1";
                qwe(i, 1, len) ans = ans + "0";
                k2 -= len * (len + 1) / 2;
            }
            if(flag) if((int)ans.size() < mn) Ans = ans, mn = (int)ans.size();
        }
        if(mn == inf) puts("Impossible");
        else cout << Ans << '\n';
    }
    else{
        //:< spend too much time
        puts("Impossible");
    }
}
int main(){
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);
    Case = read(), T = read();
    while(T--) Solve();
    return 0;
}
/*

Makka pakka :D
*/

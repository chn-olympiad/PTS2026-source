#include <bits/stdc++.h>

using namespace std;
const int N = 260;
int read(){
    int x = 0, sign = 1;
    char ch = getchar();
    for(; !isdigit(ch); ch = getchar()) if(ch == '-') sign = -1;
    for(; isdigit(ch); ch = getchar()) x = (x << 3) + (x << 1) + (ch - '0');
    return x * sign;
}
int A[N], B[N], n, m, ans;
void solve1(){
    int flag2 = 0;
    if(n == m){
        int flag3 = 0;
        for(int i = 1; i <= n; i++){
            if(A[i] != B[i]){
                flag3 = 1;
                break;
            }
        }
        if(!flag3){
            cout << "Yes\n\n";
            return ;
        }
    }
    for(int bit = 0; bit < (1 << (n - m)); bit++){
        deque <int> q;
        for(int i = 1; i <= n; i++) q.push_back(A[i]);
        for(int j = 0; j < n - m; j++){
            if(!((bit >> j) & 1)){
                int a, b;
                a = q.front(); q.pop_front();
                b = q.front(), q.pop_front();
                q.push_back(a ^ b);
            }else{
                int a, b;
                a = q.back(); q.pop_back();
                b = q.back(), q.pop_back();
                q.push_front(a ^ b);
            }
        }
        int flag = 0;
        for(int i = 1; i <= m; i++){
            if(q.front() != B[i]){
                flag = 1;
                break;
            }
            q.pop_front();
        }
        if(!flag){
            cout << "Yes\n";
            for(int i = 0; i < n - m; i++) cout << ((bit >> i) & 1) + 1 << " ";
            cout << '\n';
            flag2 = 1;
            break;
        }
    }
    if(!flag2) cout << "No\n";
    return ;
}
signed main(){
    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);
    int C = read(), T = read();
    while(T--){
        n = read(), m = read();
        for(int i = 1; i <= n; i++) A[i] = read();
        for(int i = 1; i <= m; i++) B[i] = read();
        solve1();
    }
    return 0;
}
#include <iostream>
#include <cstring>
using namespace std;
namespace two{
    const int N = 255;
    int cases , n , m , a[N] , b[N];
    void solve(){
        cin >> cases;
        while (cases--){
            cin >> n >> m;
            for (int i = 1;i <= n;i++) cin >> a[i];
            for (int i = 1;i <= m;i++) cin >> b[i];
            int sum = 0;
            for (int i = 1;i <= n;i++) sum ^= a[i];
            if (sum == b[1]){
                cout << "YES\n";
                for (int i = 1;i <= n - m;i++) cout << "1 ";
                cout << '\n';
            }
            else cout << "NO\n";
        }
    }
}
namespace three{
    const int N = 255;
    int cases , n , m , a[N] , b[N] , c[N] , k , st1[N] , top1 , st2[N] , top2;
    void solve(){
        cin >> cases;
        while (cases--){
            n = m = k = top1 = top2 = 0;
            memset(a , 0 , sizeof a);
            memset(b , 0 , sizeof b);
            memset(c , 0 , sizeof c);
            memset(st1 , 0 , sizeof st1);
            memset(st2 , 0 , sizeof st2);
            cin >> n >> m;
            for (int i = 1;i <= n;i++) cin >> a[i];
            for (int i = 1;i <= m;i++) cin >> b[i];
            for (int i = 1;i <= m;i++){
                if (a[i] == b[i]) k = i;
                else break;
            }
            for (int i = 1;i <= n;i++) c[i] = c[i - 1] ^ a[i];
            int now = m , u = n;
            bool flag = 0;
            top1 = top2 = 0;
            while (u >= now && (u != now || u > k)){
                // cout << u << ' ' << now << '\n';
                for (int j = u - 3;;j -= 3){
                    if (j < 4){
                        flag = 1;
                        break;
                    }
                    if ((c[u] ^ c[j - 1]) == b[now]){
                        for (int k = (u - j + 1) / 3 - 1;k >= 1;k--){
                            st1[++top1] = 2;
                            st1[++top1] = 2;
                            st1[++top1] = 1;
                        }
                        st1[++top1] = 2;
                        st1[++top1] = 2;
                        ++top2;
                        u = j - 1 , --now;
                        break;
                    }
                }
                if (flag) break;
            }
            if (flag || u < now) cout << "NO\n";
            else{
                cout << "YES\n";
                for (int i = 1;i <= top1;i++) cout << st1[i] << ' ';
                while (top2--) cout << "1 ";
                cout << '\n';
            }
            // for (int u = n;u >= k;){
            //     for (int j = u - 4;j >= 4;j -= 3){
            //         if ((c[i] ^ c[j - 1]) == b[now]){
            //             now--;
            //             u = j - 1;
            //         }
            //     }
            // }
        }
    }
}
int main(){
    freopen("night.in" , "r" , stdin);
    freopen("night.out" , "w" , stdout);
    ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    int caseid;
    cin >> caseid;
    if (caseid == 3) two::solve();
    else if (caseid >= 7 && caseid <= 11) three::solve();
    return 0;
}
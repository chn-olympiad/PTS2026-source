#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N = 255;
int c, t, a[N], b[N], ans[N], n, m, flag = 1, flag2 = 0;
void dfs(int x, int len){
    if(flag2) return;
    if(len == m){
        int flag = 1;
        for(int i = 1; i <= m; i++){
            if(a[i] != b[i]) flag = 0;
        }
        if(flag){
            cout << "Yes" << endl;
            for(int i = 1; i <= n-m; i++) cout << ans[i] << " ";
            cout << endl;
            flag2 = 1;
        }
        return;
    }
    //for(int i = 1; i <= len; i++) cout << a[i] << " ";
    //cout << endl;
    //1
    ans[x] = 1;
    int t1 = a[1], t2 = a[2];
    int p = t1 ^ t2;
    for(int i = 3; i <= len; i++) a[i-2] = a[i];
    a[len-1] = p;


    dfs(x+1,len-1);

    ans[x] = 0;
    for(int i = len; i >= 3; i--) a[i] = a[i-2];
    a[1] = t1; a[2] = t2;

    //2
    ans[x] = 2;
    t1 = a[len], t2 = a[len-1];
    p = t1 ^ t2;
    for(int i = len-2; i >= 1; i--) a[i+1] = a[i];
    a[1] = p;



    dfs(x+1,len-1);
    ans[x] = 0;
    for(int i = 1; i <= len-2; i++) a[i] = a[i+1];
    a[n] = t1; a[n-1] = t2;


}
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);
    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);
    cin >> c >> t;
    while(t--){
        cin >> n >> m;
        memset(a, 0, sizeof(a));
        memset(b, 0, sizeof(b));
        memset(ans, 0, sizeof(ans));
        int f = 0;
        for(int i = 1; i <= n; i++) {cin >> a[i]; if(!a[i]) f = 1;}
        for(int i = 1; i <= m; i++) cin >> b[i];
        flag2 = 0;
        if(c <= 3) {
            if(f == 0 && m == 1 && b[1] == 0) cout << "No" << endl;
            else dfs(1, n);
        }
        else{
            int sum = a[1];
            for(int i = 2; i <= n-1; i++) sum ^= a[i];
            int sum2 = a[n];
            for(int i = 2; i <= n-1; i++) sum2 ^= a[i];
            if(m == 1) {
                if(b[1] == a[n] ^ sum || b[1] == a[1] ^ sum) cout << "Yes" << endl <<endl;
                else cout << "No" << endl;
            }
            else{
                if((b[1] == sum && b[2] == a[n]) || (b[1] == a[n] && b[2] == sum) || (b[1] == sum2 && b[2] == a[1]) || (b[1] == a[1] && b[2] == sum2)) cout << "Yes" << endl <<endl;
                else cout <<"No" <<endl;
             }
        }
    }
}
/*
*/


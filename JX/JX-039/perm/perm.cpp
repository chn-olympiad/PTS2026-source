#include<bits/stdc++.h>
using namespace std;
const int N = 1e5 + 5;
int c, T, n, a[N], pos[N], b[N], num, ans;
void init(){
    for(int i = 1; i <= n; i++) pos[i] = 0;
}
int main(){
    freopen("perm.in", "r", stdin);
    freopen("perm.out", "w", stdout);
    cin >> c >> T;
    while(T--){
        cin >> n;
        init();
        for(int i= 1; i <= n; i++){
            cin >> a[i];
            pos[a[i]] = i;
        }
        num = 0;
        ans = 1;
        if(a[1] == 0){
            while(1){
                if(pos[num] < pos[num - 1]) break;
                ans++;
                num++;
            }
            cout << ans << endl;
            continue;
        }
        while(1){
            if(pos[num] < pos[0]) continue;
            if(pos[num] < pos[num - 1] && pos[num - 1] >= pos[0]) break;
            ans++, num++;
        }
        cout << ans << endl;
    }
    return 0;
}

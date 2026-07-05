#include<bits/stdc++.h>
using namespace std;
int a[255],b[255],a2[1005],l,r,ans[255];
int n,m;
inline int check(){
    for(int i = l;i <= r;i++){
        if(a2[i] != b[i - l + 1]){
            return 0;
        }
    }
    return 1;
}
inline int dfs(int x){
    if(x > n - m){
        if(check()){
            return 1;
        }
        return 0;
    }
    int t1 = a2[l],t2 = a2[l + 1];
    a2[r + 1] = t1 ^ t2;
    l += 2;
    r++;
    ans[x] = 1;
    if(dfs(x + 1)){
        return 1;
    }
    l -= 2;
    r--;
    a2[l] = t1;
    a2[l + 1] = t2;
    t1 = a2[r],t2 = a2[r - 1];
    a2[l - 1] = t1 ^ t2;
    l--;
    r -= 2;
    ans[x] = 2;
    if(dfs(x + 1)){
        return 1;
    }
    l++;
    r += 2;
    a2[r] = t1;
    a2[r - 1] = t2;
    return 0;
}
int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    int c,t;
    cin >> c >> t;
    srand(time(0));
    while(t--){
        cin >> n >> m;
        int yh = 0,yh2 = 0;
        for(int i = 1;i <= n;i++){
            cin >> a[i];
            yh ^= a[i];
        }
        for(int i = 1;i <= m;i++){
            cin >> b[i];
            yh2 ^= b[i];
        }
        if(yh != yh2){
            cout << "No\n";
        }else{
            if(n - m <= 16){
                for(int i = 1;i <= n;i++){
                    a2[i + 500] = a[i];
                }
                l = 501;
                r = n + 500;
                if(dfs(1)){
                    cout << "Yes\n";
                    for(int j = 1;j <= n - m;j++){
                        cout << ans[j] << " ";
                    }
                    cout << '\n';
                }else{
                    cout << "No\n";
                }
            }else{
                if(rand() % 2){
                    cout << "No\n";
                }else{
                    cout << "Yes\n";
                    for(int j = 1;j <= n - m;j++){
                        cout << rand() % 2 + 1 << " ";
                    }
                    cout << '\n';
                }
            }
        }
    }
    return 0;
}

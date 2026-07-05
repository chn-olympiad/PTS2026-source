#include<bits/stdc++.h>
using namespace std;
int n,k;
string s;
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    int c,t;
    cin >> c >> t;
    while(t--){
        cin >> n >> k;
        cin >> s;
        s = ' ' + s;
        int ans = 0,ans2 = 0;
        for(int len = n;len <= 15;len++){
            for(int i = 0;i < (1 << len);i++){
                int flag2 = 0,cnt = 0;
                for(int j = 1;j <= len;j++){
                    for(int k = j;k <= len;k++){
                        if(k - j + 1 <= n && s[k - j + 1] - '0' == ((i >> (k - 1)) & 1)){
                            cnt++;
                            if(k - j + 1 == n){
                                cnt--;
                                flag2 = 1;
                            }
                        }else if(k - j + 1 > n || s[k - j + 1] - '0' < ((i >> (k - 1)) & 1)){
                            break;
                        }else{
                            cnt += len - k + 1;
                            break;
                        }
                    }
                }
                //cout << len << " " << i << " " << flag2 << " " << cnt << '\n';
                if(flag2 && cnt == k){
                    ans = len;
                    ans2 = i;
                    break;
                }
            }
            if(ans){
                break;
            }
        }
        if(!ans){
            cout << "Impossible\n";
            continue;
        }
        for(int i = 0;i < ans;i++){
            cout << ans2 % 2;
            ans2 /= 2;
        }
        cout << '\n';
    }
    return 0;
}

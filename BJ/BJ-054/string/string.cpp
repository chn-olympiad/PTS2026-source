#include <bits/stdc++.h>
using namespace std;
int c,T,n,k,f[2005],pre[2005];
string s;
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin >> c >> T;
    while(T--){
        cin >> n >> k >> s;
        if(c <= 3){
            for(int i = n;i <= 15;i++){
                for(int j = 0;j < (1 << i);j++){
                    int cnt = 0,flag = 0;
                    for(int kk = 0;kk < i;kk++){
                        string tmp = "";
                        for(int l = kk;l < i;l++){
                            tmp += ((j >> l) & 1) ? '1' : '0';
                            if(tmp < s) cnt++;
                            if(tmp == s) flag = 1;
                        }
                    }
                    if(cnt == k && flag){
                        for(int l = 0;l < i;l++) cout << ((j >> l) & 1) ? '1' : '0';
                        cout << '\n';
                        i = 16;
                        break;
                    }
                }
                if(i == 15) cout << "Impossible\n";
            }
        }else if(c <= 6){
            int cnt = n * (n + 1) / 2 - 1;
            if(cnt > k || !cnt) cout << "Impossible\n";
            else{
                for(int j = 0;j <= k;j++) f[j] = 0x3f3f3f3f;
                f[0] = 0;
                for(int i = 1;i < n;i++){
                    int t = i + 1,t2 = i * (i + 1) / 2;
                    for(int j = t2;j <= k;j++)
                        if(f[j - t2] + t < f[j]){
                            f[j] = f[j - t2] + t;
                            pre[j] = j - t2;
                        }
                }
                int t = 1,t2 = n - 1;
                for(int j = t2;j <= k;j++)
                    if(f[j - t2] + t < f[j]){
                        f[j] = f[j - t2] + t;
                        pre[j] = j - t2;
                    }
                for(int i = k - cnt;i;i = pre[i]){
                    if(i - pre[i] == n - 1) s = '0' + s;
                    else{
                        s += '1';
                        for(int j = 1;j < f[i] - f[pre[i]];j++) s += '0';
                    }
                }
                cout << s << '\n';
            }
        }
    }
    return 0;
}

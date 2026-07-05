#include <bits/stdc++.h>
#define ll long long
using namespace std;
const int N = 205,K = 3005;
int n,k,c,t,val[K],dp[K];
vector <int> ve[K];
string s;
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);
    cin >> c >> t;
    string t1 = "00",t2 = "000";
    while(t--){
        cin >> n >> k;
        cin >> s;
        s = s;
        if(c <= 3){
            int flag = 0;
            for(int len = n;len <= 15;len++){
                for(int i = 0;i < (1<<len);i++){
                    string t = "";
                    for(int j = 0;j < len;j++){
                        t += '0'+((i>>j)&1);
                    }
                    int num = 0;
                    for(int l = 1;l <= len;l++){
                        string tmp = "";
                        for(int r = l;r <= len;r++){
                            tmp += t[r-1];
                            if(tmp < s)
                                num++;
                        }
                    }
                    if(num == k && t.find(s) != -1){
                        cout << t << '\n';
                        flag = 1;
                        break;
                    }
                }
                if(flag)
                    break;
            }
            if(!flag){
                cout << "Impossible\n";
            }
        }else if(c <= 6){
            for(int i = 1;i <= n;i++)
                val[i] = i*(i+1)/2;
            val[n]--;
            int maxn = 0;
            for(int i = n+1;i < K;i++){
                val[i] = (n-1)*i+n-1-(n-1)*n/2;
                maxn = i-1;
                if(val[i] > k)
                    break;
            }
            //for(int i = 1;i <= maxn;i++)
                //cout << val[i] << '\n';
            dp[0] = 0;
            for(int i = 1;i <= k;i++)
                dp[i] = 1e9,ve[i].clear();
            for(int i = 1;i <= maxn;i++)
                for(int j = 1;j <= k;j++){
                    if(j >= val[i] && dp[j-val[i]]+1 < dp[j])
                        dp[j] = dp[j-val[i]]+1,ve[j] = ve[j-val[i]],ve[j].push_back(i);
                }
            int ans = 1e9;
            vector <int> ans2;
            for(int i = n;i <= maxn;i++){
                if(k >= val[i] && dp[k-val[i]]+1 < ans)
                    ans = dp[k-val[i]]+1,ans2 = ve[k-val[i]],ans2.push_back(i);
            }
            if(ans == 1e9)
                cout <<"Impossible\n";
            else{
                for(int i = 0;i < ans2.size();i++){
                    for(int j = 1;j <= ans2[i];j++)
                        cout << 0;
                    if(i < ans2.size()-1)
                        cout << 1;
                }
                cout <<'\n';
            }
        }
    }
    return 0;
}

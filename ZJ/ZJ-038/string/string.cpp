#include<bits/stdc++.h>
using namespace std;
int c, T, n, m;
vector<vector<vector<bitset<2005>>>> dp[10005];
string s;
int mx;
pair<int, pair<int, int>> to[205][2];
void init(int op){
    dp[op].clear();
    dp[op].resize(n+1);
    for(auto &i : dp[op]){
        i.resize(mx+1);
        for(auto &j : i)j.resize(2);
    }
}
string solve(double Mx){
    cin >> n >> m >> s;
    mx = 0;
    while(mx*(mx+1) <= 2*m)mx++;
    for(int len = 0; len <= n; len++){
        for(int op = 0; op < 2; op++){
            to[len][op].first = -1;
            string str = s.substr(0, len) + (char)(op+'0');
            for(int i = 0; i <= min(len+1, n); i++){
                if(str.substr(len+1-i) == s.substr(0, i)){
                    to[len][op].first = i;
                }
            }
            to[len][op].second = {0,0};
            for(int i = 0; i < len+1-to[len][op].first; i++){
                auto now = str.substr(i);
                int z = 0;
                while(z < now.size() && z < s.size() && now[z] == s[z])z++;
                to[len][op].second.second += z < now.size() && z < s.size() && now[z] < s[z];
            }
            for(int i = 0; i < str.size(); i++)to[len][op].second.first += str.substr(i) < s;
        }
    }
    init(0);
    dp[0][0][0][0] = 1;
    for(int i = 0; i <= 1e4 && 1.0 * clock() / CLOCKS_PER_SEC <= Mx; i++){
        init(i+1);
        for(int j = 0; j <= n; j++){
            for(int k = 0; k <= mx; k++){
                if(dp[i][j][k][1][m]){
                    int ii = i;
                    int tp = 1;
                    int w = m;
                    string ans = "";
                    while(i){
                        int pi = i-1, ok = 0;
                        for(int pj = 0; pj <= n; pj++){
                            for(int pk = 0; pk <= mx; pk++){
                                for(int ptp = 0; ptp < 2; ptp++){
                                    for(int nxt = 0; nxt < 2; nxt++){
                                        int j_ = to[pj][nxt].first;
                                        int k_ = pk+to[pj][nxt].second.second;
                                        int tp_ = ptp | (j_==n);
                                        int delta = to[pj][nxt].second.first+pk;
                                        if(j_ == j && k_ == k && tp_ == tp && w >= delta && dp[pi][pj][pk][ptp][w-delta]){
                                            ans += nxt + '0';
                                            ok = 1;
                                            i = pi, j = pj, k = pk, tp = ptp;
                                            w -= delta;
                                            break;
                                        }
                                    }if(ok)break;
                                }if(ok)break;
                            }if(ok)break;
                        }
                    }
                    reverse(ans.begin(), ans.end());
                    return ans;
                }
                for(int tp = 0; tp < 2; tp++){
                    int mn = dp[i][j][k][tp]._Find_first();
                    if(mn > m)continue;
                    for(int nxt = 0; nxt < 2; nxt++){
                        int j_ = to[j][nxt].first;
                        int k_ = k+to[j][nxt].second.second;
                        int tp_ = tp | (j_==n);
                        int delta = to[j][nxt].second.first+k;
                        if(mn + delta > m)continue;
                        dp[i+1][j_][k_][tp_] |= dp[i][j][k][tp] << delta;
                    }
                }
            }
        }
    }
    return "Impossible";
}
signed main(){
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);
    cin >> c >> T;
    double now = 2.8/T, Mx = 0;
    while(T--){
        Mx += now;
        auto str = solve(Mx);
        cout << str << "\n";
    }
    return 0;
}
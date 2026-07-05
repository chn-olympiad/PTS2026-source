//GZ-003 陈超 盘州市第二中学
#include <bits/stdc++.h>
using namespace std;
using PII = pair<int, int>;
using LL = long long;
const int N = 100010;
int C, T;
int n, k;
vector<int> ans[50];

int gs(int x, int y){
    return x*y - y*(y-1)/2;
}

void solve(){
    cin >> n >>k;
    string s;
    cin >> s;
    string t = "";
        for(int i = 0; i <= 40; i++) ans[i].clear();
        if(n*(n-1)-(n-1)*(n-2)/2 >= k || n == 1){
            cout << "Impossible" << endl;
            return;
        }
        int sum = 0;
        int start, tmp = k;
        while(k>0){
            for(int i = 2000; i; i--){
                if(k <= 0) break;
                if(i < n - 1){
                    if(gs(i, i) <= k){
                        k -= gs(i, i);
                        ans[0].push_back(i);
                    }
                }
                else if(gs(i, n-1) <= k){
                    k -= gs(i, n - 1);
                    if(!ans[0].size()) start = i;
                    ans[0].push_back(i);
                }
            }
        }
        for(int df = 1; df <= 40 && start - df > 0; df++){
            k = tmp;
            while(k>0){
                for(int i = start - df; i; i--){
                    if(k <= 0) break;
                    if(i < n - 1){
                        if(gs(i, i) <= k){
                            k -= gs(i, i);
                            ans[df].push_back(i);
                        }
                    }
                    else if(gs(i, n-1) <= k){
                        k -= gs(i, n - 1);
                        ans[df].push_back(i);
                        if(!ans[df].size()) start = i;
                    }
                }
            }
            if(k != 0) ans[df].clear();
        }
        int cnt = 0;
        int minn = ans[0].size();
        vector<int> res = ans[0];
        for(int i = 0; i <= 40; i++){
            if(ans[i].size() < res.size() && ans[i].size() > 0){
                res = ans[i];
            }
        }
        for(int i = 0; i < res.size(); i++){
            if(i) cout << 1;
            while(res[i]--) cout <<0;
        }
        cout << endl;
}

int main(){
    cin.tie(nullptr)->ios::sync_with_stdio(0);
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);
    cin >> C >> T;
    while(T--){
        solve();
    }
    return 0;
}

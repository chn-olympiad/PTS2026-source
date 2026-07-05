#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int c, T, flag = 0;
int check(string s, string t){
    int len = t.size(), cnt = 0;
    for(int i = 0; i < len; i++){
        for(int j = 1; j <= len - i; j++){
            string st = t.substr(i, j);
            if(st < s) cnt++;
            else break;
        }
    }
    return cnt;
}
void dfs(string s, string t, int k){
    if(flag) return;
    if(k == 0) {
        cout << t << endl;
        flag = 1;
        return;
    }
    string s1 = "1" + t, s2 = "0" + t, s3 = t + "1", s4 = t + "0", st;
    int len = s1.size(), cnt = 0, ans;

    for(int i = 1; i <= len; i++){
        st = s2.substr(0, i);
        if(st < s) cnt++;
        else break;
    }
    ans = k - cnt;
    if(ans >= 0 && cnt > 0) dfs(s, s2, ans);

    cnt = 0;
    for(int i = 1; i <= len; i++){
        st = s1.substr(0, i);
        if(st < s) cnt++;
        else break;
    }
    ans = k - cnt;
    if(ans >= 0 && !(cnt == 0 && ans < len)) dfs(s, s1, ans);

    cnt = 0;
    for(int i = 0; i < len; i++){
        st = s4.substr(i);
        if(st < s) cnt++;
    }
    ans = k - cnt;
    if(ans >= 0 && cnt > 0) dfs(s, s4, ans);

    cnt = 0;
    for(int i = 0; i < len; i++){
        st = s3.substr(i);
        if(st < s) cnt++;
    }
    ans = k - cnt;
    if(ans >= 0 && !(cnt == 0 && s3[len-2] == '1')) dfs(s, s3, ans);
}
int main(){
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);
    ios::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);
    cin >> c >> T;
    while(T--){
        int n, k;
        cin >> n >> k;
        string s;
        cin >> s;
        k -= check(s, s);
        if(k <= 0){
            if(k < 0)
                cout << "Impossible" << endl;
            else
                cout << s << endl;
            continue;
        }
        dfs(s, s, k);
        if(!flag) cout << "Impossible" << endl;
        flag = 0;
    }
}

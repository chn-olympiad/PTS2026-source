#include <bits/stdc++.h>
#define int long long
using namespace std;
const int N = 3e3 + 10;

int n, k;
string s;
int a[N];

int c,T;

string gett() {
    vector<int> ops;
    for(int i=1;i<=15;i++) {
        if(a[i] == 0)break;
        ops.push_back(a[i]);
    }

    string t = s;
    for(auto x:ops) {
        if(x == 1) {
            t.insert(t.begin(), '1');
        } else if(x == 2) {
            t.push_back('1');
        } else if(x == 3) {
            t.insert(t.begin(), '0');
        } else if(x == 4) {
            t.push_back('0');
        }
    }

    return t;
}

int getcnt(string t) {
    int cnt = 0;
    for(int l=0;l<t.size();l++) {
        bool flag = true, flag2 = true;

        // int left = l, right=t.size() - 1, res = 0;
        // while(left <= right) {
        //     int mid=(left + right) / 2;
        //     int len = mid - l + 1;

        //     if(t.substr(l, len) < s) {
        //         left = mid + 1;
        //         res = mid + 1;
        //     } else {
        //         right = mid - 1;
        //     }
        // }

        // cnt += res - l + 1;

        for(int r=l;r<t.size();r++) {
            // if(t.substr(l, r-l+1) < s) 
            //     cnt++;

            int len = r-l+1, idxs = r-l;
            if(t[r] > s[idxs]) {
                flag = false;
            }

            if(t[r] >= s[idxs]) {
                flag2 = false;
            }

            if(len < s.size() && flag == true) {
                cnt++;
            } else if(len > s.size() && flag == true) {
                continue;
            } else if(len > s.size() && flag2 == true) {
                cnt++;
            } else if(len == s.size() && flag2 == true) {
                cnt++;
            } else if(t.substr(l, len) < s) {
                cnt++;
            }
        }
    }

    return cnt;
}

string ans;

void dfs(int p) {
    string t = gett();
    // cerr<<t<<"\n";

    if(t.size() >= 16)
        return;

    if(t.size() > ans.size()) {
        return;
    }

    if(getcnt(t) == k && t.size() < ans.size()) {
        ans = t;
    }

    if(getcnt(t) > k)
        return;

    for(int i=1;i<=4;i++) {
        a[p] = i;
        dfs(p+1);
        a[p] = 0;
    }
}

void solve() {
    memset(a, 0, sizeof a);

    cin>>n>>k;
    cin>>s;
    
    ans = "";

    for(int i=1;i<=n * 32;i++) {
        ans += "2";
    }

    if(1 <= c && c <= 3) {
        dfs(1);

        if(ans.size() && ans[0] == '2') {
            cout<<"Impossible\n";
        } else {
            cout<<ans<<"\n";
        }
    } else {
        bool specialB = true, specialC = true;

        for(int i=0;i<n;i++) {
            if(s[i] == '0')
                specialC = false;
            else if(s[i] == '1')
                specialB = false;
        }

        if(specialB) {
            string t = s;

            while(getcnt(t) < k) {
                t += '0';
            }

            cout<<t<<"\n";
        } else if(specialC) {
            bool flag = false;

            for(int cnt0=0;cnt0<=100;cnt0++) {
                if(flag)break;

                string t = s;

                for(int i=1;i<=cnt0;i++) {
                    t += '0';
                }

                int m = t.size();
                t += t;

                for(int i=0;i<=m;i++) {
                    if(getcnt(t.substr(i, m)) == k) {
                        cout<<t.substr(i, m)<<"\n";
                        flag = true;
                        break;
                    }

                    // cerr<<t.substr(i, m)<<"\n";
                }
            }

            if(flag == false)
                cout<<"Impossible\n";

            // if(getcnt(t) == k+1) {
            //     for(auto& c:t)
            //         c='1';
            //     cout<<t<<"\n";
            // } else if(getcnt(t) == k) {
            //     cout<<t<<"\n";
            // } else {
            //     cout<<"Impossible\n";
            // }
        } else {
            // cerr<<"std\n";
            cout<<"Impossible\n";
        }
    }
}

signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);

    cin >> c >> T;

    while(T--) {
        solve();
    }
    
    return 0;
}
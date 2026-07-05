#include<bits/stdc++.h>

using namespace std;

const int MAXN = 3e2 + 15;

int n, m, c;
int a[MAXN], b[MAXN];
int pre[MAXN], suf[MAXN];

string ans;
bool flag;

void dfs(const deque<int> &dq, const string &oper) {
    if(flag)return;
    if(dq.size() == m) {
        for(int i = 1; i <= m; i++) {
            if(dq[i - 1] != b[i])return;
        }
        ans = oper;
        flag = 1;
        return;
    }
    {
        deque<int>q = dq;
        q.push_back(q[0] ^ q[1]);
        q.pop_front(), q.pop_front();
        dfs(q, oper + '1');
    }
    {
        deque<int>q = dq;
        q.push_front(q.rbegin()[0] ^ q.rbegin()[1]);
        q.pop_back(), q.pop_back();
        dfs(q, oper + '2');
    }
    // cout << oper << '\n';
    // for(int s : dq)cout << s << ' ';
    // cout << '\n';
}

void solve() {
    cin >> n >> m;
    for(int i = 1; i <= n; i++) {
        cin >> a[i];
    }
    for(int i = 1; i <= m; i++) {
        cin >> b[i];
    }
    if(c <= 2) {
        flag = 0;
        deque<int>dq;
        for(int i = 1; i <= n; i++)dq.push_back(a[i]);
        dfs(dq, {});
        if(!flag) {
            cout << "No\n";
        } else {
            cout << "Yes\n";
            for(char op : ans)cout << op << ' ';
            cout << '\n';
        }
        return;
    }
    if(c == 3) {
        int ans = 0;
        for(int i = 1; i <= n; i++)ans ^= a[i];
        cout << (ans == b[1] ? "Yes\n" : " No\n");
        if(ans == b[1]) {
            for(int s = n - 1; s--; cout << "1 ");
            cout << '\n';
        }
        return;
    }
    if(c <= 6) {
        int g = n % 3;
        for(int i = 1; i <= n; i++) {
            pre[i] = pre[i - 1] ^ a[i];
        }
        suf[n + 1] = 0;
        for(int i = n; i; i--) {
            suf[i] = suf[i + 1] ^ a[i];
        }
        int ans_l = -1, ans_r = -1;
        string type = "";
        for(int l = 1, r = g; r <= n; l += 3, r += 3) {
            int al = pre[l], ar = suf[r];
            if(g == 2 && al == b[1] && ar == b[2]) {
                ans_l = l, ans_r = r;
                break;
            }
            if(g == 3) {
                if(ar == b[1] && (al ^ a[r - 1]) == b[2]) {
                    ans_l = l, ans_r = r;
                    type = "1";
                    break;
                }
                if((ar ^ a[r - 1]) == b[1] && al == b[2]) {
                    ans_l = l, ans_r = r;
                    type = "2";
                    break;
                }
            }
            if(g == 4) {
                if((al ^ a[l + 1]) == b[1] && (ar ^ a[r - 1]) == b[2]) {
                    ans_l = l, ans_r = r;
                    type = "1";
                    break;
                }
                if(a[l + 1] == b[1] && (al ^ ar ^ a[r - 1]) == b[2]) {
                    ans_l = l, ans_r = r;
                    type = "2 1";
                    break;
                }
                if((al ^ ar ^ a[l + 1]) == b[1] && a[r - 1] == b[2]) {
                    ans_l = l, ans_r = r;
                    type = "1 2";
                    break;
                }
            }
        }
        if(ans_l == -1 && ans_r == -1) {
            cout << "No\n";
        } else {
            cout << "Yes\n";
            for(int c = (ans_l - 1) / 3; c--;)cout << "1 1 2 ";
            for(int c = (n - ans_r) / 3; c--;)cout << "2 2 1 ";
            cout << type << '\n';
        }
        return;
    }
    if(c <= 11) {
        // suf[n + 1] = 0;
        // for(int i = n; i; i--) {
        //     suf[i] = suf[i + 1] ^ a[i];
        //     cout << suf[i] << ' ';
        // }
        // cout << '\n';
        int i = 4;
        for(; i <= m && a[i] == b[i]; i++);
        vector<int>l, r;
        for(int j = i; j <= n; j++)r.push_back(a[i]);
        vector<int>oper;
        for(int p = i; p <= m;) {
            if(l.size() >= 2 && r.empty() && (l.rbegin()[0] ^ l.rbegin()[1]) == b[p]) {
                p++;
                oper.push_back(1);
                l.pop_back(), l.pop_back();
            } else if(r.size() > 2){
                l.push_back(r.rbegin()[0] ^ r.rbegin()[1]);
                oper.push_back(2);
                r.pop_back(), r.pop_back();
            } else if(l.size() > 2){
                r.push_back(l.rbegin()[0] ^ l.rbegin()[1]);
                oper.push_back(1);
                l.pop_back(), l.pop_back();
            } else {
                cout << "No\n";
                return;
            }
        }
        cout << "Yes";
        for(int op : oper)cout << op << ' ';
        cout << '\n';
        return;
    }
    cout << "Yes";
    for(int i = 1; i <= n - m; i++) {
        cout << "1 ";
    }
    cout << '\n';
}

int main() {
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);
    int T;
    for(cin >> c >> T; T--; solve());
    return 0;
}
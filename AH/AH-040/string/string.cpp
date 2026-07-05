#include <bits/stdc++.h>
#define int long long
#define fi first
#define se second
using namespace std;

const int N = 2e3 + 10;

int n,k,a[N],b[N],mn = 1e9;
string s;
int ans[N];

bool cmp(string a,string b){//a > b
    int p = a.size() - 1,q = b.size() - 1;
    for(int i = 1;i <= min(p,q);i ++){
        if(a[i] > b[i]) return 1;
        else if(a[i] < b[i]) return 0;
    }return p > q;
}

void check(int m){
    if(mn <= m) return;
    int f = 0;
    for(int i = 1;i <= m - n + 1;i ++){
        int flag = 0;
        for(int j = i;j <= i + n - 1;j ++) if(a[j - i + 1] != b[j]) flag = 1;
        if(!flag) {f = 1;break;}
    }
    if(f == 0) return;
    int sum = 0;
    for(int l = 1;l <= m;l ++){
        for(int r = l;r <= m;r ++){
            string t;t += ' ';
            for(int i = l;i <= r;i ++) t += (char)(b[i] + '0');
            sum += cmp(s,t);
            //cout << s << t << ' ' << cmp(s,t) << '\n';
        }
    }
    if(sum == k && m < mn){
        mn = m;
        for(int i = 1;i <= m;i ++) ans[i] = b[i];
    }
}

void dfs(int step){
    if(step >= n + 1) check(step - 1);
    if(step > 15) return;
    b[step] = 0;dfs(step + 1);
    b[step] = 1;dfs(step + 1);
}

signed main(){

    ios::sync_with_stdio(0);
    cin.tie(0);

    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
   // cout << cmp(" 1101"," 1101");
    int c,T;cin >> c >> T;
    while(T --){
            mn = 1e9;
        cin >> n >> k >> s;
        s = ' ' + s;
        for(int i = 1;i <= n;i ++) a[i] = s[i] - '0';
        dfs(1);
        if(mn == 1e9) cout << "Impossible\n";
        else {
                for(int i = 1;i <= mn;i ++) cout << ans[i];cout << '\n';
        }
    }


    return 0;
}

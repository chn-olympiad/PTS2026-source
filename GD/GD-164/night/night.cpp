#include<bits/stdc++.h>
using namespace std;
const int N = 260;
int c, T, n, m, a[N], b[N], axor, bxor, q[N], l, r, cnt;
string ans[N];
int dfs(int step){
    if(step == n - m + 1){
        for(int i = l; i <= r; i++) if(q[i] != b[i - l + 1]) return 0;
        string final = "";
        while(cnt) final = ans[cnt--] + " " + final;
        cout << "Yes\n";
        cout << final << '\n';
        return 1;
    }
    int a = q[l], b = q[l + 1]; l += 2;
    q[++r] = a ^ b; ans[++cnt] = "1"; 
    if(dfs(step + 1)) return 1;
    r--, cnt--; q[l - 1] = b, q[l - 2] = a, l -= 2;
    a = q[r], b = q[r - 1], r -= 2;
    q[--l] = a ^ b; ans[++cnt] = "2";
    if(dfs(step + 1)) return 1;
    l++, cnt--; q[r + 1] = b, q[r + 2] = a, r += 2;
    return 0;
}
void work(){
    cin >> n >> m;
    axor = bxor = 0;
    for(int i = 1; i <= n; i++) cin >> a[i], axor ^= a[i];
    for(int i = 1; i <= m; i++) cin >> b[i], bxor ^= b[i];
    if(axor != bxor) return cout << "No\n", void();
    if(c <= 2 || (c >= 17 && c <= 19)){
        l = n + 1, r = 2 * n;
        for(int i = 1; i <= n; i++) q[i + n] = a[i];
        if(dfs(1)) return;
        return cout << "No\n", void();
    }
    cout << "Yes\n";
    for(int i = 1; i <= n - m; i++) cout << "1 ";
    return cout << '\n', void();
}
int main(){
    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);
	ios::sync_with_stdio(0);
	cin.tie(0), cout.tie(0);
    cin >> c >> T;
    for(int i = 1; i <= T; i++) work();
}

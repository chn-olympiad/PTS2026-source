#include<iostream>
#include<algorithm>
using namespace std;
#define int long long
const int N = 10005;
const int inf = 1e18;

int n,k,m=inf,a[N],minn[N];
string dp[2005];
string s,res,num;

void dfs(int x)
{
    // cout << x << '\n';
    if(x >= 17) return ;
    if(x > n)
    {
        bool flag = 0;
        for(int i=1;i+n-1<=x-1;i++)
        {
            string t = " ";
            for(int j=i;j<=i+n-1;j++) t += num[j];
//            cout << t << "-" << s << '\n';
            if(t == s) {flag = 1; break;}
        }
        // cout << x - 1 << " " << num << " " << flag << '\n';
        if(flag == 1)
        {
            // cout << x - 1 << " " << num << " ";
            int ans = 0;
            for(int i=1;i<=x-1;i++)
            {
                string t = " ";
                for(int j=i;j<=x-1;j++)
                {
                    t += num[j]; // cout << i << " " << j << " " << t << '\n';
                    if(num[j] > s[j-i+1]) break;
                    if(num[j] < s[j-i+1]) {ans += x - j; break;}
                    ans++;
                    if(s == t) {ans--; break;}
                    // cout << i << " " << j << '\n';
                }
            }
            // cout << ans << '\n';
            if(ans == k && m > x - 1) {m = x - 1, res = num; return ;}
            if(ans > k) return ;
        }
    }
    num[x] = '1'; dfs(x+1);
    num[x] = '0'; dfs(x+1); num[x] = ' ';
}

signed main()
{
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);
    int ccc, ttt; cin >> ccc >> ttt;
    while(ttt--)
    {
        cin >> n >> k >> s; s = " " + s; m = inf; res = "";
        if(1 <= ccc && ccc <= 3)
        {
            num.resize(20); for(int i=0;i<=20;i++) num[i] = ' '; dfs(1);
            if(m == inf) cout << "Impossible";
            else for(int i=1;i<res.size();i++) if(res[i] == ' ') break; else cout << res[i];
            cout << '\n';
        }
        if(4 <= ccc && ccc <= 6)
        {
            for(int i=1;i<n;i++) a[i] = i * (i + 1) / 2;
            for(int i=n;i<=10000;i++) a[i] = (2 * i - n + 2) * (n - 1) / 2;
            if(a[n] > k) cout << "Impossible" << '\n';
            else
            {
               for(int i=1;i<=k;i++) minn[i] = inf, dp[i] = "";
                for(int i=1;i<=10000;i++) if(a[i] <= k)
                {
                    for(int j=1;j<=i;j++) dp[a[i]] += '0';
                    minn[a[i]] = i;
                }
                // for(int i=1;i<=20;i++) cout << a[i] << " "; cout << '\n';
    //            cout << a[334] << " " << a[335] << " " << '\n';
                for(int i=1;i<=k;i++)
                {
                    for(int j=1;j<i;j++)
                    {
                        if(minn[i] > minn[j] + minn[i-j] + 1)
                            minn[i] = minn[j] + minn[i-j] + 1, dp[i] = dp[j] + '1' + dp[i-j];
                    }
                }
                cout << dp[k] << '\n';
            }
        }
    }
    return 0;
}

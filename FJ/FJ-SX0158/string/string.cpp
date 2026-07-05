#include <bits/stdc++.h>
#define int long long
#define pii pair <int,int>
#define mpi make_pair
#define fi first
#define se second
using namespace std;
const int maxn=2e3+10;
const int maxm=1e6+10;
const int mod=998244353;
const int INF=1e18;
int c,T,n,k,dp[maxn],pre[maxn],dp2[maxn][maxn];
string s;
int calc(int n,int m){return (n+m)*(m-n+1)/2;}
void solve()
{
    cin >> n >> k >> s;
    if (c<=3)
    {
        for (int i=n;i<=15;i++) for (int x=0;x<(1<<i);x++)
        {
            int cnt=0,flag=0;
            for (int l=0;l<i;l++)
            {
                int flg=1;
                for (int j=0;j+l<i;j++)
                {
                    char ch='0'+((x>>l+j)&1);
                    if (j<n)
                    {
                        if (flg&&ch>s[j]) break;
                        else if (ch==s[j]) flg&=1;
                        else if (ch<s[j]) flg=0;
                    }
                    else
                    {
                        if (flg) break;
                    }
                    if (j==n-1&&flg) flag=1;
                    else cnt++;
                    if (cnt>k) break;
                }
                if (cnt>k) break;
            }
            if (cnt==k&&flag)
            {
                for (int j=0;j<i;j++) cout << ((x>>j)&1);
                cout << "\n";
                return;
            }
        }
        cout << "Impossible\n";
        return;
    }
    if (c<=6)
    {
        for (int i=0;i<=k;i++) dp[i]=INF;
        dp[0]=0;
        for (int i=1;i<=k;i++) for (int j=1;calc(max(1ll,j-n+2),j)<=i;j++) if (dp[i]>dp[i-calc(max(1ll,j-n+2),j)]+1+j) dp[i]=dp[i-calc(max(1ll,j-n+2),j)]+1+j,pre[i]=j;
        string ans="";
        int flg=0;
        for (int i=k;i;i-=calc(max(1ll,pre[i]-n+2),pre[i]))
        {
            if (i!=k) ans+='1';
            for (int j=1;j<=pre[i];j++) ans+='0';
            flg|=pre[i]>=n;
        }
        if (flg) cout << "Yes\n" << ans << "\n";
        else cout << "Impossible\n";
        return;
    }
    if (c<=9)
    {
        for (int i=n;i<=k;i++)
        {
            int sum=i*(i+1)/2;
            string ans="";
            for (int j=1;j<=i;j++) ans+='0';
            int lst=0,flg=0;
            for (int j=n-1;j<i;j++)
            {
                if (sum-(i-j)>=k)
                {
                    sum-=(i-j);
                    for (int l=max(lst,j-n+1);l<=j;l++) ans[l]='1';
                    lst=j+1;
                    flg=1;
                }
                else j+=n-1;
            }
            if (sum==k&&flg)
            {
                cout << "Yes\n" << ans << "\n";
                return;
            }
        }
        cout << "Impossible\n";
        return;
    }
}
signed main()
{
    ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    cin >> c >> T;
    while (T--) solve();
    return 0;
}
/*

g++ string.cpp -o string -O2 -std=c++14 -Wall

./string

7 5
7 1997
1111111
48 1592
111111111111111111111111111111111111111111111111
1 1997
1
47 560
11111111111111111111111111111111111111111111111
9 1202
111111111

*/
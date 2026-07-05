#include<bits/stdc++.h>
using namespace std;
#define int long long
int c,T,n,k,len,dp[2005],pre[2005];
string s;
bool flag;
bool check(string t)
{
    int num = 0;
    for(int l = 1;l <= len;l++)
    {
        for(int i = 0;i < len-l+1;i++)
        {
            string x = t.substr(i,l);
            if(x < s) num++;
        }
    }
    return num == k;
}
void dfs(string t,int k,int l)
{
    if(flag) return;
    if(k >= len)
    {
        if(check(t))
        {
            flag = true;
            cout << t << "\n";
        }
        return;
    }
    if(k == l)
    {
        dfs(t+s,k+n,l);
        return;
    }
    dfs(t+"0",k+1,l);
    dfs(t+"1",k+1,l);
}
int f(int x)
{
    int sum = 0;
    for(int i = 1;i < n;i++) sum += max(0ll,x-i+1);
    return sum;
}
signed main()
{
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    cin >> c >> T;
    if(c <= 3)
    {
        while(T--)
        {
            cin >> n >> k >> s;
            flag = false;
            for(len = n;len <= 15;len++)
            {
                for(int l = 0;l <= len-n;l++)
                {
                    dfs("",0,l);
                    if(flag) break;
                }
                if(flag) break;
            }
            if(!flag) cout << "Impossible\n";
        }
    }
    else if(c <= 6)
    {
        while(T--)
        {
            cin >> n >> k >> s;
            if(f(n) > k)
            {
                cout << "Impossible\n";
                continue;
            }
            memset(dp,0x3f,sizeof(dp));
            memset(pre,0,sizeof(pre));
            for(int i = 0;i <= 1000;i++)
            {
                if(f(i) <= k) dp[f(i)] = i;
            }
            for(int i = 1;i <= k;i++)
            {
                for(int j = 1;j <= 1000;j++)
                {
                    if(i >= f(j))
                    {
                        if(dp[i-f(j)]+(j+1) < dp[i]) pre[i] = j;
                        dp[i] = min(dp[i],dp[i-f(j)]+(j+1));
                    }
                }
            }
            while(pre[k])
            {
                for(int i = 1;i <= pre[k];i++) cout << 0;
                k -= f(pre[k]);
                cout << 1;
            }
            for(int i = 1;i <= dp[k];i++) cout << 0;
            cout << "\n";
        }
    }
    return 0;
}
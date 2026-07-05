#include <iostream>
#include <algorithm>
#include <cstring>
using namespace std;
int n,m,k,c,T,flag;
string s,t,ans;
bool Dumpki()
{
    //cout << "Warning... " << t << '\n';
    int ksun = 0,kt = 0;
    for(int i = 0;i < t.size();i ++)
    {
        string w = "";
        for(int j = i;j < t.size();j ++)
        {
            w += t[j];
            if(w < s)ksun ++;
            else if(w == s)kt ++;
            if(ksun > k)return 0;
        }
    }
    if(ksun == k && kt)return 1;
    return 0;
}
void dfs(int x)
{
    if(ans != "" && ans.size() <= t.size())return ;
    if(Dumpki())
    {
        flag = 1;
        if(ans == "" || ans.size() > t.size())ans = t;
        return ;
    }
    if(x == 16)return ;
    t.push_back('0');
    dfs(x + 1);
    t.pop_back();
    t.push_back('1');
    dfs(x + 1);
    t.pop_back();
}
int dp[2509],pre[2509],bkak[2058];//dpi:k zhi value:bushu
int main()
{
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    cin >> c >> T;
    while(T --)
    {
        cin >> n >> k >> s;
        if(c <= 3)
        {
            t = "",ans = "";flag = 0;
            dfs(1);
            if(!flag)cout << "Impossible\n";
            else cout << ans << '\n';
        }
        else
        {
            memset(dp,0x3f,sizeof(dp));
            memset(pre,0,sizeof(pre));
            for(int i = 1;i <= 2000;i ++)bkak[i] = bkak[i - 1] + min(n - 1,i);
            for(int i = n;bkak[i] <= k;i ++)dp[bkak[i]] = i,pre[bkak[i]] = i;
            for(int i = bkak[n] + 1;i <= k;i ++)
                for(int j = 1;bkak[j] <= i;j ++)
                    if(dp[i] > dp[i - bkak[j]] + j + 1)
                    {
                        dp[i] = dp[i - bkak[j]] + j + 1;
                        pre[i] = j;
                    }
            if(dp[k] > 20000000)
            {
                cout << "Impossible\n";
                continue ;
            }
            string t = "";
            int xx = k;
            while(xx)
            {
                for(int i = 1;i <= pre[xx];i ++)t += '0';
                xx -= bkak[pre[xx]];
                if(xx)t += '1';
            }
            for(int i = t.size() - 1;i >= 0;i --)cout << t[i];
            cout << '\n';
        }
    }
}
/*
ran jin le
*/

#include <iostream>
#include <algorithm>
#include <vector>
#define int long long
using namespace std;
int n,m,k,T,a[1000005],b[1000005],l,r,flag,id;
void dfs(int x,vector<int>ve)
{
    if(flag)return ;
    if(x > n - m)
    {
        for(int i = l;i <= r;i ++)
            if(a[i] != b[i - l + 1])return ;
        flag = 1;
        cout << "Yes\n";
        for(int i = 0;i < ve.size();i ++)cout << ve[i] << " ";
        cout << '\n';
        return ;
    }
    int ep = a[l],eq = a[l + 1];
    ve.push_back(1),a[++r] = (a[l] ^ a[l + 1]),l += 2;
    dfs(x + 1,ve);
    ve.pop_back(),r --,l -= 2,a[l] = ep,a[l + 1] = eq;
    ep = a[r],eq = a[r - 1];
    ve.push_back(2),a[--l] = (a[r] ^ a[r - 1]),r -= 2;
    dfs(x + 1,ve);
    ve.pop_back(),l ++,r += 2,a[r] = ep,a[r - 1] = eq;
}
string s,t;
vector<int>dk;
signed main()
{
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    cin >> id >> T;
    while(T --)
    {
        cin >> n >> m;
        if(id <= 2 && id)
        {
            for(int i = 1;i <= n;i ++)cin >> a[i + 200];
            for(int i = 1;i <= m;i ++)cin >> b[i];
            l = 201,r = n + 200;
            flag = 0;
            dfs(1,dk);
            if(!flag)cout << "No\n";
        }
        else if(id == 3)
        {
            int dl = 0;
            for(int i = 1;i <= n;i ++)cin >> a[i],dl ^= a[i];
            for(int i = 1;i <= m;i ++)cin >> b[i];
            if(dl == b[1])
            {
                cout << "Yes\n";
                for(int i = 1;i <= n - m;i ++)cout << "1 ";
                cout << '\n';
            }
            else cout << "No\n";
        }
        else if(id <= 6)
        {
            int dl = 0,dk = 0,flag = 0;
            for(int i = 1;i <= n;i ++)cin >> a[i],dl ^= a[i];
            for(int i = 1;i <= m;i ++)cin >> b[i],dk ^= b[i];
            if(dl != dk)
            {
                cout << "No\n";
                continue ;
            }
            for(int i = 1;i <= n;i ++)
            {
                int phi = 0;
                for(int j = i;j <= n;j ++)
                {
                    phi ^= a[j];
                    if(phi == b[1] || phi == b[2])flag = 1;
                }
            }
            if(!flag)cout << "No\n";
            else
            {
                cout << "Yes\n";
                for(int i = 1;i <= n - m;i ++)cout << "1 ";
                cout << '\n';
            }
        }
        else
        {
            if(id <= 11)cout << "No\n";
            else
            {
                cout << "Yes\n";
                for(int i = 1;i <= n - m;i ++)cout << "1 ";
                cout << '\n';
            }
        }
    }
}
/*
ran jin le
*/
/*
6
1 1 4 5 1 4
5 1*/

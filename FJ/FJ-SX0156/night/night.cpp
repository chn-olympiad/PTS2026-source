#include<bits/stdc++.h>
using namespace std;
#define int long long
int c,T,n,m,step[25];
map<vector<int>,int> mp;
bool flag;
vector<int> a,b;
void dfs(vector<int> k,int s)
{
    if(flag) return;
    if(k == b)
    {
        cout << "Yes\n";
        for(int i = 1;i <= n-m;i++) cout << step[i] << " ";
        cout << "\n";
        flag = true;
        return;
    }
    if(k.size() <= 1) return;
    mp[k] = 1;
    int x = k[0],y = k[1];
    vector<int> c = k;
    k.erase(k.begin()); k.erase(k.begin()); k.push_back(x^y);
    if(!mp[k])
    {
        step[s] = 1;
        dfs(k,s+1);
    }
    x = c[c.size()-2],y = c[c.size()-1];
    c.erase(c.end()-1); c.erase(c.end()-1); c.insert(c.begin(),x^y);
    if(!mp[c])
    {
        step[s] = 2;
        dfs(c,s+1);
    }
}
signed main()
{
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    cin >> c >> T;
    while(T--)
    {
        a.clear(); b.clear();
        cin >> n >> m;
        for(int i = 1,x;i <= n;i++)
        {
            cin >> x;
            a.push_back(x);
        }
        for(int i = 1,x;i <= m;i++)
        {
            cin >> x;
            b.push_back(x);
        }
        mp.clear();
        flag = false;
        dfs(a,1);
        if(!flag) cout << "No\n";
    }
    return 0;
}
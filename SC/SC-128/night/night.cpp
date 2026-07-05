#include <bits/stdc++.h>
using namespace std;
const int N = 3e2 + 5;
deque <int> nw;
int f[N],g[N],tf[N];
int n,m;
int fnd;
void dfs(int u)
{
    if(u == n-m+1)
    {
        for(int i = 1;i<=n;i++)
            nw.push_back(f[i]);
        for(int i = 1;i<=n-m;i++)
        {
            if(tf[i] == 1)
            {
                int a = nw.front(),b;
                nw.pop_front();
                b = nw.front();
                nw.pop_front();
                nw.push_back(a^b);
            }
            else
            {
                int a = nw.back(),b;
                nw.pop_back();
                b = nw.back();
                nw.pop_back();
                nw.push_front(a^b);
            }
        }
        int t = 1;
        for(int i = 1;i<=m;i++)
        {
            if(nw.front() != g[i])  t = 0;
            nw.pop_front();
        }
        if(!t)  return ;
        fnd = 1;
        cout << "Yes\n";
        for(int i = 1;i<=n-m;i++)   cout << tf[i] <<" ";
        cout <<"\n";
        return ;
    }
    tf[u] = 1;
    dfs(u+1);
    if(fnd) return ;
    tf[u] = 2;
    dfs(u+1);
    if(fnd) return ;
}
int main()
{
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    int id,t;
    cin >> id >> t;
    while(t--)
    {
        cin >> n >> m;
        for(int i = 1;i<=n;i++)
            cin >> f[i];
        for(int i = 1;i<=m;i++)
            cin >> g[i];
        if(id == 3)
        {
            int s = 0;
            for(int i = 1;i<=n;i++) s ^= f[i];
            if(s == g[1])
            {
                cout <<"Yes\n";
                for(int i = 1;i<=n-1;i++)   cout << 1 <<" ";
                cout <<"\n";
            }
            else    cout <<"No\n";
            continue;
        }
        fnd = 0;
        dfs(1);
        if(!fnd)    cout <<"No\n";
    }
    return 0;
}
#include<bits/stdc++.h>
using namespace std;
const int N=5005,Mod=998244353;
int C,T;
int n;
vector<int> mp[N];
int main()
{
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    ios::sync_with_stdio(false);
    cin>>C>>T;
    while(T--)
    {
        cin>>n;
        for(int i=1;i<n;i++)
        {
            int u,v;
            cin>>u>>v;
            mp[u].push_back(v);
            mp[v].push_back(u);
        }
    }
    return 0;
}

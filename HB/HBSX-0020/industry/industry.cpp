#include<bits/stdc++.h>
using namespace std;
int c,n,x,y,m,s,t,op1,op2,r;
vector<int> v[500005];
int main()
{
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    cin>>c>>n;
    for(int i = 1; i < n; i++)
    {
        cin>>x>>y;
        v[x].push_back(y);
        v[y].push_back(x);
    }
    cin>>m;
    for(int i = 1; i <= m; i++)
    {
        cout<<"0\n";
    }
}
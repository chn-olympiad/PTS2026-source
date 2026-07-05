#include<bits/stdc++.h>
using namespace std;
int c,t,n,m,a[500005],b[500005],xx,yy;
int op[500005];
bool isok=0;
deque<int> dq;
void dfs(int layer)
{
    if(layer==(n-m+1)&&isok==0)
    {
        dq.clear();
        for(int i = 1; i <= n; i++) dq.push_back(a[i]);
        for(int i = 1; i <= n-m; i++)
        {
            if(op[i]==1)
            {
                xx=dq.front();
                dq.pop_front();
                yy=dq.front();
                dq.pop_front();
                dq.push_back(xx^yy);
            }
            else
            {
                xx=dq.back();
                dq.pop_back();
                yy=dq.back();
                dq.pop_back();
                dq.push_front(xx^yy);
            }
        }
        for(int i = 1; i <= m; i++)
        {
            if(dq.front()!=b[i]) return;
            dq.pop_front();
        }
        isok=1;
        cout<<"Yes\n";
        for(int i = 1; i <= n-m; i++) cout<<op[i]<<" ";
        cout<<'\n';
        return;
    }
    op[layer]=1;
    dfs(layer+1);
    if(isok) return;
    op[layer]=2;
    dfs(layer+1);
    return;
}
void sol1()
{
    while(t--)
    {
        cin>>n>>m;
        for(int i = 1; i <= n; i++) cin>>a[i];
        for(int i = 1; i <= m; i++) cin>>b[i];
        isok=0;
        dfs(1);
        if(isok==0)
        {
            cout<<"No\n";
        }
    }
}
void sol2()
{
    while(t--)
    {
        cin>>n>>m;
        for(int i = 1; i <= n; i++) cin>>a[i];
        for(int i = 1; i <= m; i++) cin>>b[i];
        for(int i = 2; i <= n; i++) a[1]^=a[i];
        if(a[1]==b[1])
        {
            cout<<"Yes\n";
            for(int i = 2; i <= n; i++) cout<<"1 ";
            cout<<"\n";
        }
        else
        {
            cout<<"No\n";
        }
    }
    return;
}
int main()
{
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    cin>>c>>t;
    if(c!=3) sol1();
    else if(c==3) sol2();
}
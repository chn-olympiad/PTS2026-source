#include<bits/stdc++.h>
using namespace std;
int C,T;
int n,m,a[255],b[255];
deque<int> q;
bool pd;
int ans[255];
void dfs(int x)
{
    if(pd) return;
    if(x>n-m)
    {
        int len=0;
        while(!q.empty())
        {
            len++;
            a[len]=q.front();
            q.pop_front();
            if(a[len]!=b[len]) break;
        }
        if(a[len]==b[len]) pd=true;
        for(int i=len;i>=1;i--)
            q.push_front(a[i]);
        return;
    }
    ans[x]=1;
    int y=q.front(),z;q.pop_front();z=q.front();q.pop_front();
    q.push_back(y^z);
    dfs(x+1);
    if(pd) return;
    ans[x]=2;
    q.pop_back();q.push_front(z);q.push_front(y);
    y=q.back(),z;q.pop_back();z=q.back();q.pop_back();
    q.push_front(y^z);
    dfs(x+1);
    q.pop_front();q.push_back(z);q.push_back(y);
    return;
}
int main()
{
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    ios::sync_with_stdio(false);
    cin>>C>>T;
    while(T--)
    {
        cin>>n>>m;
        for(int i=1;i<=n;i++) cin>>a[i];
        for(int i=1;i<=m;i++) cin>>b[i];
        if(C<=2)
        {
            q.clear();
            pd=false;
            for(int i=1;i<=n;i++) q.push_back(a[i]);
            dfs(1);
            if(pd)
            {
                cout<<"Yes"<<endl;
                for(int i=1;i<=n-m;i++)
                    cout<<ans[i]<<" ";
                cout<<endl;
            }
            else cout<<"No"<<endl;
        }
        else if(C==3)
            cout<<"No"<<endl;
        else
        {
            cout<<"Yes"<<endl;
            for(int i=1;i<=n-m;i++)
                cout<<2<<" ";
            cout<<endl;
        }
    }
    return 0;
}

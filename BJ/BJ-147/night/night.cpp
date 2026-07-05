#include<iostream>
#include<deque>
using namespace std;
int c,t,n,m;
const int nr=17;
int b[nr],path[nr];
deque<int>q;
bool ok=0;
void dfs(int id)
{
    if(q.size()==m)
    {
        bool flag=1;
        for(int i=1;i<=m;i++)
        {
            if(b[i]!=q.front())
            {
                for(int j=i-1;j>=1;j--)q.push_front(b[j]);
                flag=0;
                break;
            }
            q.pop_front();
        }
        if(flag)
        {
            ok=1;
            cout<<"Yes\n";
            for(int i=1;i<=n-m;i++)cout<<path[i]<<" ";cout<<'\n';
        }
        return;
    }
    int x=q.front();
    q.pop_front();
    int y=q.front();
    q.pop_front();
    q.push_back(x^y);
    path[id]=1;
    dfs(id+1);
    if(ok)return;
    q.pop_back();
    q.push_front(y);
    q.push_front(x);

    x=q.back();
    q.pop_back();
    y=q.back();
    q.pop_back();
    q.push_front(x^y);
    path[id]=2;
    dfs(id+1);
    if(ok)return;
    q.pop_front();
    q.push_back(y);
    q.push_back(x);
}
int main()
{
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>c>>t;
    while(t--)
    {
        cin>>n>>m;
        while(!q.empty())q.pop_front();
        for(int i=1;i<=n;i++)
        {
            int x;
            cin>>x;
            q.push_back(x);
        }
        for(int i=1;i<=m;i++)cin>>b[i];
        ok=0;
        dfs(1);
        if(!ok)cout<<"No\n";
    }
    return 0;
}

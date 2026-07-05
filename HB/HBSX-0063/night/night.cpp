#include <bits/stdc++.h>
using namespace std;
int n,m,c,t,a[300],b[300],s[300];
deque <int> q;
int l,r;
bool f=0;
int tot;
inline void dfs(int i)
{
    if(i>n-m||tot>1e6)
    {
        bool fl=0;
        int idx=1;
        int g[300]={0};
        for(;idx<=n-m;idx++){
                //cout<<s[idx]<<" ";
            if(s[idx]==1){
                if(q.size()){
                    l=q.front();
                    q.pop_front();
                }
                if(q.size()){
                    r=q.front();
                    q.pop_front();
                }
                q.push_back(l^r);
            }
            else{
                if(q.size()){
                    l=q.back(),q.pop_back();
                }
                if(q.size()){
                    r=q.back(),q.pop_back();
                }
                q.push_front(l^r);
            }
        }
        // cout<<"\n";
        idx=1;
        while(q.size()){
            if(q.front()!=b[idx++]){
                fl=1;
            }
            q.pop_front();
        }
        for(int x=1;x<=n;x++){
            q.push_back(a[x]);
        }

        if(fl==0){
            f=1;
        }
        return;
    }
    if(f) return;
    ++tot;
    s[i]=1;
    dfs(i+1);
    if(f) return;
    s[i]=2;
    dfs(i+1);
}
int main()
{
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    ios::sync_with_stdio(false);
    cin.tie(0),cout.tie(0);
    cin>>c>>t;
    while(t--)
    {
        f=0;
        cin>>n>>m;
        while(q.size()){
            q.pop_back();
        }
        for(int i=1;i<=n;i++)
        {
            cin>>a[i];
            q.push_back(a[i]);
        }
        for(int i=1;i<=m;i++)
        {
            cin>>b[i];
        }
        int o=0;
        if(m==1){
            for(int i=1;i<=n;i++){
                o^=a[i];
            }
            if(o==b[1])
            {
                cout<<"Yes\n";
                for(int i=1;i<=n-m;i++){
                    cout<<"1 ";
                }
                cout<<"\n";
            }
            else{
                cout<<"No\n";
            }
            continue;
        }

        dfs(1);
        if(f==0)
        {
            cout<<"No\n";
        }
        else{
            cout<<"Yes\n";
            for(int i=1;i<=n-m;i++)
            {
                cout<<s[i]<<" ";
            }
            cout<<"\n";
        }

    }


    return 0;
}

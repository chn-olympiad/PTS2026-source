#include <bits/stdc++.h>
using namespace std;
int c,n,m,x,len,tt;
bool fl;
int dp[100005];
vector<int> v[100005];
inline void dfs(int u,int dep,int pos,int fa)
{
  //  cout<<u;
    if(u==pos)
    {
        len=dep;
        fl=1;
        return;
    }
    if(fl==1)
    {
        return;
    }
    for(auto i:v[u])
    {
        if(i!=fa)dfs(i,dep+1,pos,u);
    }
}
int main()
{
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    ios::sync_with_stdio(false);
    cin.tie(0),cout.tie(0);
    cin>>c>>n;
    for(int i=1;i<n;i++)
    {
        int a,b;
        cin>>a>>b;
        v[a].push_back(b);
        v[b].push_back(a);
    }
    if(v[1].size()==1)
    {
        x=v[1][0];
    }
    else{
        x=1;
    }
  //  cout<<"x: "<<x<<"\n";
    cin>>m;
    while(m--)
    {
        fl=0;
        int s,t,ox,oy,r;
        cin>>s>>t>>ox>>oy>>r;
        int e=s==x?1:0;
        int d=t==x?1:0;
        if(s==t)
        {
            cout<<"1\n";
            continue;
        }
        if(r>2)
        {
            if(ox+oy==2) cout<<(3-e-d)*(3-e-d)<<"\n";
            else if(ox+oy==1) cout<<3-e-d<<"\n";
            else cout<<"1\n";
        }
        else if(r==2)
        {
            if(ox+oy==2)
            {
                if(e+d==0) cout<<"7\n";
                else if(e+d==1) cout<<"4\n";
                else cout<<"1\n";
            }
            else if(ox+oy==0)
            {
                if(e+d==0) cout<<"0\n";
                else cout<<"1\n";
            }
            else
            {
                if(s!=t)cout<<"2\n";
                else cout<<"1\n";
            }
        }
        else
        {
            if(c==1||c==0)
            {
                if(ox+oy==2) cout<<3-e-d<<"\n";
                else if(ox+oy==1) cout<<"1\n";
                else
                {
                    if(s==t) cout<<"1\n";
                    else cout<<"0\n";
                }
            }
            else
            {

                    if(ox+oy==2){
                        dfs(s,1,t,s);
                        cout<<len<<"\n";
                }
                else if(ox+oy==1) cout<<"1\n";
                else if(ox+oy==0)cout<<"0\n";
            }


        }
    }
    return 0;
}

#include<bits/stdc++.h>
using namespace std;
short c,t,m,n,ci[255];
long long vis[250][250];
bool ch=0;
deque<long long> a;
deque<long long> b;
//rp++;
void dfs(short l)
{
    if(l<=0)
    {
        for(short i=0;i<m;i++)
        {
            if(a[i]!=b[i])
            {
                return;
            }
        }
        cout<<"Yes"<<'\n';
        ch=1;
    }
    else
    {
        for(short i=1;i<=2;i++)
        {
            if(i==1)
            {
                ci[l]=i;
                a.push_back(a[0]^a[1]);
                a.pop_front(),a.pop_front();
                for(short i=0;i<a.size();i++)
                {
                    vis[l][i]=a[i];
                }
                dfs(l-1);
                for(short i=0;i<=l;i++)
                {
                   a[i]=vis[l+1][i];
                }   
                ci[l]=0;
            }
            if(i==2)
            {
                ci[l]=i;
                a.push_front(a[a.size()-1]^a[a.size()-2]);
                a.pop_back(),a.pop_back();
                 for(short i=0;i<a.size();i++)
                {
                    vis[l][i]=a[i];
                }
                dfs(l-1);
                for(short i=0;i<=l;i++)
                {
                    a[i]=vis[l+1][i];
                }
                ci[l]=0;
            }
        }
    }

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
        a.clear(),b.clear();
        for(short i=0;i<250;i++)
        {
            for(short j=0;j<250;j++)
            {
                vis[i][j]=0;
            }
        }
        for(short i=0;i<255;i++)
        {
            ci[i]=0;
        }
        cin>>n>>m;
        short y=n-m;
        for(short i=0;i<n;i++)
        {
            cin>>a[i];
        }
        for(short i=0;i<m;i++)
        {
            cin>>b[i];
        }
        if(!y)
        {
            ch=0;
            for(short i=0;i<m;i++)
            {
                if(a[i]!=b[i])
                {
                    cout<<"No"<<'\n';
                    ch=1;
                    break;
                }
            }
            if(!ch)
            {
                cout<<"Yes"<<'\n'<<'\n';
            }
        }
        else
        {
            ch=0;
            dfs(y);
            if(ch)
            {
                for(short i=y;i>0;i--)
                {
                    cout<<ci[i]<<' ';
                }
                cout<<'\n';
            }
            else
            {
                cout<<"No"<<'\n';
            }
        }
    }
    return 0;
}


//so strange error

//well,but you should know that Water_OR is the most lovely little girl in the world!

//when I graduate from my ******* high school ,I may study in HDU ,hope we can meet at XCPC

//here is HHH2309,thanks to all of you
//I'll put the full thx namelist in YNOID2T3

//more informations in blog.oiermeow.love
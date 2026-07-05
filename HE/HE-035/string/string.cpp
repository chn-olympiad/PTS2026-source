#include<bits/stdc++.h>
using namespace std;
int n,k,m;
string s;
bool cg=0;
char t[20];
void check()
{
    int cnt=0;
    for(int l=1;l<=m;l++)
    {
        for(int r=l;r<=m;r++)
        {
            string x=" ";
            for(int i=l;i<=r;i++)
            {
                x+=t[i];
            }
            if(x<s)
            {
                cnt++;
            }
        }
    }
    if(cnt==k)
    {
        cg=1;
        for(int i=1;i<=m;i++)
        {
            cout<<t[i];
        }
        cout<<'\n';
    }
}
void dfs(int x)
{
    if(x==m+1)
    {
        if(cg==0)
        {
            check();
        }
        return ;
    }
    t[x]='0';
    if(cg==1)
    {
        return ;
    }
    dfs(x+1);
    if(cg==1)
    {
        return ;
    }
    t[x]='1';
    if(cg==1)
    {
        return ;
    }
    dfs(x+1);
    if(cg==1)
    {
        return ;
    }

}
int main()
{
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    int C,T;
    cin>>C>>T;
    while(T--)
    {
        cin>>n>>k;
        cin>>s;
        s=' '+s;
        if(n<=15)
        {
            cg=0;
            for(int i=1;i<=n;i++)
            {
                t[i]=s[i];
            }
            check();
            if(cg==1)
            {
                continue;
            }
            for(int i=n+1;i<=15;i++)
            {
                m=i;
                dfs(1);
            }
            if(cg==0)
            {
                cout<<"Impossible"<<'\n';
            }
        }
    }
    return 0;
}


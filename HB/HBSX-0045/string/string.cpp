#include<bits/stdc++.h>
using namespace std;
int C,T;
int n,k,N;
string s,S,ans="Impossible";
int num=0;
void dfs(int y)
{
    num++;
    if(num>=N)
    {
        return ;
    }
    if(y>k || S.size()>k+n || (C<4 && S.size()>16))
    {
        return ;
    }
    if(ans!="Impossible" && S.size()>=ans.size())
    {
        return ;
    }
    if(y==k)
    {
        if(ans=="Impossible" || S.size()<ans.size())
        {
            ans=S;
        }
        return ;
    }
    string t,tS=S;
    int ty=y;
    S="0"+tS;
    for(int i=0;i<S.size();i++)
    {
        t=t+S[i];
        if(t<s)
        {
            ty++;
        }
    }
    dfs(ty);
    ty=y;
    S=tS+"0";
    for(int i=S.size()-1;i>=0;i--)
    {
        t=S[i]+t;
        if(t<s)
        {
            ty++;
        }
    }
    dfs(ty);
    ty=y;
    S="1"+tS;
    for(int i=0;i<S.size();i++)
    {
        t=t+S[i];
        if(t<s)
        {
            ty++;
        }
    }
    dfs(ty);
    ty=y;
    S=tS+"1";
    for(int i=S.size()-1;i>=0;i--)
    {
        t=S[i]+t;
        if(t<s)
        {
            ty++;
        }
    }
    dfs(ty);
    S=tS;
}
int main()
{
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    cin>>C>>T;
    while(T--)
    {
        cin>>n>>k;
        N=1000000/n;
        cin>>s;
        if(s=="0")
        {
            cout<<"Impossible"<<"\n";
            continue;
        }
        int sum=0;
        string t;
        for(int i=1;i<=n;i++)
        {
            t="";
            for(int j=i;j<=n;j++)
            {
                t=t+s[j-1];
                if(t<s)
                {
                    sum++;
                }
            }
        }
        S=s;
        ans="Impossible";
        num=0;
        dfs(sum);
        cout<<ans<<"\n";
        }
    return 0;
}

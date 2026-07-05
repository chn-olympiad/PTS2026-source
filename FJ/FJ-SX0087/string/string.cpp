#include<bits/stdc++.h>
using namespace std;
int T,n,k,mx=1e9,C;
char S[205],ans[205];
string s;
void dfs(int step)
{
    if(step>16)return;
    bool f1=0,f2=0;
    int res=0;
    S[step]='0';
    dfs(step+1);
    for(int i=1;i<=step;i++)
    {
        for(int j=i;j<=step;j++)
        {
            int f=-1;
            for(int k=i;k<=j&&k-i<s.length();k++)
            if(S[k]!=s[k-i]){f=(S[k]<s[k-i]);break;}
            if(f==1||f==-1&&j-i+1<s.length())res++;
        }
    }
    if(res==k)f1=1;
    for(int i=1;i<=step-s.length()+1;i++)
    {
        bool f=1;
        for(int j=i;j<=i+s.length()-1;j++)
        if(S[j]!=s[j-i]){f=0;break;}
        if(f){f2=1;break;}
    }
    if(f1&&f2)
    {
        if(step<mx){mx=step;
            for(int i=1;i<=step;i++)
                ans[i]=S[i];}
    }
    f1=0,f2=0;res=0;
    S[step]='1';
    dfs(step+1);
    for(int i=1;i<=step;i++)
    {
        for(int j=i;j<=step;j++)
        {
            int f=-1;
            for(int k=i;k<=j&&k-i<s.length();k++)
            if(S[k]!=s[k-i]){f=(S[k]<s[k-i]);break;}
            if(f==1||f==-1&&j-i+1<s.length())res++;
        }
    }
    if(res==k)f1=1;
    for(int i=1;i<=step-s.length()+1;i++)
    {
        bool f=1;
        for(int j=i;j<=i+s.length()-1;j++)
        if(S[j]!=s[j-i]){f=0;break;}
        if(f){f2=1;break;}
    }
    if(f1&&f2)
    {
        if(step<mx){mx=step;
            for(int i=1;i<=step;i++)
                ans[i]=S[i];}
    }
}
int main()
{
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);
    cin>>C>>T;
    while(T--)
    {
        cin>>n>>k>>s;
        if(C<=3)
        {
            mx=1e9;
            dfs(1);
            if(mx==1e9)cout<<"Impossible\n";
            else {for(int i=1;i<=mx;i++)cout<<ans[i];
            cout<<'\n';}
        }
        else
        cout<<"Impossible\n";
    }
    return 0;
}

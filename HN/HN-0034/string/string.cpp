#include<bits/stdc++.h>
using namespace std;
const int N=210;
int c,T,n,tr;
string s,t;
int check()
{
    int num=0,m=t.size()-1;
    for(int i=1;i<=m;i++)
    {
        int f=0;
        for(int j=i;j<=m;j++)
        {
            if(f==1)
            {
                num++;
                continue;
            }
            if(j-i+1<=n)
            {
                if(t[j]<s[j-i+1])
                {
                    f=1;
                    num++;
                }
                else if(t[j]==s[j-i+1])
                {
                    f=0;
                    if(j-i+1<n)
                    num++;
                }
                else
                {
                    break;
                }
            }
            else
            {
                break;
            }
        }
    }
    return num;
}
int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    cin>>c>>T;
    while(T--)
    {
        cin>>n>>tr;
        cin>>s;
        s=" "+s;
        bool f=0;
        for(int i=0;i<=15;i++)
        {
            for(int j=0;j<(1<<i);j++)
            {
                if(f==1)
                break;
                for(int k=0;k<=i;k++)
                {
                    t=" ";
                    for(int l=1;l<=k;l++)
                    {
                        if((j&(1<<l-1))!=0)
                        {
                            t+='1';
                        }
                        else
                        {
                            t+='0';
                        }
                    }
                    for(int l=1;l<=n;l++)
                    {
                        t+=s[l];
                    }
                    for(int l=k+1;l<=i;l++)
                    {
                        if((j&(1<<l-1))!=0)
                        {
                            t+='1';
                        }
                        else
                        {
                            t+='0';
                        }
                    }
                    if(check()==tr)
                    {
                        for(int l=1;l<t.size();l++)
                        {
                            cout<<t[l];
                        }
                        cout<<'\n';
                        f=1;
                        break;
                    }
                }    
            }
        }
        if(f==0)
        {
            cout<<"Impossible"<<'\n';
        }
    }
    return 0;
}
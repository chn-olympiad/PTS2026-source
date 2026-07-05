#include<bits/stdc++.h>
using namespace std;

int C,T;
int n,k;
string s,t;

bool check()
{
    bool ff=0;
    for(int i=0;i<=t.size()-s.size();i++)
    {
        bool f=1;
        for(int j=0;j<s.size();j++)
        {
            if(t[i+j]!=s[j])
            {
                f=0;break;
            }
        }
        if(f)
        {
            ff=1;break;
        }
    }
    if(!ff)return 0;
    int cnt=0;
    for(int i=0;i<t.size();i++)
    {
        for(int j=0;j<s.size()&&i+j<t.size();j++)
        {
            if(t[i+j]>s[j])break;
            if(t[i+j]<s[j])
            {
                cnt+=t.size()-i-j;
                break;
            }
            if(j!=s.size()-1)cnt++;
        }
    }
    return cnt==k;
}

bool dfs(int dep)
{
    if(dep==-1)
    {
        if(check())
        {
            cout<<t<<endl;
            return 1;
        }
        else return 0;
    }
    t[dep]='0';
    if(dfs(dep-1))return 1;
    t[dep]='1';
    if(dfs(dep-1))return 1;
    return 0;
}

void A()
{
    for(int i=s.size();i<=15;i++)
    {
        t.clear();
        for(int j=0;j<i;j++)t+='0';
        if(dfs(i-1))return;
    }
    cout<<"Impossible\n";
    return;
}

int func(int x)
{
    if(x==1)return 1;
    if(x<n)return x*(x+1)/2;
    return (x-n+1)*(n-1)+(n-1)*n/2;
}

int main()
{
    ios::sync_with_stdio(0);
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    cin>>C>>T;
    while(T--)
    {
        cin>>n>>k;
        cin>>s;
        if(C<=3)A();
        else if(C<=6)
        {
            if(func(n)>k)cout<<"Impossible\n";
            else
            {
                bool f=0;
                for(int i=k;i>0;i--)
                {
                    while(k>=func(i))
                    {
                        if(f)cout<<1;
                        for(int j=0;j<i;j++)cout<<0;
                        k-=func(i);
                        f=1;
                    }
                }
                cout<<endl;
            }
        }

    }


    return  0;
}

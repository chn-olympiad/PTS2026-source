#include<bits/stdc++.h>
using namespace std;
string fl="0";
int c,t,n,k;
string s;
int check(int p)
{
    //cout<<"t"<<fl<<' ';
    int cnt=0;
    bool isfind=false;
    for(int i=1;i<=p;i++)
    {
        for(int j=1;j<=p-i+1;j++)
        {
            //cout<<fl.substr(i,j)<<' ';
            if(fl.substr(i,j)==s) isfind=true;
            if(fl.substr(i,j)<s)
            {
                cnt++;
            }
        }
    }
    //cout<<cnt<<'\n';
    if(cnt==k&&isfind)
    {
        cout<<fl.substr(1,p)<<'\n';
        return 1;
    }
    return 0;
}
int f(int now,int p)
{
    if(now>p)
    {
        return check(p);
    }
    fl=fl.substr(0,now)+"0";
    if(f(now+1,p)==1) return 1;
    fl=fl.substr(0,now)+"1";
    if(f(now+1,p)==1) return 1;
    return 0;
}
int main()
{
    //printf("1");
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    cin>>c>>t;
    while(t--)
    {
        //bool flag1=true;
        cin>>n>>k;
        cin>>s;
        if(c>=1&&c<=3)
        {
            bool fexit=false;
            for(int i=1;i<=15;i++)
            {
                fl="0";
                if(f(1,i)==1)
                {
                    fexit=true;
                    break;
                }
            }
            if(!fexit)
            {
                cout<<"Impossible\n";
            }
        }
        else if(c>=4&&c<=6)
        {
            int now=0;
            bool fexit=false;
            bool isft=true;
            while(true)
            {
                if(fexit) break;
                if(!isft) cout<<"1";
                for(int i=1;i<=10005;i++)
                {
                    now+=min(i,n-1);
                    if(now==k)
                    {
                        for(int j=1;j<=i;j++)
                            cout<<"0";
                        fexit=true;
                        break;
                    }
                    if(isft&&now>=k&&i<n)
                    {
                        cout<<"Impossible";
                        fexit=true;
                        break;
                    }
                    if(now>k)
                    {
                        for(int j=1;j<i;j++)
                            cout<<"0";
                        now-=min(i,n-1);
                        break;
                    }
                }
                isft=false;
            }
            cout<<"\n";
        }
        else cout<<"manba\n";
    }
    return 0;
}
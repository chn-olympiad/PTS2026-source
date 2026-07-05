#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N=100005;
ll test,T,n,k,flag;
string s,t[105],answ;
bool check(ll k,string h)
{
    ll sum=0;
    for(int i=0;i<h.size();i++)
    {
        string z="";
        for(int j=i;j<h.size();j++)
        {
            z+=h[j];
            if(z<s)sum++;
        }
    }
    return k==sum;
}
void dfs(ll a,ll p,string h)
{
    if(a==p)
    {
        if(h.find(s)<=10000000)
        {
            if(check(k,h))
            {
                answ=h;
                flag=1;
                return;
            }
        }
    }
    else
    {
        string x=h+'0';
        string y=h+'1';
        dfs(a+1,p,x);
        dfs(a+1,p,y);
    }
}
void mokka(ll p)
{
    dfs(0,p,"");
}
int main()
{
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    cin>>test>>T;
    while(T--)
    {
        cin>>n>>k>>s;
        if(test<=3)
        {
            flag=0;
            answ="";
            for(int i=1;i<=15;i++)
            {
                mokka(i);
                if(flag){cout<<answ<<"\n";break;}
            }
            if(!flag)cout<<"Impossible\n";
        }
        else if(test>=4&&test<=6)
        {
            ll cnt=n*(n+1)/2-1,d=n-1;
            if(cnt>k)cout<<"Impossible\n";
            else if(cnt==k)cout<<s<<"\n";
            else
            {
                string ans="";
                t[1]="10";
                for(int i=2;i<2*n-2;i++)
                {
                    string an2="1";
                    ll d=1,cnt=0;
                    while(cnt<i)
                    {
                        if(cnt+d<=i)
                        {
                            cnt+=d;
                            an2+='0';
                        }
                        else
                        {
                            d=1;
                            cnt+=d;
                            an2+="10";
                        }
                        if(d<n-1)d++;
                    }
                    t[i]=an2;
                    //cout<<t[i]<<" ";
                }
                while(cnt<k)
                {
                    if(k-cnt<n*2-2)
                    {
                        string p=s+t[k-cnt];
                        if(ans=="")ans=p;
                        else
                        {
                            if(p.size()<ans.size())ans=p;
                        }
                    }
                    if(d<n-1)d++;
                    if(cnt+d<=k)
                    {
                        cnt+=d;
                        s+='0';
                    }
                    else
                    {
                        d=1;
                        cnt+=d;
                        s+="10";
                    }
                }
                cout<<(s.size()<ans.size()?s:ans)<<"\n";
            }
        }
        else if(test>=7&&test<=9)
        {
            ll cnt=n*(n+1)/2-1;
            if(cnt>k)cout<<"Impossible\n";
            else if(cnt==k)cout<<s<<"\n";
            else
            {
                ll cr=0,i=n;
                while(i*(i+1)/2<k)
                {
                    i++;
                }
                cr=i*(i+1)/2-k;
                //cout<<cr<<" ";
                for(int j=1;j<=i;j++)
                {
                    if(j>=cr&&j<=cr+n-1)cout<<1;
                    else cout<<0;
                }
                cout<<"\n";
            }
        }//不可以不可以总司令
    }
    return 0;
}

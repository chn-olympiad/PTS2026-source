#include<bits/stdc++.h>
using namespace std;
const int maxn=2005;
int c,t;
string s;
int n,k;
string b,d;
int calc(string x)
{
    int len=x.size();
    int ans=0;
    for(int i=0;i<len;i++)
    {
        for(int j=0;j+i<len;j++)
        {
            if(x[i+j]<s[j]){ans+=(len-(i+j));break;}
            else if(x[i+j]>s[j]){break;}
            else ans++;
            if(j==s.size()-1){ans--;break;}
        }
    }
   // cout<<x<<" "<<ans<<"\n";
    return ans;
}
string solve()
{
    for(int i=0;i+n<=15;i++)
            {
                for(int j=0;j<=i;j++)
                {
                    
                    for(int p=0;p<(1<<j);p++)
                    {string x="";
                        for(int l=1;l<=j;l++)
                            if(p&(1<<l-1))x+='1';
                            else x+='0';
                        x+=s;
                        string x1=x;
                        int op=i-j;
                        for(int q=0;q<(1<<op);q++)
                        {
                            x=x1;
                            for(int l=1;l<=op;l++)
                            if(q&(1<<l-1))x+='1';
                            else x+='0';
                            if(calc(x)==k)return x;
                        }
                    }
                }
            }
            return "Impossible";
}
int f[maxn],g[maxn],g1[maxn];

int main()
{
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    cin>>c>>t;
    while(t--)
    {
        cin>>n>>k>>s;
        if(calc(s)>k)
        {
            cout<<"Impossible\n";
            continue;
        }
        if(c<=3)
        {
            cout<<solve()<<"\n";
        }
        if(c>=4 && c<=6)
        {
            string x="";
            for(int i=1;i<=k;i++)f[i]=1e9;
            f[0]=0;
            int o=0;
            for(int i=1;;i++)
            {
                o+=min(i,n-1);
                if(o>k)break;
                if(f[o]>i)f[o]=i,g[o]=i,g1[o]=o;
                for(int j=o;j<=k;j++)
                {
                    if(f[j-o]+i+1<f[j])f[j]=f[j-o]+i+1,g[j]=i,g1[j]=o;
                }
               // cout<<f[o]<<" "<<o<<" "<<g[o]<<"\n";
            }
            int p=k;
            while(p>0)
            {
                if(p!=k)cout<<"1";
                for(int j=1;j<=g[p];j++)cout<<"0";
                if(g1[p]==0)break;
                p-=g1[p];
            }
            cout<<"\n";
        }
       /* if(c>=7 && c<=9)
        {

        }*/
    }
    return 0;
}
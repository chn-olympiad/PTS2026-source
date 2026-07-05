#include<bits/stdc++.h>
using namespace std;
int c,t;
int n,k;
string s;
int f(int x)
{
    return x*(x+1)/2;
}
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);cout.tie(0);
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    cin>>c>>t;
    while(t--)
    {
        cin>>n>>k;
        cin>>s;
        bool tB=true,tC=true;
        /*
        for(int i=0;i<n;i++)
        {
            if(s[i]!=0) tB=false;
            if(s[i]!=1) tC=false;
        }
        */
        if(tB)
        {
            if(n*(n-1)/2>k) cout<<"Impossible\n";
            else
            {
                int p=k/(n-1);
                int start=p+k/2;
                int minlen=2147483646;
                int cnt0,llast;
                for(int i=1;i<=n;i++)
                {
                    int sum=(start+(start-n+2))*(n-1)/2;
                    int last=k-sum;
                    if(last<0) continue;
                    if(last==0)
                    {
                        for(int i=1;i<=start;i++) cout<<0;
                        break;
                    }
                    int nowlen=start;
                    int tmp=last;
                    for(int i=80;i>=1;i--)
                        while(last>=f(i))
                        {
                            last-=f(i);
                            nowlen+=i+1;
                        }
                    if(minlen>nowlen)
                    {
                        minlen=nowlen;
                        cnt0=start;llast=tmp;
                    }
                    start--;
                }
                for(int i=1;i<=cnt0;i++) cout<<0;
                for(int i=80;i>=1;i--)
                        while(llast>=f(i))
                        {
                            llast-=f(i);
                            cout<<1;
                            for(int j=1;j<=i;j++) cout<<0;
                        }
                cout<<"\n";
            }
        }
    }
    return 0;
}

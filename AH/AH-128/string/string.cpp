#include<bits/stdc++.h>
using namespace std;
const int N=205;
int c,T;
int n,k;
int a[N];
int hjql[N];//后加0，前取0；
int hjqq1[N];//后加0，前去数；
int hjqq2[N];//后加0，前去数；
//int qjhq[N];
//int qjhq1[N];
//int qjhq2[N];
int q[N][N];
signed main()
{
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    cin>>c>>T;
    while(T--)
    {
        cin>>n>>k;
        memset(a,0,sizeof a);
        memset(hjql,0,sizeof hjql);
        memset(hjqq1,0,sizeof hjqq1);
        memset(hjqq2,0,sizeof hjqq2);
        memset(q,0,sizeof q);
        char ch[n+1];
        for(int i=1;i<=n;i++)
            cin>>ch[i];
        for(int i=1;i<=n;i++)
            a[i]=ch[i]-'0';
        bool flag=true;
        for(int i=1;i<=n;i++)
        if(a[i]==1)
        flag=false;
        if(flag)
        {
            cout<<"Impossible\n";
            continue;
        }
        for(int i=1;i<=n;i++)
        {
            for(int j=i;j<=n;j++)
            {
                bool boo=true;
                for(int k=i;k<=j;k++)
                {
                    if(a[k]<a[k-i+1])
                    {
                        boo=false;
                        q[0][0]++;
                        break;
                    }
                    if(a[k]>a[k-i+1])
                    {
                        boo=false;
                        break;
                    }
                }
                if(boo&&(!(i==1&&j==n)))
                {
                    q[0][0]++;
                }
            }
        }
        for(int i=1;i<n;i++)
        {
            bool now=false;
            for(int j1=1;j1<=n;j1++)
            {
                int j2=j1-i;
                int now2;
                if(j2<=0)
                    now2=0;
                else
                    now2=a[j2];
                if(now2<a[j1])
                {
                    now=true;
                    break;
                }
                if(now2>a[j1])
                break;
            }
            if(now)
                hjql[i]=hjql[i-1]+1;
            else
                hjql[i]=hjql[i-1];
        }
        for(int i=1;i<n;i++)
        {
            hjqq1[i]=hjqq1[i-1];
            hjqq2[i]=hjqq2[i-1];
            for(int j1=1;j1<=n;j1++)
            {
                int j2=j1+i;
                int now2;
                if(j2==n+1)
                {
                    bool boo=false;
                    for(;j1<=n;j1++)
                    if(a[j1]==1)
                    {
                        boo=true;
                        break;
                    }
                    if(boo)
                    {
                        hjqq1[i]++;
                        break;
                    }
                    else
                    {
                        hjqq2[i]++;
                        break;
                    }
                }
                now2=a[j2];
                if(now2<a[j1])
                {
                    hjqq1[i]++;
                    break;
                }
                if(now2>a[j1])
                {
                    break;
                }
            }
        }
        bool idk=true;
        for(int li=1;li<=k;li++)
        {
            for(int qi=0;qi<=li;qi++)
            {
                int ho=li-qi;
                if(ho==0)
                {
                    q[qi][ho]=q[qi-1][ho]+qi;
                    for(int nq=1;nq<=n;nq++)
                    {
                        for(int j1=1;j1<=n;j1++)
                        {
                            int j2=j1-qi;
                            int now2;
                            if(j2<=0)
                                now2=0;
                            else
                                now2=a[j2];
                            if(j2>nq)
                                now2=-1;
                            if(now2<a[j1])
                            {
                                q[qi][ho]++;
                                break;
                            }
                            if(now2>a[j1])
                            {
                                break;
                            }
                        }
                    }
                    if(q[qi][ho]>=k)
                    {
                        idk=false;
                        for(int i=1;i<=qi;i++)
                            cout<<0;
                        for(int i=1;i<=n;i++)
                            cout<<a[i];
                        cout<<'\n';
                        break;
                    }
                }
                else
                {
                    q[qi][ho]=q[qi][ho-1];
                    q[qi][ho]+=ho;
                    q[qi][ho]+=hjqq1[n-1];
                    q[qi][ho]+=hjqq2[n-1]-hjqq2[ho];
                    q[qi][ho]+=hjql[qi];
                    if(q[qi][ho]>=k)
                    {
                        idk=false;
                        for(int i=1;i<=qi;i++)
                            cout<<0;
                        for(int i=1;i<=n;i++)
                            cout<<a[i];
                        for(int i=1;i<=ho;i++)
                            cout<<0;
                        cout<<'\n';
                        break;
                    }
                }
            //cout<<qi<<' '<<ho<<' '<<q[qi][ho]<<endl;
            }
            if(!idk)
                break;
        }
    }
    return 0;
}

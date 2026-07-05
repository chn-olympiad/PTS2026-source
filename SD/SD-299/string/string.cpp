#include<iostream>
#include<string>
#include<cstdio>
#include<algorithm>
using namespace std;
const int N=1e5+5;
const int K=3005;
int c,t,n,k;
string s;
int qaq=0;
int a[N],b[N];
int zaz=0,kkkk=k;
int d=0,ovo=0;
void qwq()
{
    while ((n-1)*(2*qaq-n+2)/2<=kkkk)
	{
        qaq++;
        if (qaq<n&&qaq*(qaq+1)/2>kkkk)
        {
            break;
        }
	}
    if (qaq>n)
    {
        qaq--;
        kkkk-=(n-1)*(2*qaq-n+2)/2;
    }
    else
    {
    	qaq--;
    	kkkk-=qaq*(qaq+1)/2;
    }
    d++;
    b[d]=qaq;
    if (kkkk!=0)
    {
        qaq=0;
        qwq();
    }
} 
void jd()
{
    for (int i=n;i<=zaz;i++)
    {
        d=0;
        kkkk=k;
        d++;
        b[d]=i;
        kkkk-=(n-2)*(2*i-n+2)/2;
        qwq();
        if (d<ovo)
        {
            ovo=d;
            for (int i=1;i<=d;i++)
            {
                a[i]=b[i];
            }
        }
    }
}
int main()
{
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    cin>>c>>t;
    while (t--)
    {
        cin>>n>>k;
        cin>>s;
        if (n*(n+1)/2-1>k)
        {
            cout<<"Impossible"<<endl;
        }
        else
        {
            qaq=n;
            kkkk=k;
            d=0;
            qwq();
            for (int i=1;i<=d;i++)
            {
                a[i]=b[i];
            }
            zaz=a[1];
            ovo=d;
            if (d!=1)jd();
            for (int i=1;i<=ovo;i++)
            {
                for(int j=1;i<=a[i];j++)
                {
                    cout<<0;
                }
                if (i==ovo)
                {
                    break;
                }
                cout<<1;
            }
            cout<<endl;
        }  
    }
}

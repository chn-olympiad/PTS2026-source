#include<bits/stdc++.h>
using namespace std;
int c,t;
int main()
{
    cin>>c>>t;
    while(t--)
    {
        int n,k;
        int a[100010]={0};
        cin>>n>>k;
        for(int i=1;i<=n;i++)
        {
            cin>>a[i];
        }
        int tmp=0;
        for(int i=2;i<=n;i++)
        {
            tmp+=i;
        }
        k-=tmp;
        if(k<0)
        {
            cout<<"Impossible"<<'\n';
            return 0;
        }
        else if(k==0)
        {
            for(int i=1;i<=n;i++)
            {
                cout<<a[i];
            }cout<<'\n';
        }
        else if(k>0)
        {
            int sum=n-1;
            int cmp=n;
            while(k>=sum)
            {
                k-=sum;
                cmp++;
                a[cmp]=0;
            }
            if(k==0)
            {
                for(int i=1;i<=cmp;i++)
                {
                    cout<<a[i];
                }cout<<'\n';
                return 0;
            }
            cmp++;
            a[cmp]=1;
            int x=1;
            while(k>0)
            {
                k-=x;
                if(k<0)
                {
                    k+=x;
                    x=1;
                    cmp++;
                    a[cmp]=1;
                }
                else if(k==0)
                {
                    cmp++;
                    a[cmp]=0;
                    break;
                }
                else if(k>0)
                {
                    x++;
                    cmp++;
                    a[cmp]=0;
                }
            }
            for(int i=1;i<=cmp;i++)
            {
                cout<<a[cmp];
            }cout<<'\n';
        }
    }
    return 0;
}
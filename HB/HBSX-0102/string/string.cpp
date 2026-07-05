#include<bits/stdc++.h>
using namespace std;
int c,t;
int main()
{
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    cin>>c>>t;
    while(t--)
    {
        int n,k;
        string a;
        cin>>n>>k;
        cin>>a;
        int tmp=0;
        cout<<n<<'\n';
        for(int i=2;i<=n;i++)
        {
            tmp+=i;
        }
        k-=tmp;
        if(k<0)
        {
            cout<<"Impossible"<<'\n';
            continue;
        }
        else if(k==0)
        {
            for(int i=0;i<n;i++)
            {
                cout<<a[i];
            }cout<<'\n';
            continue;
        }
        else if(k>0)
        {
            int sum=n-1;
            int cmp=n-1;
            while(k>=sum)
            {
                k-=sum;
                cmp++;
                a[cmp]=0;
            }
            if(k==0)
            {
                for(int i=0;i<=cmp;i++)
                {
                    cout<<a[i];
                }cout<<'\n';
                continue;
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
                    continue;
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
            for(int i=0;i<=cmp;i++)
            {
                cout<<a[cmp];
            }cout<<'\n';
        }
    }
    return 0;
}
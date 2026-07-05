#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
ll c,t,n,k;
ll lmin,lmax;
ll a[220],b[220];
int main()
{
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    cin>>c>>t;
    while(t--)
    {
        cin>>n>>k;
        lmin=sqrt(2*k);
        if(lmin*(lmin-1)>=k) lmin--;
        if((lmin+1)*lmin<k) lmin++;
        if(n==1) lmax=2e9;
        else lmax=n*0.5+1+k*1.0/(n-1);
     //   cout<<lmin<<" "<<lmax<<endl;
        if(lmax<=n||lmin>lmax)
        {
            cout<<"Impossible"<<endl;
            continue;
        }
        lmin=max(lmin,n);
        for(int l=lmin;l<=lmax;l++)
        {
            bool flag=false;
            for(int u=0;u<(1<<l);u++)
            {
                ll cnt=0;
                /*ll anss=(n-1)*(2*l+2-n)/2;
            //    cout<<l<<" "<<anss<<endl;
                for(int i=n;i<=l;i++)
                {
                    for(int j=i-n+1;j<=i;j++)
                    {
                        if(a[i]<=((u>>(j-1))&1))
                    }
                }//*/
                for(int i=1;i<=l;i++)
                {
                    b[i]=((u>>(i-1))&1);
                }
                for(int i=1;i+n-1<=l;i++)
                {
                    for(int j=1;j<=n;j++)
                    {
                        if(a[j]>b[j+i-1]) break;
                        if(a[j]<b[j+i-1]) cnt+=l-i-n+2;
                    }
                }
                if(cnt==k)
                {
                    for(int i=1;i<=l;i++)
                    {
                        cout<<b[i];
                    }
                    cout<<endl;
                    flag=true;
                    break;
                }
            }
            if(flag==true) break;
        //    break;
        }
    //    cout<<endl;
    }
    return 0;
}

#include<bits/stdc++.h>
#define int long long
using namespace std;
const int maxn=5005,P=998244353,g=3,gi=332748118;
int rev[maxn],n,m,limit=1,l=0,a[maxn],b[maxn];
int qpow(int a,int b)
{
    int ans=1;
    while(b)
    {
        if(b&1)
            ans=ans*a%P;
        a=a*a%P;
        b>>=1;
    }
    return ans;
}
void ntt(int *a,int op)
{
    for(int i=0;i<limit;i++)
        if(i<rev[i])
            swap(a[i],a[rev[i]]);
    for(int mid=1;mid<limit;mid<<=1)
    {
        int wn=qpow(op==1?g:gi,(P-1)/(mid<<1));
        // cout<<wn<<"\n";
        for(int i=0;i<limit;i+=(mid<<1))
        {
            int w=1;
            for(int j=0;j<mid;j++,w=w*wn%P)
            {
                int x=a[i+j],y=a[i+j+mid]*w%P;
                a[i+j]=(x+y)%P;
                a[i+j+mid]=(x-y+P)%P;
            }
        }
    }
}
signed main()
{
    cin>>n>>m;
    while(limit<=n+m)
    {
        limit<<=1;
        l++;
    }
    for(int i=0;i<limit;i++)
        rev[i]=(rev[i>>1]>>1)|((i&1)<<(l-1));
    for(int i=0;i<=n;i++)
        cin>>a[i];
    for(int i=0;i<=m;i++)
        cin>>b[i];
    ntt(a,1);
    ntt(b,1);
    int inv=qpow(limit,P-2);
 
    for(int i=0;i<limit;i++)
    {
        cout<<a[i]<<" ";
    }
    cout<<"\n";
    for(int i=0;i<limit;i++)
        a[i]=a[i]*qpow(b[i],P-2)%P%P;
        for(int i=0;i<limit;i++)
    {
        cout<<a[i]<<" ";
    }
    cout<<"\n";
    ntt(a,-1);
    
    for(int i=0;i<=n+m;i++)
      {  cout<<a[i]<<" ";
      a[i]=a[i]*inv%P;
      }
      cout<<"\n";
    // ntt(a,1);
    // for(int i=0;i<limit;i++)
    //     cout<<a[i]<<" ";
}
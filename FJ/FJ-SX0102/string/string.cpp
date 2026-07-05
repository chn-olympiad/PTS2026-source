#include<bits/stdc++.h>
#define ll long long
using namespace std;
int n,k,l;
string st;
int main()
{
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);
    int c,t;
    cin>>c>>t;
    while(t)
    {
        t--;
        cin>>n>>k;
        cin>>st;
        if(4<=c&&c<=9)
          k-=n*(n+1)/2-1;
        if(k<0)
        {
            cout<<"Impossible\n";
            continue;
        }
        if(4<=c&&c<=6)
        {
           for(int i=0;i<n;i++)
             if((k-(i*(i+1)/2))%(n-1)==0)
             {
               cout<<st;k-=(i*(i+1)/2);
               for(int j=1;j*(n-1)<=k;j++)
                 cout<<0;
               cout<<1;
               for(int j=1;j<=i;j++)
                 cout<<0;
               k=0;
               cout<<'\n';
               break;
             }
          if(k!=0)
            cout<<"Impossible\n";
        }
        if(7<=c&&c<=9)
        {
          l=-1;
          for(int i=0;(2*n+i-1)*i/2<=k;i++)
            if((k-(2*n+i-1)*i/2)%(n-1)==0)
              l=i;
          if(l==-1)
            cout<<"Impossible\n";
          else
          {
              k-=(2*n+l-1)*l/2;
              for(int j=1;j*(n-1)<=k;j++)
                cout<<1;
              cout<<st;
              for(int j=1;j<=l;j++)
                cout<<0;
              cout<<'\n';
          }
        }
    }
    return 0;
}

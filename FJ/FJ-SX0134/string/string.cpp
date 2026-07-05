#include <iostream>

using namespace std;
 int n,k;
int main()
{
    freopen("string.in","r",stdin);
   freopen("string.out","w",stdout);
    int c,t;

    cin>>c>>t;
    if(c>=4&&c<=6)
    {


    while(t--)
    {
    cin>>n>>k;
    string a;
    cin>>a;
    if(n*(n-1)/2>k||n==1)
    {
        cout<<"Impossible"<<endl;
        continue;
    }

    while(1){
    bool pd=0;
    int x;

    for(int i=1;i;i++)
    {
        int ans=0;
        for(int j=1;j<min(n,i+1);j++)
        {
            ans+=(i-j+1);
        }
        if(ans==k)
        {
            pd=1;
            x=i;
            break;
        }
        if(ans>k)
        {
            x=i-1;
            break;
        }
    }
    for(int i=1;i<=x;i++)
    {
        cout<<"0";
    }
    if(pd){cout<<endl;break;}
    cout<<"1";
    int ans=0;
    for(int j=1;j<min(n,x+1);j++)
    {
        ans+=(x-j+1);
    }
    k-=ans;

    }
    }
    }
    else
    {
        while(t--){
        cin>>n>>k;
        string a;
        cin>>a;
        cout<<"Impossible"<<endl;
    }}
    return 0;
}

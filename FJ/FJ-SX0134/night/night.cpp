#include <iostream>

using namespace std;
int n,m;
int a[1000];
int b[1000];
int main()
{
    int t;
    //freopen("night.in","r",stdin);
    //freopen("night.out","w",stdout);
    //freopen("night.in","r",stdin);
    //freopen("night.out","w",stdout);
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    cin>>t;
    while(t--){
    cin>>n>>m;
    for(int i=1;i<=n;i++)
    {
        cin>>a[i];
    }
    for(int i=1;i<=m;i++)
    {
        cin>>b[i];
    }
    if(n==m)
    {
        int pd=1;
        for(int i=1;i<=m;i++)
        {
            if(a[i]!=b[i])
            {
                pd=0;break;
            }
        }
        if(pd)
        {
            cout<<"Yes"<<endl<<endl;
        }
        else{
            cout<<"No"<<endl;
        }
    }
    else
    {
        cout<<"No"<<endl;
    }
    }
    //--no,sir.
    //--why?
    //--because it can get 45 point.
    return 0;
}

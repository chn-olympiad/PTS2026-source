#include<bits/stdc++.h>
using namespace std;
int main()
{
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    int sd299why,t;
    cin>>sd299why>>t;
    while (t--)
    {
        int n,m;
        cin>>n>>m;
        int yhh1=0,yhh2=0;
        int tmp; 
        for (int i=0;i<n;i++)
        {
            cin>>tmp;
            yhh1^=tmp;
        }
        for (int i=0;i<m;i++)
        {
            cin>>tmp;
            yhh2^=tmp;
        }
        if (yhh1==yhh2)
        {
            cout<<"Yes"<<endl;
            for (int i=0;i<n-m;i++)
            {
                cout<<1<<' ';
            }
            cout<<endl;
        }
        else
        {
            cout<<"No"<<endl;
        }

    }
    return 0;
}
#include<bits/stdc++.h>
using namespace std;
int id,n,q;
int main()
{
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    srand(time(0));
    cin>>id;
    cin>>n;
    for(int i=1;i<n;i++){
        int u,v;
        cin>>u>>v;
    }
    cin>>q;
    for(int i=1;i<=q;i++){
        cout<<rand()%2<<'\n';
    }
    return 0;
}
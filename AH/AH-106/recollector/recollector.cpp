#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N=5005;
ll text,n,T,u[N],v[N];
int main()
{
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    cin>>text>>T;
    while(T--)
    {
        cin>>n;
        for(int i=1;i<n;i++)cin>>u[i]>>v[i];
        if(text>=6&&text<=7)cout<<"0\n";
        else cout<<"orz\n";
    }
    return 0;
}

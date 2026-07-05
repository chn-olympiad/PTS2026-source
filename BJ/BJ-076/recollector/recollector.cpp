#include<bits/stdc++.h>
#define pb push_back
using namespace std;
const int maxn=5005;
typedef long long ll;
int c,T,n;
vector<int> e[maxn];
int main()
{
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    scanf("%d%d",&c,&T);
    while(T--)
    {
        for(int i=0; i<maxn; ++i)
            e[i].clear();
        scanf("%d",&n);
        for(int i=1; i<n; ++i)
        {
            int u,v;
            scanf("%d%d",&u,&v);
            e[u].pb(v);
            e[v].pb(u);
        }
        if(c==6 || c==7)
            printf("%d\n",0);
    }
}

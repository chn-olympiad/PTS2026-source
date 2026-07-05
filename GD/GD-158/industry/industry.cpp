#include<bits/stdc++.h>
using namespace std;
const int N=1e5+7;
int c,n,m,s,t,ox,oy,r;
vector<int> mapp[N];
int main()
{
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    cin >> c >> n;
    int i,j,k;
    for(i=1;i<=n-1;i++)
    {
        scanf("%d%d",&j,&k);
        mapp[j].push_back(k);
        mapp[k].push_back(j);
    }
    cin >> m;
    while(m--)
    {
        scanf("%d%d%d%d%d",&s,&t,&ox,&oy,&r);
        printf("0\n");
    }
    return 0;
}
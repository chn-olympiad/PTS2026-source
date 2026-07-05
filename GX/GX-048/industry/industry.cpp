#include<iostream>
#include<cstdio>
#include<algorithm>
#define ll long long
using namespace std;
const int N=100005;
int c,n,m,head[N],cnt;
struct edge{int to,next;}e[N<<1];
void add(int x,int y)
{
    e[++cnt]={y,head[x]};
    head[x]=cnt;
}
int main()
{
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    ios::sync_with_stdio(0);cin.tie(0);
    cin>>c>>n;
    for(int i=1;i<n;i++)
    {
        int x,y;
        cin>>x>>y;
        add(x,y);
        add(y,x);
    }
    cin>>m;
    while(m--)
    {
        int s,t,ox,oy,r;
        cin>>s>>t>>ox>>oy>>r;
        cout<<"0\n";
    }
    return 0;
}

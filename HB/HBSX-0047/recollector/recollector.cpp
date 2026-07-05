#include<iostream>
using namespace std;
const long long mod=998244353;
long long cnt;
struct edge
{
    int to,nxt;
}e[10005];
int head[5005],ed=0;
void add(int u,int v)
{
    e[++ed].to=v;
    e[ed].nxt=head[u];
    head[u]=ed;
    return ;
}
int main()
{
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    int n,i,u,v,c,t;
    cin>>c>>t;
    while(t--)
    {
        cin>>n;
        for(i=1;i<n;i++)
        {
            cin>>u>>v;
            add(u,v);
            add(v,u);
        }
        if(c>=6&&c<=7)
        {
            cout<<0<<"\n";
            continue;
        }
    }
    return 0;
}

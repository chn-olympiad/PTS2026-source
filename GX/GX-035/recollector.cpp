
#include<bits/stdc++.h>
using namespace std;
long long ITF=-99999999999;
long long c,t;
long long n;
long long head[5000005],pre[500005],tot,deepmax[500005];
struct rode
{
    int v;
    int next;
};
rode a[5000005];
void dfs(int x)
{
    int i;
    if(head[x]==0)
    {
        deepmax[x]=0;
        return;
    }
    for(i=head[x];i;i=a[i].next)
    {
        dfs(a[i].v);
        deepmax[x]=max(deepmax[x],deepmax[a[i].v]);
    }
}
void add(int u,int v)
{
    tot++;
    a[tot].next=head[u];
    head[u]=tot;
    a[tot].v=v;
}
int main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
    cin>>c>>t;
    while(t--)
    {
        cin>>n;
        memset(deepmax,ITF,n+1);
        int i;
        for(i=0;i<=n;i++)
        {
            int u,v;
            cin>>u>>v;
            pre[v]=u;
            add(u,v);
        }
        dfs(1);
        cout<<endl;
        for(i=1;i<=n;i++)
        {
            cout<<i<<" "<<deepmax[i]<<endl;
        }
        cout<<endl;
    }
    return 0;
}

#include <bits/stdc++.h>
using namespace std;
const int N=250005;
int C,T;
int n,m;
int a[N];
int d[N],cnt,s,la,flag;
struct node
{
    int num,next,last;
}b[N];
bool judge()
{
    int l=s;
    for(int i=1;i<=n;i++)
        if(a[i]!=b[l].num)return 0;
        else l=b[l].next;
    return 1;
}
void dfs(int ti)
{
    if(ti==n-m)
    {
        if(judge())
        {
            cout<<"Yes\n";
            int l=s;
            while(l)
            {
                cout<<b[l].num<<' ';
                l=b[l].next;
            }
            cout<<'\n';
            flag=1;
            return;
        }
        return;
    }

    d[ti]=1;
    int l1=b[s].num,la1=b[b[s].next].last;
    b[b[s].next].last=0;
    s=b[s].next;
    int l2=b[s].num,la2=b[b[s].next].last;
    b[b[s].next].last=0;
    s=b[s].next;

    b[la].next=++cnt;
    b[cnt].num=l1^l2;
    b[cnt].last=la;
    la=cnt;
    dfs(ti+1);
    b[s].last=la2;
    s=la2;
    b[s].last=la1;
    s=la1;
    b[b[la].last].next=0;
    la=b[la].last;

    d[ti]=2;
    int r1=b[s].num,ne1=b[b[la].last].next;
    b[b[la].next].last=0;
    la=b[la].next;
    int r2=b[s].num,ne2=b[b[s].next].last;
    b[b[la].next].last=0;
    la=b[la].next;

    b[la].next=++cnt;
    b[cnt].num=l1^l2;
    b[cnt].last=la;
    la=cnt;
    dfs(ti+1);
    b[la].last=la2;
    s=la2;
    b[la].last=la1;
    s=la1;
    b[b[la].last].next=0;
    la=b[la].last;
}
int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>C>>T;
    while(T--)
    {
        flag=0;
        cin>>n>>m;
        for(int i=1;i<=n;i++)cin>>a[i];
        s=1;
        for(int i=1;i<=m;i++)
        {
            int x;cin>>x;
            b[cnt].next=cnt+1;
            b[++cnt].num=x;
            b[cnt].last=cnt-1;
        }
        la=cnt;
        dfs(1);
        if(!flag)cout<<"No\n";
    }
}
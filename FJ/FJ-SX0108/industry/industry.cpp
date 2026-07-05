#include <bits/stdc++.h>
using namespace std;
const int N=100005;
struct nd
{
    int fa;
    int hson=0;
    int hgt;
    int hl;
    vector <int> son;
};
struct lne
{
    int ld;
    int lfa;
};
int c,n;
int lcnt=1;
array <nd,N> node;
array <lne,N> hln;
void dfs1(int last,int p,int now)
{
    node[p].fa=last;
    node[p].hgt=now;
    int mh=0;
    int mhp=0;
    for(auto i:node[p].son)
    {
        //printf("%d %d %d\n",p,i,int(node[i].son.size()));
        if(i==last) continue;
        if(node[i].son.size()>mh)
        {
            mh=node[i].son.size();
            mhp=i;
        }
        dfs1(p,i,now+1);
    }
    //printf("%d,%d\n",p,mhp);
    node[p].hson=mhp;
    return ;
}
void dfs2(int p)
{
    if(node[p].hson<=0)
        return ;
    //printf("%d %d\n",p,int(node[p].son.size()));
    for(auto i:node[p].son)
    {
        //printf("%d %d\n",p,i);
        if(i==node[p].fa||i==node[p].hson) continue;
        lcnt++;
        node[i].hl=lcnt;
        hln[lcnt].ld=0;
        hln[lcnt].lfa=i;
        dfs2(i);
    }
    node[node[p].hson].hl=node[p].hl;
    hln[node[p].hl].ld++;
    dfs2(node[p].hson);
    return ;
}
int f(int x,int y)
{
    if(node[x].hl==node[y].hl) return max(node[x].hgt,node[y].hgt)-min(node[x].hgt,node[y].hgt)+1;
    if(node[hln[node[x].hl].lfa].hgt>=node[hln[node[y].hl].lfa].hgt)
        //printf("%d -> %d, %d\n",x,node[hln[node[x].hl].lfa].fa,node[x].hgt-node[hln[node[x].hl].lfa].hgt+1);
        return node[x].hgt-node[hln[node[x].hl].lfa].hgt+1+f(node[hln[node[x].hl].lfa].fa,y);
    else
        //printf("%d -> %d, %d\n",y,node[hln[node[y].hl].lfa].fa,node[y].hgt-node[hln[node[y].hl].lfa].hgt+1);
        return node[y].hgt-node[hln[node[y].hl].lfa].hgt+1+f(node[hln[node[y].hl].lfa].fa,x);
}
int main()
{
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    scanf("%d%d",&c,&n);
    for(int i=1;i<n;i++)
    {
        int x,y;
        scanf("%d%d",&x,&y);
        node[x].son.emplace_back(y);
        node[y].son.emplace_back(x);
    }
    dfs1(0,1,1);
    hln[1].ld=0;
    hln[1].lfa=1;
    node[1].hl=1;
    dfs2(1);
    //for(int i=1;i<=n;i++) printf("%d ",node[i].hl);
    //printf("\n");
    int m;
    scanf("%d",&m);
    while(m--)
    {
        int s,t,ox,oy,r;
        scanf("%d%d%d%d%d",&s,&t,&ox,&oy,&r);
        if(r>5) printf("shao yv niu bi");
        if((ox^oy)==1)
            printf("1\n");
        else if((ox|oy)==0)
        {
            if(s==t) printf("1\n");
            else printf("0\n");
        }
        else printf("%d\n",f(s,t));
    }
    return 0;
}
#include"perm.h"
int C,fa[30000],pos[30000],crit_num,posl,posr;
void init(int c,int t)
{
    C=c;
    return;
}
int find(int x){return x==fa[x]?x:fa[x]=find(fa[x]);}
std::vector<int>perm(int n)
{
    int cl=0,cr=n-1,res,ret,flag=-1;
    std::vector<int>ans(n);
    for(int i=0;i<n;i++)fa[i]=i;
    while(cl<cr)
    {
        int mid=cl+cr>>1;
        if(query(cl,mid))cr=mid;
        else cl=mid+1;
    }
    crit_num=1;
    pos[0]=posl=posr=cl;
    while(crit_num<n)
    {
        if(C==9||C==10)goto rrr;
        if(!~flag)
        {
            if((res=query(0,posr))>crit_num)goto lll;
            else
            {
                res=query(posl,n-1);
                goto rrr;
            }
        }
        if(res>crit_num)
        {
            if(!flag)goto lll;
            else goto rrr;
        }
        else
        {
            if(!flag)
            {
                res=query(posl,n-1);
                goto rrr;
            }
            else
            {
                res=query(0,posr);
                goto lll;
            }
        }
        lll:flag=0;
        while((ret=query(--posl,posr))<=crit_num);
        pos[crit_num]=posl;
        for(int i=crit_num+1;i<ret;i++)pos[i]=posl+1;
        crit_num=ret;
        continue;
        rrr:flag=1;
        while((ret=query(posl,++posr))<=crit_num);
        pos[crit_num]=posr;
        for(int i=crit_num+1;i<ret;i++)pos[i]=posl+1;
        crit_num=ret;
    }
    for(int i=0;i<n;i++)
    {
        ans[find(pos[i])]=i;
        fa[find(pos[i])]=find(pos[i])+1;
    }
    return ans;
}
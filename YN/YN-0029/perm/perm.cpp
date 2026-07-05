#include <bits/stdc++.h>
#include "perm.h"
//rp++;
int c,t;
bool is[30005][30005]={0};

void init(int c,int t)
{
    ::c=c,::t=t;
    return;
}

int zc(int l,int r,int tar)
{
    if(l==r)
    {
        return l;
    }
    else
    {
        if(query(l,r/2)==tar)
        {
            zc(l,r/2,tar);
        }
        else
        {
            zc(r/2+1,r,tar);
        }
    }

}

void tag(int l,int r,int ai)
{
    for(int i=l;i<=r;i++)
    {
        ::is[i][ai]=1;
    }
}

std::vector<int> perm(int n) 
{
    std::vector<int> p(n);
    bool w=0;
    int temp=-1,vis[30005];
    for(int i=0;i<n;i++)
    {
        p[i]=-1,vis[i]=-1;
    }
    // if(c==9||c==10)
    // {

    //     return p;
    // }
    p[n-1]=query(0,n-2),p[0]=query(1,n-1);
    vis[p[0]]=p[0],vis[p[n-1]]=p[n-1];
    for(int i=0;i<n;i++)
    {
        is[i][p[0]]=1,is[i][p[n-1]]=1;
    }
    is[0][p[0]]=0,is[n-1][p[n-1]]=0;
    temp=query(0,(n/2)-1);
    for(int i=temp;i>=0;i--)
    {
        for(int j=n/2;j<n;j++)
        {
            is[i][temp]=1;
        }
    }
    temp=query(n/2,n-1);
    for(int i=temp;i>=0;i--)
    {
        for(int j=0;j<n/2;j++)
        {
            is[i][temp]=1;
        }
    }
    if(vis[0]==-1)
    {
        temp=zc(0,n-1,0);
        p[temp]=0;
        // for(int i=0;i<n;i++)
        // {
        //     is[i][0]=1,is[i][0]=1;
        // }
        // is[temp][0]=0;
        vis[0]=temp;
    }
    // for(int i=0;i<n;i++)
    // {
    //     if(vis[i])
    //     {
    //         continue;
    //     }
    // }
    temp=-1;
    if(vis[1]==-1)
    {
        for(int i=vis[0];i>=0;i--)
        {
            int y=query(i,vis[0]);
            if(y==2)
            {
                vis[1]=i;
                break;
            }
            else if(y>2)
            {
                vis[1]=i;
                temp+=(y-1);
                break;
            }
        }
        if(vis[1]==-1)
        {
            for(int i=vis[0]+1;i<n;i++)
            {
                int y=query(vis[0],i);
                if(y==2)
                {
                    vis[1]=i;
                    break;
                }
                else if(y>2)
                {
                    vis[1]=i;
                    temp+=(y-1);
                    break;
                }
            }
        }
        p[vis[1]]=1;
        // for(int i=0;i<n;i++)
        // {
        //     if(i==vis[1])
        //     {
        //         continue;
        //     }
        //     //is[i][1]=1;
        // }
    }
    int ll=std::min(vis[0],vis[1]),rr=std::max(vis[0],vis[1]),wh=2;
    if(temp!=-1)
    {
        for(int i=ll;i<=rr;i++)
        {
            tag(ll,rr,i);
        }
        temp=-1;
    }
    while(ll>0&&rr<n-1&&wh<n)
    {
        if(temp!=-1)
        {
            for(int i=wh;i<=wh+temp;i++)
            {
                tag(ll,rr,i);
            }
            wh+=temp;
            temp=-1;
        }
        if(vis[wh]!=-1)
        {
            wh++;
            continue;
        }
        for(int i=ll;i>=0;i--)
        {
            int y=query(i,vis[rr]);
            if(y==wh+1)
            {
                vis[wh]=i;
                break;
            }
            else if(y>wh+1)
            {
                vis[wh]=i;
                temp+=(y-1);
                break;
            }
        }
        if(vis[wh]==-1)
        {
            for(int i=rr;i<n;i++)
            {
                int y=query(vis[ll],i);
                if(y==wh+1)
                {
                    vis[wh]=i;
                    break;
                }
                else if(y>wh+1)
                {
                    vis[wh]=i;
                    temp+=(y-1);
                    break;
                }
            }
        }
        p[vis[wh]]=wh;
        ll=std::min(vis[wh],ll),rr=std::max(vis[wh],rr);
        wh++;
    }
    for(int i=0;i<n;i++)
    {
        if(p[i]!=-1)
        {
            continue;
        }
        for(int j=2;j<n;j++)
        {
            if(vis[j]!=-1&&p[i]==-1)
            {
                p[i]=j;
            }
            if(vis[j]==-1&&!is[i][j])
            {
                p[i]=j;
                vis[j]==i;
            }
        }
    }
    return p;
}
#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
const int MAXN=3e4+10;
vector <int> a;
int vis[MAXN];
void init(int c, int t)
{
    return;
}

vector<int> perm(int n)
{
    a.clear();
    for(int i=0;i<=n;i++) vis[i]=-1;
    for(int i=1;i<=n;i++)
    {
        a.push_back(n);
    }
    //init
    a[0]=query(1,n-1);vis[a[0]]=0;
    a[n-1]=query(0,n-2);vis[a[n-1]]=n-1;

    if(a[0]>a[n-1])
    {
        int minn=a[0];
        int i;
        for(i=1;i<=n-2;i++)
        {
            if(i==n-2) continue;
            int x=query(i+1,n-1);
            if(x!=minn)
            {
                minn=x;
                a[i]=x;
                vis[x]=i;
            }
            if(x==0) break;
        }
        minn=a[n-1];
        for(int j=n-2;j>i+1;j--)//pay attention:the last do not fill
        {
            int x=query(0,j-1);
            if(x!=minn)
            {
                minn=x;
                a[j]=x;
                vis[x]=j;
            }
        }
        int L=vis[0],R=vis[1];
        if(L>R) swap(L,R);
        if(R-L>1 && vis[0]!=-1 && vis[1]!=-1)
        {
            int x=query(L,R);
            x--;
            for(int j=L+1;j<=R-1;j++)
            {
                if(x>1)
                {
                    a[j]=x;
                    vis[x]=i;
                    x--;
                }
            }
        }
        int cnt=n-1;
        for(int j=1;j<i;j++)
        {
            if(a[j]==n)
            {
                while(vis[cnt]!=-1) cnt--;
                a[j]=cnt;
                vis[cnt]=1;
            }
        }
        cnt=n-1;
        for(int j=n-2;j>i;j--)
        {
            if(a[j]==n)
            {
                while(vis[cnt]!=-1) cnt--;
                a[j]=cnt;
                vis[cnt]=1;
            }
        }
    }
    else
    {
        int minn=a[n-1];
        int i;
        for(i=n-2;i>=1;i--)
        {
            if(i==1) continue;
            int x=query(0,i-1);
            if(x!=minn)
            {
                minn=x;
                a[i]=x;
                vis[x]=i;
            }
            if(x==0) break;
        }
        minn=a[0];
        for(int j=1;j<i-1;j++)//pay attention:the last do not fill
        {
            int x=query(j+1,n-1);
            if(x!=minn)
            {
                minn=x;
                a[j]=x;
                vis[x]=j;
            }
        }
        int L=vis[0],R=vis[1];
        if(L>R) swap(L,R);
        if(R-L>1 && vis[0]!=-1 && vis[1]!=-1)
        {
            int x=query(L,R);
            x--;
            for(int j=L+1;j<=R-1;j++)
            {
                if(x>1)
                {
                    a[j]=x;
                    vis[x]=i;
                    x--;
                }
            }
        }
        int cnt=n-1;
        for(int j=n-2;j>i;j--)
        {
            if(a[j]==n)
            {
                while(vis[cnt]!=-1) cnt--;
                a[j]=cnt;
                vis[cnt]=1;
            }
        }
        cnt=n-1;
        for(int j=1;j<i;j++)
        {
            if(a[j]==n)
            {
                while(vis[cnt]!=-1) cnt--;
                a[j]=cnt;
                vis[cnt]=1;
            }
        }
        
    }
    // if(a[0]>a[n-1])
    // {
    //     int cnt=n-1,minn=a[0];
    //     int i;
    //     for(i=1;i<=n-2;i++)
    //     {
    //         int x=query(i+1,n-1);
    //         if(x==minn)
    //         {
    //             while(vis[cnt]) cnt--;
    //             a[i]=cnt;
    //             vis[cnt]=1;
    //         }
    //         else
    //         {
    //             minn=x;
    //             a[i]=x;
    //             vis[x]=1;
    //         }
    //         if(x==0) break;
    //     }
    //     cnt=n-1,minn=a[n-1];
    //     for(int j=n-2;j>i;j--)
    //     {
    //         int x=query(0,j-1);
    //         if(x==minn)
    //         {
    //             while(vis[cnt]) cnt--;
    //             a[j]=cnt;
    //             vis[cnt]=1;
    //         }
    //         else
    //         {
    //             minn=x;
    //             a[j]=x;
    //             vis[x]=1;
    //         }
    //     }
    // }
    // else
    // {
    //     int cnt=n-1,minn=a[n-1];
    //     int i;
    //     for(i=n-2;i>=1;i--)
    //     {
    //         int x=query(0,i-1);
    //         if(x==minn)
    //         {
    //             while(vis[cnt]) cnt--;
    //             a[i]=cnt;
    //             vis[cnt]=1;
    //         }
    //         else
    //         {
    //             minn=x;
    //             a[i]=x;
    //             vis[x]=1;
    //         }
    //         if(x==0) break;
    //     }
    //     cnt=n-1,minn=a[0];
    //     for(int j=1;j<i;j++)
    //     {
    //         int x=query(j+1,n-1);
    //         if(x==minn)
    //         {
    //             while(vis[cnt]) cnt--;
    //             a[j]=cnt;
    //             vis[cnt]=1;
    //         }
    //         else
    //         {
    //             minn=x;
    //             a[j]=x;
    //             vis[x]=1;
    //         }
    //     }
    // }

    // cerr<<"debug#45:";
    // for(auto v:a)
    // {
    //     cerr<<v<<" ";
    // }
    // cerr<<"\n\n\n";
    return a;
}

/*
zz blesses lzx
tasty porridge
g++ grader.cpp perm.cpp -o perm -std=gnu++14 -O2 -static


Last Journey Of this Season,
Bye.
*/
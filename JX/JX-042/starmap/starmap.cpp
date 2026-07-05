#include<bits/stdc++.h>
#include "starmap.h"
using namespace std;
mt19937 rd(random_device{}());
const int mn=505;
bool is3;
void init(int c, int t) {
    if(c>=5)is3=1;
    return;
}
int k;
bool ise[mn][mn];
int seq[mn*mn][mn],tp;
int cur[mn],cut;
bool chk()
{
    int sy=0;
    for(int i=1;i<=k;i++)
    {
        for(int j=i+1;j<=k;j++)
        {
            if(ise[cur[i]][cur[j]])--sy;
            else ++sy;
        }
    }
    return sy>0;
}
bool antichk()
{
    int sy=0;
    for(int i=1;i<=k;i++)
    {
        for(int j=i+1;j<=k;j++)
        {
            if(ise[cur[i]][cur[j]])--sy;
            else ++sy;
        }
    }
    return sy<0;
}
int ps[262145],pst;
void starmap(int n, int m, int K, int p, std::vector<int> u,std::vector<int> v) {
    for(int i=1;i<=n;i++)
    {
        for(int j=1;j<=n;j++)
        {
        ise[i][j]=0;
        }
    }
    for(int i=0;i<m;i++)
    {
        ise[u[i]][v[i]]=ise[v[i]][u[i]]=1;
    }
    k=K;
    // for(int i=1;i<=n;i++)
    // {
    //     for(int j=1;j<=n;j++)
    //     {
    //         printf("%d ",ise[i][j]);
    //     }
    //     puts("");
    // }
    if(!is3)
    {
        pst=0;
        tp=0;
        for(int i=0;i<(1<<n);i++)
        {
            if(k==__builtin_popcount(i))ps[++pst]=i;
        }
        // while(1)
        // {
        //     bool ist=0;
        //     for(int i=1;i<=pst;i++)
        //     {
        //         cut=0;
        //         for(int j=0;j<n;j++)
        //         {
        //             if(ps[i]&(1<<j))
        //             {
        //                 cur[++cut]=j+1;
        //             }
        //         }
        //         if(chk()^(rd()%100<14))
        //         {
        //             ist=1;
        //             ++tp;
        //             for(int j=1;j<=k;j++)
        //             {
        //                 seq[tp][j]=cur[j];
        //             }
        //             for(int i=1;i<=k;i++)
        //             {
        //                 for(int j=1;j<=k;j++)
        //                 {
        //                     if(i==j)continue;
        //                     ise[cur[i]][cur[j]]^=1;
        //                 }
        //             }
        //             break;
        //         }
        //     }
        //     if(rd()%100>98)break;
        // }
        while(1)
        {
            bool ist=0;
            for(int i=1;i<=pst;i++)
            {
                cut=0;
                for(int j=0;j<n;j++)
                {
                    if(ps[i]&(1<<j))
                    {
                        cur[++cut]=j+1;
                    }
                }
                if(chk())
                {
                    ist=1;
                    ++tp;
                    for(int j=1;j<=k;j++)
                    {
                        seq[tp][j]=cur[j];
                    }
                    for(int i=1;i<=k;i++)
                    {
                        for(int j=1;j<=k;j++)
                        {
                            if(i==j)continue;
                            ise[cur[i]][cur[j]]^=1;
                        }
                    }
                    break;
                }
            }
            if(!ist)break;
        }
        // for(int i=1;i<=n;i++)
        // {
        //     for(int j=1;j<=n;j++)
        //     {
        //         printf("%d ",ise[i][j]);
        //     }
        //     puts("");
        // }
        int ans=0;
        for(int i=1;i<=n;i++)
        {
            for(int j=i;j<=n;j++)
            {
                ans=ans+ise[i][j];
            }
        }
        report(ans);
        vector<int>tmp;
        // for(int i=1;i<=tp;i++)
        // {
        //     for(int j=1;j<=k;j++)
        //     {
        //         printf("%d ",seq[i][j]);
        //     }
        //     puts("");
        // }
        for(int i=1;i<=tp;i++)
        {
            tmp.clear();
            for(int j=1;j<=k;j++)
            {
                tmp.push_back(seq[i][j]);
            }
            invert(tmp);
        }
    }
    else
    {
        pst=0;
        tp=0;
        while(1)
        {
            if(tp%100==0)printf("%d\n",tp);
            bool ist=0;
            for(int i=1;i<=n-2;i++)
            {
                cur[1]=i;
                for(int j=i+1;j<=n-1;j++)
                {
                    cur[2]=j;
                    for(int k=j+1;k<=n;k++)
                    {
                        cur[3]=k;
                        if(chk())
                        {
                            ist=1;
                            ++tp;
                            for(int j=1;j<=3;j++)
                            {
                                seq[tp][j]=cur[j];
                            }
                            for(int i=1;i<=3;i++)
                            {
                                for(int j=1;j<=3;j++)
                                {
                                    if(i==j)continue;
                                    ise[cur[i]][cur[j]]^=1;
                                }
                            }
                            break;
                        }
                    }
                    if(ist)break;
                }
                if(ist)break;
            }
            if(!ist)break;
        }
        printf("done");
        int ans=0;
        for(int i=1;i<=n;i++)
        {
            for(int j=i;j<=n;j++)
            {
                ans=ans+ise[i][j];
            }
        }
        report(ans);
        vector<int>tmp;
        for(int i=1;i<=tp;i++)
        {
            tmp.clear();
            for(int j=1;j<=k;j++)
            {
                tmp.push_back(seq[i][j]);
            }
            invert(tmp);
        }
    }
}

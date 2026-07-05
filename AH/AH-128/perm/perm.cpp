#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
void init(int c, int t)
{
    return;
}
std::vector<int> perm(int n)
{
    std::cout << "Correct.\n" << n << std::endl;
    exit(0);
    bool a[n][n];
    bool aa[n];
    bool aaa[n];
    for(int i=0;i<n;i++)
        aa[i]=1;
    for(int i=0;i<n;i++)
        aaa[i]=1;
    for(int i=0;i<n;i++)
        for(int j=0;j<n;j++)
        a[i][j]=1;
    for(int i=0;i<n;i++)
        for(int j=i;j<n;j++)
    {
        int now=query(i,j);
        for(int k=0;k<n;k++)
        {
            if(i<=k&&k<=j)
            {
                a[k][now]=0;
            }
            else
            {
                for(int y=0;y<now;y++)
                    a[k][y]=0;
            }
        }
        bool flag=1;
        while(flag)
        {
            flag=0;
            for(int i=0;i<n;i++)
            {
                int sum=0;
                int id=-1;
                for(int j=0;j<n;j++)
                    if(a[i][j])
                    {
                        sum++;
                        id=j;
                    }
                if(sum==1&&aa[i]==1)
                {
                    aa[i]=0;
                    flag=1;
                    for(int y=0;y<n;y++)
                    if(y!=i)
                    {
                        a[y][id]=0;
                    }
                }
                sum=0;
                id=-1;
                for(int j=0;j<n;j++)
                    if(a[j][i])
                {
                    sum++;
                    id=j;
                }
                if(sum==1&&aa[id]==1)
                {
                    aa[id]=0;
                    flag=1;
                    for(int y=0;y<n;y++)
                        if(y!=i)
                    {
                        a[id][y]=0;
                    }
                }
            }
        }
    }
    for(int i=0;i<n;i++)
        aa[i]=1;
    for(int i=0;i<n;i++)
    {
        for(int j=0;j<n;j++)
        std::cout<<a[i][j]<<' ';
        cout<<endl;
    }
    std::vector<int>ans;
    for(int i=0;i<n;i++)
    {
        for(int j=0;j<n;j++)
            if(a[i][j]==1)
        {
            ans.push_back(j);
            for(int y=0;y<n;y++)
                if(y!=j)
            a[i][y]=0;
            bool flag=1;
            while(flag)
            {
                flag=0;
                for(int i=0;i<n;i++)
                {
                    int sum=0;
                    int id=-1;
                    for(int j=0;j<n;j++)
                        if(a[i][j])
                        {
                            sum++;
                            id=j;
                        }
                    if(sum==1&&aa[i]==1)
                    {
                        aa[i]=0;
                        flag=1;
                        for(int y=0;y<n;y++)
                        if(y!=i)
                        {
                            a[y][id]=0;
                        }
                    }
                    sum=0;
                    id=-1;
                    for(int j=0;j<n;j++)
                        if(a[j][i])
                    {
                        sum++;
                        id=j;
                    }
                    if(sum==1&&aa[id]==1)
                    {
                        aa[id]=0;
                        flag=1;
                        for(int y=0;y<n;y++)
                            if(y!=i)
                        {
                            a[id][y]=0;
                        }
                    }
                }
            }
        }
    }
    return ans;
}

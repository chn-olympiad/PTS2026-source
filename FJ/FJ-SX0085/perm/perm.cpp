#include <bits/stdc++.h>
#include "perm.h"
using namespace std;
int test;
int a[21][21];
void init(int c, int t)
{
    test=c;
    return ;
}
int queryerer(int l,int r,int n,vector<int> vec)
{
    int t[21]={0};
    for(int i=l;i<=r;i++) t[vec[i]]=1;
    for(int i=0;i<=n-1;i++)
    {
        if(t[i] == 0) return i;
    }
}
bool check(int n,vector<int> vec)
{
    for(int l=0;l<=n-1;l++)
    {
        for(int r=l+1;r<=n-1;r++)
        {
            int num=queryerer(l,r,n,vec);
            if(num != a[l][r]) return false;
        }
    }
    return true;
}
std::vector<int> perm(int n)
{
    std::vector<int> vec;
    vec.resize(n);
    if(n <= 10)
    {
        for(int l=0;l<=n-1;l++)
        {
            for(int r=l+1;r<=n-1;r++)
            {
                a[l][r]=query(l,r);
            }
        }
        for(int i=0;i<=n-1;i++) vec[i]=i;
        if(check(n,vec)) return vec;
        while(next_permutation(vec.begin(),vec.end()))
        {
            if(check(n,vec)) return vec;
        }
    }
    if(test == 11||test == 12)
    {
        int l=0,r=n-1,mid,num=0;
        while(l <= r)
        {
            mid=(l+r)/2;
            if(query(0,mid) == 0) l = mid+1;
            else r = mid-1;
        }
        int k=l;
        vec[k]=0;
        l=k-1,r=k+1,num=1;
        while(num < n)
        {
            if(query(l+1,std::min(r,n-1)) == num)
            {
                vec[l]=num;
                l--;
            }
            else if(query(std::max(l,0),r-1) == num)
            {
                vec[r]=num;
                r++;
            }
            num++;
        }
        return vec;
    }
}

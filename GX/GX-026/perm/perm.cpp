#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
int Ac,At;
void init(int c,int t)
{
    Ac=c;At=t;
    return;
}
vector<int> perm(int n)
{
    vector<int>ans;
    int start=query(1,n-1);
    if(start==0)
    {
        for(int i=0;i<=n-1;i++)
            ans.push_back(i);
    }
    else
    {
        int last=query(0,n-2);
        if(last==0)
        {
            for(int i=n-1;i>=0;i--)
                ans.push_back(i);
        }
        else
        {
            int l=0,r=n-1;
            while(l<r)
            {
                int mid=(l+r)>>1;
                int mex=query(0,mid);
                if(mex!=0) r=mid;
                else l=mid+1;
            }
            for(int i=l;i;i--) ans.push_back(i);
            ans.push_back(0);
            for(int i=l+1;i<n;i++) ans.push_back(i);
        }
    }
    return ans;
}

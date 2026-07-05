#include <bits/stdc++.h>
#include "perm.h"
using namespace std;
int C,T;
void init(int c,int t)
{
    C=c,T=t;
    return;
}
int a[30004];

bool bk[30003];
std::vector<int> perm(int n)
{
    memset(bk,0,sizeof(bk));
    memset(a,0,sizeof(a));
    vector<int> v;
    int k;
    if (C==11||C==12)
    {
          int idx=0;
          while(a[idx]==0&&idx<n)
          {
              int q=query(min(idx+1,n-1),n-1);
              a[idx]=q;
              if(q==0)
              {
                  k=idx;
                  break;
              }
              idx++;
          }
          idx=n-1;
          while(idx>k&&a[idx]==0)
          {
              a[idx]=query(0,idx-1);
              idx--;
          }
          for(int i=0;i<n;i++)
          {
              v.push_back(a[i]);
          }
    }
    if(C==9||C==10)
    {
        a[0]=0,bk[0]=1;
        int max=1,idx=0;
        for(int i=1;i<n;i++)
        {
            int q=query(0,i);
            if(q!=max)
            {
                for(int j=idx+1;j<=i,max+j-idx<q;j++)
                {
                    a[j]=max+j-idx;
                    bk[max+j-idx]=1;
                }
                max=q;
                idx=i;
            }
        }
        v.push_back(0);
        for(int i=1;i<n;i++)
        {
            if(!a[i])
            {
                while(bk[idx])
                {
                    idx++;
                }
                a[i]=idx;
                bk[idx]=1;
            }
            v.push_back(a[i]);
        }
    }
    return v;

}

#include "starmap.h"
#include<bits/stdc++.h>
using namespace std;
int rd[555],cnt,ans;
void init(int c,int t)
{

}
void starmap(int n,int m,int k,int p,vector<int> u,vector<int> v)
{
    
    for(int i=1;i<=n;i++)
    {
        rd[i]=n-1;
    }
    for(int i=0;i<m;i++)
    {
        rd[u[i]]--;
        rd[v[i]]--;
    }
    cnt=0;
    for(int i=1;i<=n;i++)
    {
        if(rd[i]%2==1)
        {
            cnt++;
        }
    }
    if(k%2==0)
    {
        if(k%4==0)
        {
            if((n*(n-1)/2-m)%2==0)
            {
                report(n*(n-1)/2);
            }
            else
            {
                report(n*(n-1)/2-1);
            }
        }
        else
        {
            report(n*(n-1)/2);
        }
        return;
    }
    ans=n*(n-1)/2-cnt/2;
    if((n*(n-1)/2-cnt/2-m+222222)%2==1&&k*(k-1)/2%2==0)
    {
        if(cnt>0)
        {
            ans--;
        }
        else
        {
            ans-=3;
        }
    }
 //   report(cnt);
    report(ans);
}



// g++ grader.cpp starmap.cpp -o starmap -std=gnu++14 -O2 -static
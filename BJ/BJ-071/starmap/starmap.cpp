#include "starmap.h"

void init(int c, int t) {
    return;
}
void starmap(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v) {

    if(k==2)
    {
        int ans=n*(n-1)/2;
        report(ans);
        int a[550][550];
        for(int i=1;i<=500;i++)
        {
            for(int j=i+1;j<=500;j++)
            {
                a[i][j]=0;
            }
        }
        for(int i=1;i<=m;i++)
        {
            a[std::min(v[i],u[i])][std::max(v[i],u[i])]=true;
        }
        for(int i=1;i<=500;i++)
        {
            for(int j=i+1;j<=500;j++)
            {
                if(a[i][j]==0)
                {
                    invert(std::vector<int>{i,j});
                }
            }
        }
        return;
    }
    if((k*(k-1)/2)%2==0)
    {
        int ans=n*(n-1)/2;
        if(ans%2==0) report(ans);
        else report(ans-1);
        return;
    }
    else
    {
        int ttt=k*(k-1)/2;
        int ans=n*(n-1)/2;
        int cha=ans-m,ci=cha/ttt;
        report(m+ttt*ci);
        return;
    }
}

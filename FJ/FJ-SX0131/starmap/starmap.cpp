#include<bits/stdc++.h>
#include "starmap.h"
int C;
void init(int c,int t){
    C=c;
    return ;
}

void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v) 
{
   long long ans=m;
   std::vector<std::vector<int> >a;
   std::vector<int>b;
   for(int i=1;i<=m;i++){
       a[u[i]][v[i]]=a[v[i]][u[i]]=1;
   }
   while(p){
       for(int i=1;i<=n;i++){
       p--;
       int cnt=0;
       b[++cnt]=i;
        for(int j=1;j<=n;j++){
            if(j==i)continue;
            if(!a[i][j]){
                a[i][j]=a[j][i]=1;
                ans++;
                b[++cnt]=j;
                if(cnt==k)break;
        }
        for(int j=1;j<=k;j++){
            for(int l=1;l<=k;l++){
                if(j==l||j==i||l==i)continue;
                if(a[j][l]){
                    a[j][l]=0;
                    ans--;
                }
                else {
                    a[j][l]=1;
                    ans++;
                }
            }
        }
        if(!p)break;
        }
        }
   }
   
    report(ans);
    return ;
}
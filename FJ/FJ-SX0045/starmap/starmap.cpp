#include"starmap.h"
void init(int c,int t){return;}
void starmap(int n,int m,int k,int p,std::vector<int>u,std::vector<int>v){
    bool a[510][510],d[510];int ans=n*(n-1);
    for(int i=1;i<=n;d[i]=~n&1,i++)for(int j=i+1;j<=n;j++)a[i][j]=0;
    for(int i=0;i<m;i++)a[u[i]][v[i]]=1,d[u[i]]^=1,d[v[i]]^=1;
    if(k==2){report(ans/2);for(int i=1;i<=n;i++)for(int j=i+1;j<=n;j++)
            if(!a[i][j])invert({i,j});return;
    }std::vector<int>A;A.clear();for(int i=1;i<=n;i++)ans-=d[i];ans/=2;
    report(ans);
    if(k==3){
        while(m^ans)for(int i=1;i<=n;i++)for(int j=i+1;j<=n;j++)
            for(int k=j+1;k<=n;k++)if(a[i][j]+a[j][k]+a[i][k]<2)invert({i,j,k}),
                m+=3-2*(a[i][j]+a[j][k]+a[i][k]),a[i][j]^=1,a[j][k]^=1,a[i][k]^=1;
        return;
    }
}
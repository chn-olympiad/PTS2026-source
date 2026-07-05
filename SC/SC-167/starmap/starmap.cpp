#include"starmap.h"
#include<vector>
#include<algorithm>
#include<cstdio>
int C;
namespace bf{
    bool G[505][505],vis[505];
    int nn;
    void solve(int n,int m,int k,int p,std::vector<int>u,std::vector<int>v){
        int kk=0;//printf("(%d)",k);
        if(k&1)kk=10000;
        nn=n;
        if(k%2==0){
            int ans=n*(n-1)/2;
            if(((ans-m)&1)&&!(k&2))ans--;
            report(ans);
            return;
        }
        k=std::min(k,4);
        for(int i=1;i<=n;i++)for(int j=1;j<=n;j++)G[i][j]=0;
        for(int i=0;i<m;i++)G[u[i]][v[i]]=G[v[i]][u[i]]=1;
        if(k==2){
            report(n*(n-1)/2);
            return;
        }
        while(1){
            bool fl=0;
            if(k==3){
                for(int a=1;a<=n;a++)for(int b=1;b<=n;b++)if(a-b)for(int c=1;c<=n;c++)if(b-c&&a-c&&!G[b][c]&&!G[a][b]){
                // printf("%d %d %d\n",a,b,c);
                G[a][b]=G[b][a]=G[b][c]=G[c][b]=1;
                G[a][c]^=1,G[c][a]^=1;
                fl=1;
            }
            }
            else{
                for(int a=2;a<=n;a++)for(int b=2;b<=n;b++)if(a-b&&!G[a][b])for(int c=2;c<=n;c++)if(b-c&&a-c&&!G[a][b]&&!G[b][c]){
                G[a][b]=G[b][a]=G[b][c]=G[c][b]=1;
                G[a][1]^=1,G[1][a]^=1,G[1][c]^=1,G[c][1]^=1;
                fl=1;
            }
            }
            if(!fl)break;
        }
        if(k==3){
            int ans=0;
            for(int i=1;i<=n;i++)for(int j=1;j<i;j++)if(G[i][j])ans++;
            report(ans);
            return;
        }
        int ans=n*(n-1)/2,sum1=0,sum2=0,sum3=0;
        for(int i=2;i<=n;i++)vis[i]=0;
        // for(int i=1;i<=n;i++)for(int j=i+1;j<=n;j++)if(!G[i][j])printf("!%d %d\n",i,j);
        for(int i=2;i<=n;i++)if(!G[1][i]&&!vis[i]){
            bool fll=0;
            vis[i]=1;
            for(int j=2;j<=n;j++)if(!vis[j]&&!G[i][j]){
                fll=1;
                if(!G[j][1])vis[j]=1,sum1++;
                else vis[j]=1,sum3++;
            }
            if(!fll)sum2++;
        }
        for(int i=2;i<=n;i++)if(!vis[i])for(int j=i+1;j<=n;j++)if(!vis[j]&&!G[i][j])ans--;
        // printf("(%d %d %d %d)",ans,sum1,sum2,sum3);
        // while(1){
        //     if(sum2>=2&&sum3>=1)sum2--,ans--;
        //     else break;
        // }
        while(1){
            bool fll=0;
            if(sum1>=2)fll=1,sum1-=2;
            if(sum3>=2)fll=1,sum3-=2,sum2+=2;
            if(!fll)break;
        }
        while(1){
            if(sum1>=1&&sum3>=1)sum1--,sum3--,sum2++;
            else break;
        }
        while(1){
            if(sum1>=1&&sum2>=1)sum1--,sum2--,sum3++;
            else break;
        }
        
        //printf("(%d %d %d %d %d)",n,sum1,sum2,sum3,ans);
        while(1){
            if(sum2>=1&&sum3>=1)sum2--,sum3--,ans--;
            else if(sum3>=2) sum3-=2,sum2+=2;
            else break;
        }
        if(sum1)ans-=3;
        else if(sum3)ans-=2;
        else{
            while(sum2>=4)sum2-=4,ans-=2;
            // if(sum2==3)sum2=1;
            ans-=sum2;
        }
        report(ans);
    }
}
void starmap(int n,int m,int k,int p,std::vector<int>u,std::vector<int>v){
    if(C<=4)return bf::solve(n,m,k,p,u,v);
}
void init(int c,int t){}
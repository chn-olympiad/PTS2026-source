#include<bits/stdc++.h>
using namespace std;
constexpr int N=205,M=3005;
int T,n,K,p[M],g[M],d[M];
char s[N];
// inline int id(int j,int d){return d*(n+1)+j;}
// void clear(int i)
// {
//     for(int j=0;j<=min(i,n);j++)
//         for(int o=0;o<2;o++)
//             for(int d=0;d<=i-j;d++)
//                 for(int k=0;k<=K;k++)
//                     f[i&1][id(j,d)][o][k]=0;
// }
int main()
{
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    scanf("%*d%d",&T);
    for(;T--;)
    {
        scanf("%d%d%s",&n,&K,s+1);
        if(n==1&&s[1]=='0'){printf("Impossible\n");continue;}
        bool FLG=1;
        for(int i=1;i<=n;i++) FLG&=s[i]=='0';
        if(FLG)
        {
            int i=1;
            for(;;i++)
            {
                if(i<n) p[i]=i*(i+1)/2;
                else p[i]=(i+i-n+2)*(n-1)/2;
                if(p[i]>K) break;
            }
            i--;
            memset(g,0x3f,sizeof(g));
            g[0]=0;d[0]=0;
            for(int j=1;j<=i;j++)
                for(int k=0;k+p[j]<=K;k++)
                    if(g[k]+j+1<g[k+p[j]]) g[k+p[j]]=g[k]+j+1,d[k+p[j]]=j;
            int mn=0x3f3f3f3f,pos=-1;
            for(int j=n;j<=i;j++)
                if(g[K-p[j]]+j+1<mn) mn=g[K-p[j]]+j+1,pos=j;
            if(pos==-1){printf("Impossible\n");continue;}
            for(int j=1;j<=pos;j++) printf("0");
            for(int now=K-p[pos];now;now-=d[now])
            {
                printf("1");
                for(int j=1;j<=d[now];j++) printf("0");
            }
            printf("\n");
        }
        else
        {
            bool OK=0;
            for(int w=n;w<=15;w++)
            {
                for(int S=0;S<(1<<w);S++)
                {
                    int Flg=0,num=0;
                    for(int i=1;i<=w;i++)
                        for(int j=1;j<=i;j++)
                        {
                            int flg=-1;
                            for(int k=j,p=1;k<=i&&p<=n;k++,p++)
                                if(((S>>(k-1))&1)<s[p]-'0'){flg=1;break;}
                                else if(((S>>(k-1))&1)>s[p]-'0'){flg=0;break;}
                            if(flg==-1) flg=i-j+1>=n?0:1,Flg|=i-j+1==n;
                            num+=flg;
                        }
                    if(num==K&&Flg)
                    {
                        for(int i=1;i<=w;i++) printf("%d",(S>>(i-1))&1);
                        printf("\n");
                        OK=1;
                        break;
                    }
                }
                if(OK) break;
            }
            if(!OK) printf("Impossible\n");
            // for(int i=0;i<n;i++) dp[i][s[i+1]-'0']=i+1;
            // fail[1]=0;
            // for(int i=1;i<=n;i++)
            //     for(int j=0;j<2;j++)
            //         if(dp[i][j]) fail[dp[i][j]]=dp[fail[i]][j];
            //         else dp[i][j]=dp[fail[i]][j];
            // for(int i=1;i<=n;i++)
            // {
            //     dn[i]=0;
            //     for(int j=1;j<=i;j++)
            //     {
            //         int flg=-1;
            //         for(int k=j,p=1;k<=i;k++,p++)
            //             if(s[k]<s[p]){flg=1;break;}
            //             else if(s[k]>s[p]){flg=0;break;}
            //         if(flg==-1) flg=i-j+1==n?0:1;
            //         dn[i]+=flg;
            //     }
            // }
            // f[0][id(0,0)][0][0]=1;
            // for(int i=0;;i++)
            // {
            //     bool flg=0;
            //     for(int j=0;j<=min(i,n);j++)
            //         for(int d=0;d<=i-j;d++)
            //             flg|=f[i&1][id(j,d)][1][K];
            //     if(flg){printf("%d\n",i);clear(i);break;}
            //     if((i+2)*(n+1)>8000){printf("Impossible\n");clear(i);break;}
            //     for(int j=0;j<=min(i,n);j++)
            //         for(int o=0;o<2;o++)
            //             for(int d=0;d<=i-j;d++)
            //                 for(int p=0;p<2;p++)
            //                 {
            //                     int len=dp[j][p],nd=d;
            //                     if(j!=n&&p<s[j+1]-'0') nd+=j-len+1;
            //                     if(j==n&&!len&&p<s[1]-'0') nd++;
            //                     for(int k=0;k+dn[len]+nd<=K;k++)
            //                         f[~i&1][id(len,nd)][o|(len==n)][k+dn[len]+nd]|=f[i&1][id(j,d)][o][k];
            //                     // if(i==2&&j==1&&o==0&&d==1&&p==0) cout<<dn[len]+nd<<endl;
            //                 }
            //     clear(i);
            // }
            // memset(dp,0,sizeof(dp));
        }
    }
    return 0;
}
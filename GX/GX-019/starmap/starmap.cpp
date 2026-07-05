#include "starmap.h"

#include<cstdio>
#include<bitset>
using namespace std;

void init(int,int);
void starmap(int,int,int,int,vector<int>,vector<int>);
int qc;

const int nn=505;

short ypx[1<<18];
bitset<153> p[1<<18],_p;

int n;
int a[nn][nn];

void work05(int,int,int,vector<int>,vector<int>);

void init(int cS,int tS)
{
    qc=cS;

    for(int i=0;i<(1<<18);i++) ypx[i]=ypx[i>>1]+(i&1);

    return;
}
void starmap(int nS,int mS,int kS,int pS,vector<int> uS,vector<int> vS)
{
    int res=n*(n-1)/2;
    if(res+mS&1) res--;
    report(res);

//    if(5<=qc&&qc<=7) return work05(nS,mS,pS,uS,vS);
//
//    n=nS;
//    for(int i=0,jie=0;i<n;i++) for(int j=i+1;j<n;j++) a[i][j]=jie++;
//    for(int w=1;w<(1<<n);w++)
//    {
//        p[w]=_p;
//        for(int i=0;i<n;i++)
//        {
//            if(!(w&(1<<i))) continue;
//            for(int j=i+1;j<n;j++)
//            {
//                if(w&(1<<j)) p[w][a[i][j]]=1;
//            }
//        }
//    }
//
//    bitset<153> now1=_p;
//    for(int i=0;i<mS;i++)
//    {
//        now1[a[uS[i]-1][vS[i]-1]]=1;
//    }
//    int now2=mS;
//
//    while(1)
//    {
//        bool bo=0;
//        for(int w=0;w<(1<<n);w++)
//        {
//            if(ypx[w]!=kS) continue;
//
//            if((now1^p[w]).count()>now2)
//            {
//                now1^=p[w];
//                now2=now1.count();
//                vector<int> jie;
//                for(int i=0;i<n;i++) if(w&(1<<i)) jie.push_back(i+1);
////                printf("jie[]=");for(auto x:jie)printf("%d ",x);puts("");//
//                invert(jie);
////                printf("invert-OK\n");fflush(stdout);//
//                bo=1;
//            }
//        }
//
//        if(!bo) break;
//    }
//
////    printf("now1=");for(int i=0;i<153;i++)printf("%d",now1[i]);puts("");//
////    printf("now2=%d\n",now2);//
//
//    report(now2);
//
//    return;
}

//void work05(int nS,int mS,int pS,vector<int> uS,vector<int> vS)
//{
//    printf("work05-OK0\n");//
//    for(int i=0;i<mS;i++)
//    {
//        a[uS[i]][vS[i]]=1,a[vS[i]][uS[i]]=1;
//    }
//    printf("work05-OK1\n");//
//    while(1)
//    {
//        printf("work05-w-OK0\n");//
//        bool bo=0;
//        for(int i=1;i<=n;i++) for(int j=i+1;j<=n;j++)
//        {
//            if(a[i][j]) continue;
//            for(int u=j+1;u<=n;u++)
//            {
//                if(!a[i][j]+a[i][u]+a[j][u])
//                {
//                    vector<int> jie;
//                    jie.push_back(i);
//                    jie.push_back(j);
//                    jie.push_back(u);
//                    invert(jie);
//                    bo=1;
//
//                    a[i][j]^=1,a[i][u]^=1,a[j][i]^=1,a[j][u]^=1,a[u][i]^=1,a[u][j]^=1;
//                }
//            }
//        }
//        for(int i=1;i<n;i++) for(int j=i+1;j<n;j++) for(int u=j+1;u<=n;u++)
//        {
//            if(a[i][j]+a[i][u]+a[j][u]<=1)
//            {
//                vector<int> jie;
//                jie.push_back(i);
//                jie.push_back(j);
//                jie.push_back(u);
//                invert(jie);
//                bo=1;
//
//                a[i][j]^=1,a[i][u]^=1,a[j][i]^=1,a[j][u]^=1,a[u][i]^=1,a[u][j]^=1;
////                break;
//            }
//        }
//    }
//
//    int ans=0;
//    for(int i=1;i<n;i++) for(int j=i+1;j<=n;j++) ans+=a[i][j];
//
//    report(ans);
//
//    return;
//}

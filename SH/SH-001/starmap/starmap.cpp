#include "starmap.h"
#include <bits/stdc++.h>
void init(int c, int t) {
    return;
}
int N,K,aa[509],bb[509];
bool vc[509],vq[509][509],vi[509][509],vi2[509][509];
void cz() {
    std::vector<int> xx;
    for(int i=1;i<=N;i++) if(vc[i]) xx.push_back(i);
    invert(xx);
}
void starmap(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v) {
    N=n;K=k;
    memset(vi,0,sizeof(vi));
    for(int i=1;i<=n;i++) {
        for(int j=1;j<=n;j++) {
            if(i!=j) vi2[i][j]=1;
            else vi2[i][j]=0;
        }
    }
    for(int i=0;i<m;i++) vi[u[i]][v[i]]=vi[v[i]][u[i]]=1;
    if(k%2==1) {
        int qq=0;
        //mei ge dian dushu bu bian
        for(int i=1;i<=n;i++) {
            int ct=0;
            for(int j=1;j<=n;j++) {
                if(i==j) continue;
                if(vi[i][j]==0) ct++;
            }
            if(ct%2==1) aa[++qq]=i;
        }
//        printf("%d\n",qq);
        if(k*(k-1)/2%2==0&&(qq/2)%2!=(n*(n-1)/2-m)%2) {
            for(int i=1;i<=qq;i+=2) vi2[aa[i]][aa[i+1]]=vi2[aa[i+1]][aa[i]]=0;
            if(qq==0) {
                vi2[1][2]=vi2[1][3]=vi2[2][3]=0;
                vi2[2][1]=vi2[3][1]=vi2[3][2]=0;
            } else {
                if(qq==2) {
                    aa[3]=1;
                    while(aa[3]==aa[1]||aa[3]==aa[2]) aa[3]++;
                }
                vi2[aa[1]][aa[2]]=1;
                vi2[aa[1]][aa[3]]=0;
                vi2[aa[2]][aa[3]]=0;
                vi2[aa[2]][aa[1]]=1;
                vi2[aa[3]][aa[1]]=0;
                vi2[aa[3]][aa[2]]=0;
            }
        } else {
            for(int i=1;i<=qq;i+=2) vi2[aa[i]][aa[i+1]]=vi2[aa[i+1]][aa[i]]=0;
        }
    } else {
        if(k*(k-1)/2%2==0&&0!=(n*(n-1)/2-m)%2) vi2[1][2]=0,vi2[2][1]=0;        
    }
    int ans=0;
    for(int i=1;i<=n;i++) {
        assert(vi2[i][i]==0);
        for(int j=i+1;j<=n;j++) {
            if(i!=j) assert(vi2[i][j]==vi2[j][i]);
            ans+=vi2[i][j];
        }
    }
    report(ans);
    for(int i=1;i<=n;i++) for(int j=1;j<=n;j++) vi[i][j]^=vi2[i][j];
    for(int i=1;i<=n;i++) for(int j=1;j<=n;j++) vi2[i][j]=vi[i][j];
    K--;
    for(int i=N;i>=K+4;i--) {
        //1~K-1 
        int ss=0;
        for(int j=1;j<i;j++) {
            aa[j]=0;
            bb[j]=vi[j][i];
            ss^=bb[j];
        }
        if(ss==1) {
//            assert(K%2==1);
            aa[K+1]=1;
            ss=0;
            for(int i=1;i<=K;i++) bb[i]^=1;
        }
        for(int j=1;j<=K;j++) {
            if(bb[j]) {
                bb[j]^=1;
                bb[K+1]^=1;
                aa[j]^=1;
                aa[K+1]^=1;
            } 
        }
        for(int j=i-1;j>=K+2;j--) {
            if(bb[j]) {
                bb[j]^=1;
                bb[j-1]^=1;
                aa[j]^=1;
                if(j==K+2)
                    aa[K]^=1;
                else 
                    aa[j-1]^=1;
            }
        }
        int la=0;
        for(int j=1;j<i;j++) {
            if(aa[j]) {
                memset(vc,0,sizeof(vc));
                vc[i]=1;
                for(int x=1;x<=K;x++) vc[x]=1;
                int a=1,b=1;
                if(j<=K) a=j,b=K+1,vc[j]^=1,vc[K+1]^=1;
                else if(j>K+1) a=j,b=K,vc[K]^=1,vc[j]^=1;
                la^=1;
                for(int j=1;j<=K;j++) {
                    vi[j][i]^=1;vi[i][j]^=1;
                }
           //     printf("%d %d %d %d\n",i,a,b,K);
                vi[i][a]^=1;vi[i][b]^=1;
                vi[a][i]^=1;vi[b][i]^=1;
                int ct=0;
                for(int j=1;j<=K;j++) {
                    if(j!=a&&j!=b) {
                        ct++;
                        vi[a][j]^=1;
                        vi[b][j]^=1;
                        vi[j][a]^=1;
                        vi[j][b]^=1;
                    }
                }
                cz();
            }
        }
        if(la) {
            for(int j=1;j<=K;j++) {
                for(int k=1;k<=K;k++) if(j!=k) vi[j][k]^=1;
            }
        }
        if(1) {
            for(int j=1;j<i;j++) assert(vi[j][i]==vi[i][j]&&vi[i][j]==0);
        }
    }
    K++;
    memset(vq,0,sizeof(vq));
    //K+=2
  //  printf("?? %d\n",K);
    if(K%2==1) {
        for(int i=1;i<=K+2;i++) {
            int ss=0;
            for(int j=1;j<=K+2;j++) {
                if(i!=j) {
                    ss^=vi[i][j];
                }
            }
            aa[i]=ss;
        //    printf("%d\n",ss);
        }
        for(int i=0;i<2;i++) {
            int su=0;
            for(int j=1;j<=K+2;j++) {
                for(int k=j+1;k<=K+2;k++) {
                    int va=(aa[j]^aa[k]^vi[j][k]^i);
                    vq[j][k]=va;
                    su^=va;
                }
            }
            if(su==i) break;
            assert(i==0);
        }
    } else {
        int ss=0,ll=0;
        for(int j=1;j<=N;j++) {
            for(int k=1;k<=N;k++) {
                if(j<k) ss^=vi[j][k];
            }
        }
        if(ss) {
            ll^=1;
            for(int j=1;j<=K;j++) {
                for(int k=1;k<=K;k++) if(j!=k) vi[j][k]^=1;
            }
        }
        for(int i=0;i<2;i++) {
            int su=0;
            for(int j=1;j<=K+2;j++) {
                int ss=0;
                for(int k=1;k<=K+2;k++) {
                    ss^=vi[j][k];
                }
                aa[j]=(ss^i);
            }
            for(int j=1;j<=K+2;j++) {
                for(int k=j+1;k<=K+2;k++) {
                    int va=(aa[j]^aa[k]^vi[j][k]^i);
                    vq[j][k]=va;
                    su^=va;
                }
            }
//            printf("%d %d %d\n",K,i,su);
            if(su==i) break;
            assert(i==0);
        }
        if(ll) vq[K+1][K+2]^=1;
    }
    for(int j=1;j<=K+2;j++) {
        for(int k=j+1;k<=K+2;k++) {
            if(vq[j][k]==0) continue;
            memset(vc,0,sizeof(vc));
            for(int l=1;l<=K+2;l++) vc[l]=1;
            vc[j]=vc[k]=0;
            cz();
        }    
    }
//    assert(N==K-2);
}

#include "starmap.h"
struct node{
    int id,s;
}a[505];
bool cmp(node a,node b){
    return a.s<b.s;
}
void init(int c, int t) {
    return;
}
void starmap(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v) {
    long long cnt=p,sum=2*m,g[505][505];
    for(int i=1;i<=n;i++){
        for(int j=1;j<=n;j++){
            if(i==j){
                g[i][i]=0;
            }else{
                g[i][j]=1e7;
            }
        }
    }
    for(int i=1;i<=n;i++){
        a[i].id=i;
        a[i].s=0;
    }
    for(int i=0;i<m;i++){
        a[u[i]].s++;
        a[v[i]].s++;
        g[u[i]][v[i]]=1;
        g[v[i]][u[i]]=1;
    }
    if(p==0){
        report(m);
    }else{
        long long sum0=0;
        while(p!=0&&sum0<sum){
//            std::cout<<111<<std::endl;
            sum0=sum;
            std::sort(a+1,a+n+1,cmp);
            long long tp=0;
            for(int i=1;i<=n;i++){
                std::cout<<a[i].id<<" "<<a[i].s<<std::endl;
            }
            for(int i=1;i<=k;i++){
                for(int j=1;j<=k;j++){
                    if(g[a[i].id][a[j].id]==1){
//                        std::cout<<a[i].id<<" "<<a[j].id<<std::endl;
                        tp++;
                    }
                }
            }
            std::cout<<tp<<std::endl;
            if(k*(k-1)-tp>tp){
 //               std::cout<<11<<std::endl;
                sum=sum-tp+k*(k-1)-tp;
//                std::cout<<sum<<" "<<sum0<<std::endl;
                for(int i=1;i<=k;i++){
                    for(int j=i+1;j<=k;j++){
                        if(g[a[i].id][a[j].id]==1){
                            g[a[i].id][a[j].id]=0;
                            g[a[j].id][a[i].id]=0;
                            a[i].s--;
                            a[j].s--;
                        }else{
                            g[a[i].id][a[j].id]=1;
                            g[a[j].id][a[i].id]=1;
                            a[i].s++;
                            a[j].s++;
                        }
                    }
                }
                p--;
            }
        }

    }
    report(sum/2);
}

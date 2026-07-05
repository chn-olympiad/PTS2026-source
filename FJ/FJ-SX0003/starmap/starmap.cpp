#include "starmap.h"
#include<bits/stdc++.h>
void init(int c, int t) {
    return;
}
const int N=500;
int n,m,K,P;
int e[N+5][N+5];
int d[N+5];
void getxor(int x,int y){
    if(x>y)x^=y^=x^=y;
    if(e[x][y]==0)++d[x],++d[y];
    else --d[x],--d[y];
    e[x][y]^=1;
}
int vis[N+5];
struct edge{
    int u,v;
};
std::vector<edge>mn;
int fs[N+5][N+5];
void getfour(int x0,int x1,int x2,int x3){
    fs[x0][x1]^=1;
    fs[x1][x2]^=1;
    fs[x2][x3]^=1;
    fs[x3][x0]^=1;
    getxor(x0,x1);
    getxor(x1,x2);
    getxor(x2,x3);
    getxor(x3,x0);
}
std::vector<int>zz,zd;
void subwork(){
    //printf("%d\n",K);
    std::vector<int>vc,vd;
    for(int i=1;i<=n;++i){
        for(int j=1;j<=n;++j){
            fs[i][j]=0;
        }
    }
    if(K%2==0){
        for(int i=1;i<=n;++i)if(!vis[i]&&(d[i]&1)){
            for(int j=1;j<=n;++j)if(i!=j&&!vis[j]&&(d[j]&1)){
                for(int k=1;k<=n;++k)if(k!=i&&k!=j&&!vis[k]){
                    //printf("%d %d %d\n",i,j,k);
                    fs[i][k]^=1;
                    fs[j][k]^=1;
                    for(int l=1;l<=n;++l)if(!vis[l]&&l!=k&&l!=i&&l!=j){
                        getxor(i,l);
                        getxor(j,l);
                    }
                    break;
                }
                break;
            }
        }
    }
    if(K%4==0&&(m&1)){
        int fflag=0;
        for(int i=1;i<=n;++i)if(!vis[i]){
            for(int j=1;j<=n;++j)if(i!=j&&!vis[j]){
                for(int k=1;k<=n;++k)if(k!=i&&k!=j&&!vis[k]){
                    //printf("%d %d %d\n",i,j,k);
                    fs[i][k]^=1;
                    fs[j][k]^=1;
                    for(int l=1;l<=n;++l)if(!vis[l]&&l!=k&&l!=i&&l!=j){
                        getxor(i,l);
                        getxor(j,l);
                    }
                    fflag=1;
                    break;
                }
                if(fflag)break;
            }
            if(fflag)break;
        }
    }
    //for(int i=1;i<=n;++i){
    //    for(int j=i+1;j<=n;++j){
    //        printf("%d ",e[i][j]);
    //    }
    //    printf("\n");
    //}
    int x=0,y=0;
    for(int i=1;i<=n;++i)if(!vis[i]){
        if(!x)x=i;
        else if(!y)y=i;
    }
    //printf("%d %d\n",x,y);
    vis[x]=vis[y]=1;
    for(int i=1;i<=n;++i)if(!vis[i]){
        for(int j=i+1;j<=n;++j)if(!vis[j]&&e[i][j]){
            getfour(x,y,i,j);
        }
    }
    //for(int i=1;i<=n;++i){
    //    for(int j=i+1;j<=n;++j){
    //        printf("%d ",e[i][j]);
    //    }
    //    printf("\n");
    //}
    //for(int i=1;i<=n;++i){
    //    for(int j=i+1;j<=n;++j){
    //        if(!e[i][j])printf("%d %d\n",i,j);
    //    }
    //    //printf("\n");
    //}
    int bx=0;
    for(int i=1;i<=n;++i)if(!vis[i]){
        if((e[i][x]||e[x][i])&&(e[i][y]||e[y][i])){
            if(!bx)bx=i;
            else{
                //printf("dd%d %d\n",i,bx);
                getfour(x,i,y,bx);
                bx=0;
            }
        }
    }
    //for(int i=1;i<=n;++i){
    //    for(int j=i+1;j<=n;++j){
    //        printf("%d ",e[i][j]);
    //    }
    //    printf("\n");
    //}
    vis[x]=vis[y]=0;
    while(1){
        int flag=0;
        for(int i=1;i<=n;++i)if(!vis[i]){
            for(int j=1;j<=n;++j)if(j!=i&&!vis[j]&&(e[i][j]||e[j][i])){
                for(int k=1;k<=n;++k)if(k!=i&&k!=j&&!vis[k]&&(e[j][k]||e[k][j])){
                    for(int l=1;l<=n;++l)if(l!=i&&l!=j&&l!=k&&!vis[l]&&(e[l][k]||e[k][l])){
                        getfour(i,j,k,l);
                        flag=1;
                    }
                }
            }
        }
        if(!flag)break;
    }
    vis[x]=vis[y]=1;
    int md=0;
    for(int i=1;i<=n;++i)if(!vis[i]&&d[i]==1&&(e[i][x]||e[x][i])&&(e[i][y]||e[y][i]))md=i;
    if(!md){
    zz.clear();
    for(int i=1;i<=n;++i)if(!vis[i]&&d[i]==1&&(e[i][x]||e[x][i])&&i!=md){
        zz.push_back(i);
    }
    zd.clear();
    for(int i=1;i<=n;++i)if(!vis[i]&&d[i]==1&&(e[i][y]||e[y][i])&&i!=md){
        zd.push_back(i);
    }
    for(int i=0;i<zz.size()&&i<zd.size();++i){
        getfour(zz[i],x,y,zd[i]);
    }
    if(zz.size()<zd.size())std::swap(x,y);
    vis[y]=0;
    zz.clear();
    for(int i=1;i<=n;++i)if(!vis[i]&&d[i]==1&&(e[i][x]||e[x][i])&&i!=md){
        zz.push_back(i);
    }
    for(int i=3;i<zz.size();i+=4){
        getfour(zz[i-3],zz[i-2],zz[i-1],x);
        getfour(zz[i-2],zz[i-1],zz[i],x);
    }
    }
    vis[x]=vis[y]=0;
    for(int i=1;i<=n;++i)if(!vis[i]){
        for(int j=i+1;j<=n;++j)if(!vis[j]){
            int s=fs[i][j]^fs[j][i];
            if(s){
                vc.clear();
                for(int k=1;k<=n;++k)if(!vis[k]&&k!=i&&k!=j){
                    vc.push_back(k);
                }
                invert(vc);
            }
        }
    }
    //for(int i=1;i<=n;++i){
    //    for(int j=i+1;j<=n;++j){
    //        printf("%d ",e[i][j]);
    //    }
    //    printf("\n");
    //}
}
void work(int o,std::vector<int>_u,std::vector<int>_v){
    std::vector<int>vc,vd;
    int cn=n;
    for(int i=1;i<=n;++i)vis[i]=0;
    if(K==3){
        while(1){
            int flag=0;
            for(int i=1;i<=n;++i)if(d[i]>=2){
                int x=0;
                for(int j=1;j<=n;++j)if(e[i][j]||e[j][i]){
                    if(!x)x=j;
                    else{
                        vc.clear();
                        vc.push_back(i),vc.push_back(j),vc.push_back(x);
                        invert(vc);
                        getxor(i,j),getxor(j,x),getxor(i,x);
                        x=0;
                    }
                }
                flag=1;
            }
            if(!flag)break;
        }
        return;
    }
    if(K%4==3){
        int s=0;
        for(int i=1;i<=n;++i)if(d[i]&1)++s;
        if(((s/2)&1)!=(m&1)){
            vc.clear();
            for(int i=1;i<=K;++i)vc.push_back(i);
            invert(vc);
        }
    }
    else if(K%4==2){
        if(m&1){
            vc.clear();
            for(int i=1;i<=K;++i)vc.push_back(i);
            invert(vc);
        }
    }
    mn.clear();
    while(cn>K+2){
        int flag=0;
        for(int i=1;i<=n;++i)if(!vis[i]&&!(d[i]&1)){
            int x=0;
            for(int j=1;j<=n;++j)if(!vis[j]){
                if(e[j][i]||e[i][j]){
                    //if(o==0)printf("%d %d\n",i,j);
                    if(x){
                        vd.clear();
                        for(int k=1;k<=n&&vd.size()!=K-2;++k)if(!vis[k]&&k!=x&&k!=j&&k!=i){
                            vd.push_back(k);
                        }
    //printf("A"),fflush(stdout);
                        vc=vd;
                        vc.push_back(i);
                        vc.push_back(x);
                        //printf("%d %d\n",(int)vd.size(),K),fflush(stdout);
                        if(o)invert(vc);
                        vc=vd;
                        vc.push_back(i);
                        vc.push_back(j);
                        if(o)invert(vc);
                        for(int k:vd)getxor(k,j),getxor(k,x);
                        getxor(j,i),getxor(x,i);
                        x=0;
                    }
                    else{
                        x=j;
                    }
                }
            }
            vis[i]=1;
            --cn;
            flag=1;
            break;
        }
        if(flag==1)continue;
        if(K%2==0){
            for(int i=1;i<=n;++i)if(!vis[i]){
                vc.clear();
                vc.push_back(i);
                for(int j=1;j<=n&&vc.size()!=K;++j)if(!vis[j]&&(e[j][i]||e[i][j]))vc.push_back(j);
                for(int j=1;j<=n&&vc.size()!=K;++j)if(!vis[j]&&!(e[j][i]||e[i][j]))vc.push_back(j);
                if(o)invert(vc);
                for(int j=0;j<K;++j){
                    for(int k=j+1;k<K;++k){
                        getxor(vc[j],vc[k]);
                    }
                }
                int x=0;
                for(int j=1;j<=n;++j)if(!vis[j]){
                    if(e[j][i]||e[i][j]){
                        //if(o==0)printf("%d %d\n",i,j);
                        if(x){
                            vd.clear();
                            for(int k=1;k<=n&&vd.size()!=K-2;++k)if(!vis[k]&&k!=x&&k!=j&&k!=i){
                                vd.push_back(k);
                            }
                            vc=vd;
                            vc.push_back(i);
                            vc.push_back(x);
                            if(o)invert(vc);
                            vc=vd;
                            vc.push_back(i);
                            vc.push_back(j);
                            if(o)invert(vc);
                            for(int k:vd)getxor(k,j),getxor(k,x);
                            getxor(j,i),getxor(x,i);
                            x=0;
                        }
                        else{
                            x=j;
                        }
                    }
                }
                vis[i]=1;
                --cn;
                break;
            }
            continue;
        }
        for(int i=1;i<=n;++i)if(!vis[i]){
            int x=0;
            for(int j=1;j<=n;++j)if(!vis[j]){
                if(e[j][i]||e[i][j]){
                    //if(o==0)printf("%d %d\n",i,j);
                    if(x){
                        vd.clear();
                        for(int k=1;k<=n&&vd.size()!=K-2;++k)if(!vis[k]&&k!=x&&k!=j&&k!=i){
                            vd.push_back(k);
                        }
                        vc=vd;
                        vc.push_back(i);
                        vc.push_back(x);
                        if(o)invert(vc);
                        vc=vd;
                        vc.push_back(i);
                        vc.push_back(j);
                        if(o)invert(vc);
                        for(int k:vd)getxor(k,j),getxor(k,x);
                        getxor(j,i),getxor(x,i);
                        x=0;
                    }
                    else{
                        x=j;
                    }
                }
            }
            getxor(x,i);
            mn.push_back((edge){x,i});
            vis[i]=1;
            --cn;
            break;
        }
    }
    //for(int i=1;i<=n;++i){
    //    for(int j=i+1;j<=n;++j){
    //        printf("%d ",e[i][j]);
    //    }
    //    printf("\n");
    //}
    subwork();
}
void clean(){
    for(int i=1;i<=n;++i)d[i]=0;
    for(int i=1;i<=n;++i)for(int j=i+1;j<=n;++j)e[i][j]=1;
}
void starmap(int _n, int _m, int _k, int _p, std::vector<int>_u,std::vector<int>_v){
    n=_n,m=_m,K=_k,P=_p;
    clean();
    //for(int i=1;i<=n;++i,printf("\n"))for(int j=i+1;j<=n;++j)printf("%d ",e[i][j]);
    for(int i=0;i<m;++i){
        //printf("%d %d\n",_u[i],_v[i]);
        e[_u[i]][_v[i]]=0;
    }
    m=0;
    for(int i=1;i<=n;++i)for(int j=i+1;j<=n;++j)if(e[i][j])++d[i],++d[j],++m;
    if(K%4==1){
        int s=0;
        for(int i=1;i<=n;++i)if(d[i]&1)++s;
        //printf("%d\n",K);
        if(s==0){
            if(m&1)report(n*(n-1)/2-3);
            else report(n*(n-1)/2);
        }
        else{
            if(((s/2)&1)!=(m&1))report(n*(n-1)/2-s/2-1);
            else report(n*(n-1)/2-s/2);
        }
    }
    else if(K%4==3){
        int s=0;
        for(int i=1;i<=n;++i)if(d[i]&1)++s;
        //printf("%d\n",K);
        //if(((s/2)&1)!=(m&1))report(n*(n-1)/2-s/2-1);
        report(n*(n-1)/2-s/2);
    }
    else if(K%4==2){
        report(n*(n-1)/2);
    }
    else{
        report(n*(n-1)/2-(m&1));
    }
    work(1,_u,_v);
}

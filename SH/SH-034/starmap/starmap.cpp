#include "starmap.h"
#include<bits/stdc++.h>
using namespace std;
void init(int c, int t) {
    return;
}
const int MAXN=510;
int n;
int e[MAXN][MAXN];
int cnt=0;
void flip(int u,int v){
    // cerr<<"flip "<<u<<" "<<v<<" "<<e[u][v]<<endl;
    if(e[u][v])cnt-=1;
    else cnt+=1;
    e[u][v]^=1;
    e[v][u]^=1;
}
mt19937 rng(chrono::system_clock::now().time_since_epoch().count());
int RRand(int n){
    return ((unsigned long long)rng()*n)>>32;
}
int RRand(int l,int r){
    return l+RRand(r-l+1);
}
int getcnt(){
    int cnt=0;
    for(int i=0;i<n;++i)for(int j=i+1;j<n;++j)cnt+=e[i][j];
    return cnt;
}
bitset<160> p[160],tmp,now;
int id[20][20],tot;pair<int,int> fid[410];
bool insert(bitset<160> x){
    for(int i=0;i<tot;++i)if(x[i]){
        if(!p[i][i]){
            p[i]=x;
            for(int j=i+1;j<tot;++j)if(p[i][j])p[i]^=p[j];
            for(int j=0;j<i;++j)if(p[j][i])p[j]^=p[i];
            return 1;
        }else{
            x^=p[i];
        }
    }
    return 0;
}
void starmap(int N, int m, int k, int P, std::vector<int> u,std::vector<int> v) {
    n=N;
    for(int i=0;i<n;++i)for(int j=0;j<n;++j)e[i][j]=0;
    for(int i=0;i<m;++i)e[u[i]-1][v[i]-1]=e[v[i]-1][u[i]-1]=1;
    vector<vector<int>> oans;
    cnt=getcnt();
    if(k==2){
        for(int i=0;i<n;++i)
            for(int j=i+1;j<n;++j)if(!e[i][j]){
                flip(i,j);
                oans.emplace_back(vector<int>{i,j});
            }
        report(getcnt());
        if(oans.size()<=P)for(auto x:oans){
            for(auto &y:x)++y;
            invert(x);
        }
    }else if(k==3){
        // cerr<<"ctn "<<cnt<<endl;
        while(1){
            bool ok=0;
            for(int i=0;i<n;++i){
                int j=-1,k=-1;
                for(int p=0;p<n;++p)if(p!=i&&!e[i][p]){
                    if(j==-1)j=p;
                    else k=p;
                }
                if(k!=-1){
                    // cerr<<"? "<<e[i][j]<<e[i][k]<<e[j][k]<<endl;
                    flip(i,j);
                    flip(i,k);
                    flip(j,k);
                    oans.emplace_back(vector<int>{i,j,k});
                    ok=1;
                    // cerr<<"now "<<i<<" "<<j<<" "<<k<<" "<<cnt<<" "<<getcnt()<<endl;
                    // assert(cnt==getcnt());
                }
            }
            if(!ok)break;
        }
        report(getcnt());
        if(oans.size()<=P)for(auto x:oans){
            for(auto &y:x)++y;
            invert(x);
        }
    }else if(n<=18){
        // n=18,k=2;
        // cerr<<"n "<<n<<" "<<k<<endl;
        int fans=0;
        tot=0;
        for(int i=0;i<n-2;++i)for(int j=i+1;j<n-2;++j)
            fid[id[i][j]=id[j][i]=tot++]={i,j};
        for(int i=0;i<n-1;++i)for(int j=max(i+1,n-2);j<n;++j){
            fid[id[i][j]=id[j][i]=tot++]={i,j};
        }
        int cntmask=0,cnt2mask=0;
        for(int i=0;i<tot;++i)p[i].reset();
        vector<int> gmask;
        for(int mask=0;mask<1<<n;++mask)if(__builtin_popcount(mask)==k)gmask.emplace_back(mask);
        for(int mask:gmask){
            tmp.reset();
            for(int i=0;i<n;++i)if(mask>>i&1)
                for(int j=i+1;j<n;++j)if(mask>>j&1)
                    tmp.set(id[i][j]);
            ++cntmask;
            if(insert(tmp)){
                ++cnt2mask;
                // printf("mask %d\n",mask);
                // for(int j=0;j<tot;++j)printf("%d",(int)tmp[j]);
                // puts("");
            }
        }
        // puts("=====");
        for(int i=0;i<tot;++i)if(p[i][i]){
            // for(int j=0;j<tot;++j)printf("%d",(int)p[i][j]);
            // puts("");
            // for(int j=0;j<tot;++j)
            //     if(p[i][j]){
            //         printf("(%d,%d) ",fid[j].first,fid[j].second);
            //     }
            // puts("");
        }
        // printf("cnt %d %d\n",cntmask,cnt2mask);
        if(p[0].count()<=2){
            now.reset();
            for(int i=0;i<n;++i)for(int j=i+1;j<n;++j)if(e[i][j])now.set(id[i][j]);
            // for(int i=0;i<tot;++i)printf("%d",(int)now[i]);puts("");
            for(int i=0;i<tot;++i)if(!now[i])now^=p[i];
            report(now.count());
        }else{
            now.reset();
            for(int i=0;i<n;++i)for(int j=i+1;j<n;++j)if(e[i][j])now.set(id[i][j]);
            int U=n*(n-1)/2-(n-2)*2-1;
            for(int i=0;i<tot;++i)if(!now[i])now^=p[i];
            // for(int i=0;i<tot;++i)printf("%d ",p[i].count());puts("");
            int fans=now.count();
            for(int TT=1;TT<=60;++TT){
                double T=1e3;
                while(T>1e-6){
                    int pos=RRand(0,tot-1);
                    tmp=now^p[pos];
                    if(tmp.count()>=now.count()||RRand(0,100000000)<=exp(-(now.count()-tmp.count())/T)*1e8){
                        now=tmp;
                        fans=max(fans,static_cast<int>(now.count()));
                    }
                    T*=0.99994;
                }
            }
            // for(int j=0;j<tot;++j)printf("%d",(int)now[j]);
            // puts("");
            report(fans);
        }
        return;
        // exit(0);
    }
    return;
}

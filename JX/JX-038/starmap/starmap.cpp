#include "starmap.h"
#include <bits/stdc++.h>
using namespace std;

void init(int c, int t) {
    return;
}
int n,m,k,p;
int czs[200005][505];
bool _starmap[505][505];
int bestcz[505];
int bestraw=0;
bool flag[505];
int cz[505];

int calraw(){
    int r=0;
    for(int i=0;i<k;i++){
        for(int j=i+1;j<k;j++){
            if(_starmap[cz[i]][cz[j]]){
                r--;
            }else{
                r++;
            }
        }
    }
    return r;
}

void findCZ(int di,int index){
    if(index==k){
        int cd=calraw();
        if(cd>bestraw){
            bestraw=cd;
            for(int i=0;i<k;i++){
                bestcz[i]=cz[i];
            }
        }
    }else{
        for(int i=di;i<=n;i++){
            if(flag[i])continue;
            flag[i]=1;
            cz[index]=i;
            findCZ(i+1,index+1);
            flag[i]=0;
        }
    }
}

void toreport(int cs){
    // cout << "cs: "<< cs << endl;
    int r=0;
    for(int i=1;i<=n-1;i++){
        for(int j=i+1;j<=n;j++){
            r+=_starmap[i][j];
        }
    }
    // cout << r << endl;
    report(r);
    for(int i=0;i<cs;i++){
        vector<int> tcz;
        for(int j=0;j<k;j++){
            tcz.push_back(czs[i][j]);
            // cout << czs[i][j] << " ";
        }
        // cout << endl;
        invert(tcz);
    }
}

void starmap(int _n, int _m, int _k, int _p, std::vector<int> u,std::vector<int> v) {
    n=_n;
    m=_m;
    k=_k;
    p=_p;
    for(int i=0;i<u.size();i++){
        int a1=u[i];
        int a2=v[i];
        if(a1>a2){
            int a3=a1;
            a1=a2;
            a2=a3;
        }
        _starmap[a1][a2]=1;
    }
    for(int i=0;i<p;i++){
        memset(bestcz,0,sizeof(bestcz));
        memset(flag,0,sizeof(flag));
        bestraw=0;
        findCZ(1,0);
        if(bestraw==0){
            toreport(i);
            return;
        }else{
            for(int j=0;j<k;j++){
                czs[i][j]=bestcz[j];
            }
            for(int _i=0;_i<k;_i++){
                for(int j=_i+1;j<k;j++){
                    if(_starmap[bestcz[_i]][bestcz[j]]){
                        _starmap[bestcz[_i]][bestcz[j]]=0;
                    }else{
                        _starmap[bestcz[_i]][bestcz[j]]=1;
                    }
                }
            }
        }
    }
    toreport(p);
}

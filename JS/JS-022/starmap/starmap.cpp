#include "starmap.h"
#include<bits/stdc++.h>
#define pii pair<long long,long long>
#define mp make_pair
#define pb push_back
using namespace std;
int C;
void init(int c, int t);
void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v);
void report(int c);
void invert(std::vector<int> s);
void init(int c,int t){
    C=c;
}
/*
struct lb{
    bitset<155>v[155],w[155];
    bool b[155];
    int cnt=0,d[155];
    void clr(){
        memset(b,0,sizeof(b));
    }
    void ins(bitset<155>x,int num){
        bitset<155>rrr;
        for(int i=x._Find_first();i<155;i=x._Find_next(i)){
            if(b[i]){
                x^=v[i];
                rrr^=w[i];
            }
            else {
               cnt++;
               v[i]=x;
               rrr[i]=1;
               d[i]=num;
               w[i]=rrr;
            }
        }
    }
    vector<int>check(bitset<155>x){
        for(int i=0;i<155;i++){

        }
    }
}c;*/
bitset<505>ljb[505];
int d[20][20];
int h[22];
int p[50000];
vector<int>e[50000];
bitset<155>e1[50000];
mt19937 rnd(114514);//*/
void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v){
    if(C<=4){
        int sl=0;
        for(int i=1;i<=n;i++){
            for(int j=i+1;j<=n;j++){
                d[i][j]=d[j][i]=sl++;
            }
        }
        bitset<155>qwq;
        for(int i=0;i<m;i++){
            if(u[i]>v[i])swap(u[i],v[i]);
            qwq[d[u[i]][v[i]]]=1;
        }
        vector<int>t;
        t.resize(n,1);
        for(int i=0;i<n-k;i++)t[i]=0;
        int cur=0;
        do{
            cur++;
            vector<int>t1;
            for(int i=0;i<n;i++){
                if(t[i]){
                    t1.pb(i+1);
                }
            }
            e[cur]=t1;
            for(int i=0;i<t1.size();i++){
                for(int j=i+1;j<t1.size();j++){
                    int u=t1[i],v=t1[j];
                    e1[cur][d[u][v]]=1;
                }
            }
        }while(next_permutation(t.begin(),t.end()));
        vector<vector<int>>ans;
        while(1){
            int de=0;
            int tt=qwq.count();
            for(int i=1;i<=cur;i++){
                if((qwq^e1[i]).count()>tt){
                    de=1;
                    qwq^=e1[i];
                    ans.pb(e[i]);
                    break;
                }
            }
            if(!de)break;
        }
        report(qwq.count());
        for(int i=0;i<ans.size();i++)invert(ans[i]);
        /*
        for(int i=1;i<=cur;i++){
            c.ins(e1[i],i);
        }*/
    }else{
        if(5<=C&&C<=7){
            for(int i=1;i<=n;i++)ljb[i].set(),ljb[i][0]=0;
            for(int i=0;i<m;i++){
                ljb[u[i]][v[i]]=ljb[v[i]][u[i]]=0;
            }
            queue<int>q;
            for(int i=1;i<=n;i++){
                for(int j=i+1;j<=n;j++){
                    if(!ljb[i][j])q.push(i),q.push(j);
                }
            }
            vector<vector<int>>ans;
            while(!q.empty()){
                int wz=q.front();
                q.pop();
                int t1=-1;
                for(int i=ljb[wz]._Find_first();i<=n;i=ljb[wz]._Find_next(i)){
                    if(i==wz)continue;
                    if(t1==-1){
                        t1=i;
                    }else{
                        vector<int>tt;
                        tt.resize(3);
                        tt[0]=wz;
                        tt[1]=i;
                        tt[2]=t1;
                        ans.pb(tt);
                        q.push(i);
                        q.push(t1);
                        if(!ljb[i][wz]||!ljb[wz][t1])exit(2);
                        ljb[i][wz]=ljb[wz][i]=0;
                        ljb[t1][wz]=ljb[wz][t1]=0;
                        ljb[i][t1]=ljb[t1][i]=ljb[i][t1]^1;
                        t1=-1;
                    }
                }
            }
            int ans1=0;
            for(int i=1;i<=n;i++){
                for(int j=i+1;j<=n;j++){
                    if(!ljb[i][j])ans1++;
                }
            }
            report(ans1);
            for(int i=0;i<ans.size();i++){
                invert(ans[i]);
            }
        }
    }
}

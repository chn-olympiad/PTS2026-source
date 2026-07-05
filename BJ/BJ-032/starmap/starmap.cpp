#include"starmap.h"
#include<vector>
#include<algorithm>
#include<iostream>
using namespace std;
const int maxn=505;
void init(int c,int t){
    return;
}
int n,k,p[maxn][maxn],deg[maxn],ys;
void minvert(vector<int> vc){
    if(ys){ys--;invert(vc);}
}
void work(int a,int b,int c,int d){
    //printf("%d %d %d %d\n",a,b,c,d);
    vector<int> vc;
    for(int i=1,j=0;i<=n;++i)if(i!=a&&i!=b&&i!=c&&i!=d){
        ++j;vc.push_back(i);
        if(j==k-2)break;
    }
    if(a>b)p[b][a]^=1;else p[a][b]^=1;
    if(b>c)p[c][b]^=1;else p[b][c]^=1;
    if(c>d)p[d][c]^=1;else p[c][d]^=1;
    if(d>a)p[a][d]^=1;else p[d][a]^=1;
    if(k==3){
        minvert({a,b,c});
        minvert({a,c,d});
        return;
    }
    vc.push_back(a);vc.push_back(b);minvert(vc);vc.pop_back();vc.pop_back();
    vc.push_back(b);vc.push_back(c);minvert(vc);vc.pop_back();vc.pop_back();
    vc.push_back(c);vc.push_back(d);minvert(vc);vc.pop_back();vc.pop_back();
    vc.push_back(d);vc.push_back(a);minvert(vc);vc.pop_back();vc.pop_back();
}
void sim(vector<int> vc){
    if(ys){ys--;minvert(vc);}
    sort(vc.begin(),vc.end());
    for(int i=0;i<vc.size();++i)for(int j=i+1;j<vc.size();++j){
        p[vc[i]][vc[j]]^=1;
    }
}
void starmap(int N,int m,int K,int P,vector<int> u,vector<int> v){
    ys=P;n=N;k=K;
    for(int i=1;i<=n;++i){
        for(int j=i+1;j<=n;++j)p[i][j]=1;
        deg[i]=0;
    }
    for(int i=0;i<m;++i)p[u[i]][v[i]]=0;
    m=n*(n-1)/2-m;
    if(k==2){
        report(n*(n-1)/2);
        for(int i=1;i<=n;++i)for(int j=i+1;j<=n;++j)if(p[i][j])minvert({i,j});
        return;
    }
    for(int i=1;i<=n;++i)for(int j=i+1;j<=n;++j){
        deg[i]+=p[i][j];
        deg[j]+=p[i][j];
    }
    vector<int> vc;
    for(int i=1;i<=n;++i)if(deg[i]&1)vc.push_back(i);
    if(k&1){
        for(int i=0;i<vc.size();i+=2)p[vc[i]][vc[i+1]]^=1;
    }
    if(k%4==0){
        report(n*(n-1)/2-m%2);
        if(m&1)p[1][2]^=1;
    }
    else if(k%4==1){
        int tmp=vc.size()/2;
        if(tmp+m&1){
            tmp++;
            if(vc.size()==0){
                tmp+=2;
                p[1][2]^=1;p[2][3]^=1;p[1][3]^=1;
            }
            else{
                int a=vc[0],b=vc[1],c=1;
                while(c==a||c==b)++c;
                if(c<b)swap(b,c);if(b<a)swap(a,b);
                p[a][b]^=1;p[b][c]^=1;p[a][c]^=1;
            }
        }
        report(n*(n-1)/2-tmp);
    }
    else if(k%4==2)report(n*(n-1)/2);
    else if(k%4==3)report(n*(n-1)/2-vc.size()/2);
    for(int i=1;i<=n;++i)deg[i]=0;m=0;vc.clear();
    for(int i=1;i<=n;++i)for(int j=i+1;j<=n;++j){
        deg[i]+=p[i][j];
        deg[j]+=p[i][j];
        m+=p[i][j];
    }
    for(int i=1;i<=n;++i)if(deg[i]&1)vc.push_back(i);
    if(k%2==0){
        for(int T=0;T<vc.size();T+=2){
            vector<int> vg;
            for(int i=1,j=0;i<=n;++i)if(i!=vc[T]&&i!=vc[T+1]){
                ++j;vg.push_back(i);
                if(j==k-1)break;
            }
            vg.push_back(vc[T]);minvert(vg);vg.pop_back();
            vg.push_back(vc[T+1]);minvert(vg);vg.pop_back();
            for(int i=0;i<vg.size();++i){
                if(vg[i]>vc[T])p[vc[T]][vg[i]]^=1;else p[vg[i]][vc[T]]^=1;
                if(vg[i]>vc[T+1])p[vc[T+1]][vg[i]]^=1;else p[vg[i]][vc[T+1]]^=1;
            }
        }
    }
    if(k%4==2&&(m&1)){
        for(int i=1;i<=k+1;++i){
            vector<int> vg;
            for(int j=1;j<=k+1;++j)if(j!=i)vg.push_back(j);
            minvert(vg);
        }
        for(int i=1;i<=k+1;++i)for(int j=i+1;j<=k+1;++j)p[i][j]^=1;
    }
    else if(k%4==3&&(m&1)){
        vector<int> vg;
        for(int i=1;i<=k;++i)vg.push_back(i);
        sim(vg);
    }
    /*for(int i=1;i<=n;++i){
        for(int j=1;j<=i;++j)printf("0 ");
        for(int j=i+1;j<=n;++j)printf("%d ",p[i][j]);
        printf("\n");
    }*/
    for(int i=1;i<n;i+=2){
        vector<int> vr;
        for(int j=i+2;j<=n;++j)if(p[i][j]&&p[i+1][j])vr.push_back(j);
        while(vr.size()>=2){
            int t2=vr.back();vr.pop_back();
            int t1=vr.back();vr.pop_back();
            work(i,t1,i+1,t2);
        }
        vector<int> vt1,vt2;
        for(int j=i+2;j<=n;++j)if(!p[i][j]||!p[i+1][j]){
            if(p[i][j])vt1.push_back(j);
            if(p[i+1][j])vt2.push_back(j);
        }
        while(vt1.size()&&vt2.size()){
            int t1=vt1.back();vt1.pop_back();
            int t2=vt2.back();vt2.pop_back();
            work(i,t1,t2,i+1);
        }
        while(vt1.size()>=2){
            int t2=vt1.back();vt1.pop_back();
            int t1=vt1.back();vt1.pop_back();
            int t3=i+2;while(t3==t1||t3==t2)++t3;
            work(i,t1,t3,t2);
        }
        while(vt2.size()>=2){
            int t2=vt2.back();vt2.pop_back();
            int t1=vt2.back();vt2.pop_back();
            int t3=i+2;while(t3==t1||t3==t2)++t3;
            work(i+1,t1,t3,t2);
        }
        if(vr.size()){
            int t1=vr[0];
            int t2=i+2,t3=i+2;
            while(t2==t1)++t2;
            while(t3==t1||t3==t2)++t3;
            work(i,t1,t2,i+1);
            work(i+1,t1,t3,t2);
        }
    }
}
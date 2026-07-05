#include<bits/stdc++.h>
#include "starmap.h"
using namespace std;
int du[1000005],edge[505][505],ad[505],chg1[505],chg2[505],cntt,P,fz[505],N;
void init(int c, int t){}
void report(int c);
void invert(std::vector<int> s);
void add(int k){
    for(int i=1;i<=k;i++) cout<<ad[i]<<" ";
    cout<<endl<<endl;
    cntt++;if(cntt>P) return;
    vector<int> V;
    for(int i=1;i<=k;i++){
        for(int j=i+1;j<=k;j++){
            edge[ad[i]][ad[j]]^=1;edge[ad[j]][ad[i]]^=1;
        }
        V.push_back(ad[i]);
    }
    for(int i=1;i<=N;i++){
        for(int j=1;j<=N;j++) cout<<edge[i][j]<<" ";
        cout<<endl;
    }cout<<endl;
    invert(V);
}
void modify(int x,int k,int cnt,int n){
    if(cnt==0) return;
    for(int i=1;i<=n;i++) fz[i]=0;
    for(int i=1;i<=cnt;i++) fz[chg1[i]]=fz[chg2[i]]=1;
    int cur=0;
    for(int i=1;i<n;i++){
        if(cur==k-cnt-1) break;
        if(!fz[i]) ad[++cur]=i;
    }
    for(int i=1;i<=cnt;i++) ad[cur+i]=chg1[i];
    ad[n]=x;add(k);
    ad[n]=n;add(k);
    for(int i=1;i<=cnt;i++) ad[cur+i]=chg2[i];
    ad[n]=x;add(k);
    ad[n]=n;add(k);
}
void chgcir(int k,int n){
    if(k==2){
        //cout<<"???"<<edge[n-1][n]<<" "<<edge[n-1][n-2]<<" "<<edge[n][n-2]<<endl;
        if(!edge[n-1][n]) ad[1]=n-1,ad[2]=n,add(k);
        //cout<<ad[1]<<" "<<ad[2]<<endl;
        if(!edge[n-1][n-2]) ad[1]=n-1,ad[2]=n-2,add(k);
        //cout<<ad[1]<<" "<<ad[2]<<endl;
        if(!edge[n][n-2]) ad[1]=n-2,ad[2]=n,add(k);
        return;
    }
    if(k==3) ad[1]=n-1,ad[2]=n,ad[3]=n-2,add(k);
    for(int i=1;i<=k-2;i++) ad[i]=i;
    if(k&1){
        ad[k-1]=n-1,ad[k]=n;add(k);
        ad[k-1]=n-2,ad[k]=n;add(k);
        ad[k-1]=n-1,ad[k]=n-2;add(k);
    }
    ad[k-1]=n-1,ad[k]=n-2;
    for(int i=1;i<=k-2;i++){
        ad[i]=n;add(k);ad[i]=i;
    }
}
void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v){
    cntt=0;P=p;N=n;
    for(int i=1;i<=n;i++) du[i]=0;int ans=0;
    for(int i=0;i<m;i++) du[u[i]]++,du[v[i]]++,edge[u[i]][v[i]]=edge[v[i]][u[i]]=1;
    for(int i=0;i<n;i++) ans+=((n-1-du[i])&1);
    if(k&1) report(n*(n-1)/2-ans/2);
    else report(n*(n-1)/2);int lst=0;
    for(int i=1;i<=n;i++){
        if((n-1-du[i])&1){
            if(!lst){lst=i;continue;}
            if(n&1){
                edge[lst][i]^=1;edge[i][lst]^=1;
            }
            else{
                ad[1]=lst;int cnt=1;
                for(int j=1;j<=n;j++){
                    if(j==lst||j==i) continue;
                    ad[++cnt]=j;
                    if(cnt==k) continue;
                }
                add(k);ad[1]=i;add(k);lst=0;
            }
        } 
    }
    for(int i=1;i<=n-3;i++){
        cout<<i<<endl;
        int cnt1=0,cnt2=0;
        for(int j=i+1;j<=n;j++){
            if(!edge[i][j]){
                if(k==2){ad[1]=i,ad[2]=j,add(k);}
                else{
                    if(cnt1<=cnt2) chg1[++cnt1]=j;
                    else chg2[++cnt2]=j;
                    if(cnt1==cnt2&&cnt1==k-1) modify(i,k,cnt1,n),cnt1=cnt2=0;
                }
                
            }
            
        }
        modify(i,k,cnt2,n);
    }
    if(k==2||edge[n-2][n-1]+edge[n-1][n]+edge[n-2][n]<=1) chgcir(k,n);
}
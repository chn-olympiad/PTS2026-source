#include <bits/stdc++.h>
#include "perm.h"
using namespace std;
const int N = 3e3;
int n,c_,t_;
std::vector<int> p;
int qans[N][N];
int w[N];
queue<int> qn;
void init(int c,int t){
    while(!qn.empty())qn.pop();
    for(int i=1;i<N;i++){
        w[i] = 0;
        for(int j=1;j<N;j++){
            qans[i][j] = 0;
        }
    }
    while(!p.empty())p.pop_back();
}
std::vector<int> perm(int n){
    init(c_,t_);
    // for(int i=0;i<n;i++){
    //     for(int j=i;j<n;j++){
    //         if(i==j)continue;
    //         qans[i+1][j+1] = query(i,j);
    //     }
    // }
    // for(int i=0;i<n;i++){
    //     qans[i+1][i+2] = query(i,i+1);
    // }
    if(n==2){
        p.push_back(0);p.push_back(1);
        qans[2][2] = query(1,1);
        qans[1][1] = query(0,0);
        if(qans[1][1]){
            p[0] = 0;
            p[1] = 1;
        }
        else{
            p[0] = 1;
            p[1] = 0;
        }
        return p;
    }
    for(int i=0;i<=n;i++)p.push_back(-1);
    int l = 1;int r = n;
    while(l<r){
        int mid = (l+r)>>1;
        if(query(l-1,mid-1)){
            r = mid;
        }
        else{
            l = mid+1;
        }
    }
    w[0] = l;
    p[w[0]] = 0;
    // if(qans[1][2]){
    //     if(qans[2][3]){
    //         p[2] = 0;
    //         w[0] = 2;
    //     }
    //     else{
    //         p[1] = 0;
    //         w[0] = 1;
    //     }
    // }
    // else{
    //     for(int i=1;i<=n;i++){
    //         if(qans[i][i+1]){
    //             p[i+1] = 0;
    //             w[0] = i+1;
    //             break;
    //         }
    //     }
    // }
    //cout<<w[0]<<"\n";
    l = w[0];r = w[0];
    int mex = 1;int f = 0;
    for(int i=0;i<n;i++)qn.push(i);
    for(int i=1;i<=n;i++){
        // cout<<l<<" "<<r<<"\n";
        if(l==1 && r==n)break;
        // for(int j=1;j<=n;j++)
        //     cout<<p[i]<<' ';
        // cout<<"\n";
        int ft = 0;
        //if(l!=1)ft = query(0,r-1);
        if(l!=1){
            for(int j=l-1;j>=1;j--){
                int qa;
                qa = query(j-1,r-1);
                if(qa>mex){
                    w[i] = j;
                    mex = qa;
                    int tot = j-1;
                    for(int k=i;k<=mex-1;k++){
                        while(p[tot+1]!=-1)tot++;
                        p[(++tot)] = k;
                        qn.pop();
                    }
                    i = mex-1;
                    l = j;
                    f = 1;
                    break;    
                }
            }
        }
        if(f){
            f = 0;
            continue;
        }
        //if(r!=n)ft = query(l-1,n-1);
        if(r!=n){
            for(int j=r+1;j<=n;j++){
                int qa;
                qa = query(l-1,j-1);
                //cout<<l<<" "<<r<<endl;
                if(qa>mex){
                    w[i] = j;
                    mex = qa;
                    int tot = j+1;
                    for(int k=i;k<mex;k++){
                        while(p[tot-1]!=-1)tot--;
                        p[(--tot)] = k;
                        qn.pop();
                    }
                    i = mex-1;
                    r = j;
                    break;
                }
            }
        }
    }
    for(int i=1;i<=n;i++){
        if(p[i] == -1){
            p[i] = qn.front();
            qn.pop();
        }
    }
    std::vector<int> ansp;
    for(int i=1;i<=n;i++){
        ansp.push_back(p[i]);
    }
    //for(int i=1;i<=n;i++)cout<<ansp[i-1]<<' ';
    //cout<<endl;
    return ansp;
}
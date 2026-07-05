#ifndef PERM_H
#define PERM_H
#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
int c,T,a[30005];
int query(int l, int r);
void init(int col,int t){
    T=t;
    c=col;
}
struct Node{
    int id,t;
    bool friend operator<(Node a,Node b){
        if(a.t!=b.t)return a.t<b.t;
        return a.id>b.id;
    }
};
vector<int> perm(int n){
    vector<int>ve;
    for(int i=0;i<=n;i++)a[i]=-1;
    if(c==9||c==10){
        int tmp=0,la=1;
        a[0]=0;
        for(int i=1;i<n;i++){
            int u=query(0,i);
            if(u==la)continue;
            a[i]=la;
            la++;
            while(la<u){
                if(a[tmp]!=-1){tmp++;continue;}
                a[tmp]=la;
                la++;
                tmp++;
            }
        }
        for(int i=0;i<n;i++)ve.push_back(a[i]);
    }else if(c==11||c==12){
        for(int i=0;i<n-1;i++){
            a[i]=query(i+1,n-1);
            if(a[i]==0)break;
            if(i==n-2)a[n-1]=0;
        }
        for(int i=n-1;i>0;i--){
            if(a[i]!=-1)break;
            a[i]=query(0,i-1);
        }
        for(int i=0;i<n;i++)ve.push_back(a[i]);
    }else{
        priority_queue<Node>q;
        for(int i=0;i<n;i++){
            Node x;
            x.id=i;
            x.t=rand();
            q.push(x);
        }
        for(int i=0;i<n;i++){
            ve.push_back(q.top().id);
            q.pop();
        }
    }
    return ve;
}
#endif
//g++ grader.cpp perm.cpp -o perm -std=gnu++14 -O2 -static
//g++ grader.cpp main.cpp -o perm -std=gnu++14 -O2 -static

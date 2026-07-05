#include "perm.h"
#include<bits/stdc++.h>
const int N=30009;
int q[19][19],c[N],op,ok[N];
void init(int c,int t){
    if(c==9||c==10) op=1;
    return;
}
std::vector<int> perm(int n){
    std::vector<int> p(n,-1e9);
    if(n<=10){
        for(int i=0;i<n;i++)
            for(int j=i;j<n;j++)
                q[i][j]=query(i,j);
        for(int i=0;i<n;i++) p[i]=i;
        do{
            int flag=0;
            for(int i=0;i<n;i++){
                for(int j=0;j<n;j++) c[j]=0;
                int m=0;
                for(int j=i;j<n;j++){
                    c[p[j]]=1;
                    while(c[m]) m++;
                    if(q[i][j]!=m){
                        flag=1;
                        break;
                    }
                }
                if(flag==1) break;
            }
            if(flag==0) return p;
        }while(next_permutation(p.begin(),p.end()));
    }
    else if(op==1){
        ok[0]=1;
        p[0]=0;
        ok[n]=1;
        for(int i=n-2;i>=1;i--){
            int x=query(0,i);
            if(!ok[x]) p[i+1]=x,ok[x]=1;
        }
        int m=0;
        for(int i=1;i<n;i++){
            if(p[i]!=-1e9) continue;
            while(ok[m]) m++;
            p[i]=m;ok[m]=1;
        }
        return p;
    }
    else{
        for(int i=0;i<n;i++) p[i]=i;
        return p;
    }
}

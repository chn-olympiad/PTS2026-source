#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
#define ll long long
const int N=60005;
int pos0;
int pre[N],suf[N],a[N],pos[N],len,vis[N],to;
std::vector<int> ans;
void init(int c, int t){return ;}
inline int get(int l,int r){return query(l-1,r-1);}
std::vector<int> perm(int n){
    for(int i=0;i<=n+1;i++) pre[i]=suf[i]=a[i]=vis[i]=0;
    suf[1]=pre[n]=n; pos0=n;
    for(int i=2;i<=n;i++){
        suf[i]=get(i,n);
        if(suf[i]==0){pos0=i-1; break;}}
    for(int i=pos0;i<=n-1;i++)
        pre[i]=get(1,i);
    
    len=to=0; vis[0]=1;
    int pl=pos0,pr=pos0,L,R,now,nxt;
    while((pl!=1)||(pr!=n)){
        now=min(suf[pl],pre[pr]);
        if(suf[pl]>pre[pr]){        //  expand right
            for(int i=pr+1;i<=n;i++){
                if(pre[i]>pre[i-1]){
                    R=i;
                    break;}
                pos[++len]=i;}
            a[R]=now; vis[now]=1; nxt=min(suf[pl],pre[R]);
            while(to<nxt){
                if(!vis[to]){
                    a[pos[len]]=to; vis[to]=1; len--;}
                to++;}
            pr=R;
        }
        else{
            for(int i=pl-1;i>=1;i--){
                if(suf[i]>suf[i+1]){
                    L=i;
                    break;}
                pos[++len]=i;}
            a[L]=now; vis[now]=1; nxt=min(suf[L],pre[pr]);
            while(to<nxt){
                if(!vis[to]){
                    a[pos[len]]=to; vis[to]=1; len--;}
                to++;}
            pl=L;
        }
    }
    ans.clear(); for(int i=1;i<=n;i++) ans.push_back(a[i]);
    return ans;}


/*

g++ grader.cpp perm.cpp -o perm.exe -std=gnu++14 -O2 -static
./perm.exe

*/
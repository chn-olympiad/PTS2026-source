#include"perm.h"
#include<bits/stdc++.h>
using namespace std;
void init(int sid,int t){}
const int N=3e4+5;
int p[N],pid,pre[N],suf[N],top;
bool used[N];
pair<int,int> id[N];
int Find(){
    while(used[top]) --top;
    return used[top]=1,top;
}
vector<int> perm(int n){
    top=n-1,pid=0;
    for(int i=0;i<n;++i) pre[i]=suf[i]=used[i]=0;
    for(int i=0;i<n-1;++i){
        pre[i]=query(i+1,n-1);
        if(!pre[i]) break;
    }
    for(int i=n-1;i;--i){
        if(pre[i-1]) break;
        suf[i]=query(0,i-1);
    }
    for(int i=0;i<n;++i){
        // fprintf(stderr,"pre[%d] = %d\n",i,pre[i]);
        if(i==0||pre[i]!=pre[i-1]) used[p[i]=pre[i]]=1;
        else if(pre[i]) id[pid++]={pre[i],i};
    }
    for(int i=n-1;i>=0;--i){
        // fprintf(stderr,"suf[%d] = %d\n",i,suf[i]);
        if(i==n-1||suf[i]!=suf[i+1]) used[p[i]=suf[i]]=1;
        else if(suf[i]) id[pid++]={suf[i],i};
    }
    sort(id,id+pid,greater<pair<int,int>>());
    for(int i=0;i<pid;++i){
        // fprintf(stderr,"%d %d\n",id[i].first,id[i].second);
        p[id[i].second]=Find();
    }
    // for(int i=0;i<n;++i) fprintf(stderr,"%d%c",p[i]," \n"[i==n-1]);
    return vector<int>(p,p+n);
}
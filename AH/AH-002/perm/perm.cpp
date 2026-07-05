#include "perm.h"
#include<cstdio>
#include<queue>
using namespace std;
const int N=3e4+5;
int r[N],w[N];
bool vis[N];
void init(int c, int t) {return;}
vector<int> perm(int n){
    for(int i=0;i<n;++i) vis[i]=0,w[i]=-1;
    r[n-1]=n;
    int id=0;
    for(int i=n-2;i>=0;i--){
        r[i]=query(0,i);
        if(!r[i]){id=i+1;break;}
    }
    int L=id,R=id;
    w[0]=id;
    queue<int> has;
    int ln=-1;
    for(int i=1;i<n;++i){
        if(vis[i]) continue;
        if(r[R]>i){
            L--;
            while(L>0&&(ln=query(L,n-1))==i) has.push(L),L--;
            if(!L) ln=r[n-1];
            w[i]=L;
            for(int j=i+1;j<min(ln,r[R]);++j) vis[j]=1,w[j]=has.front(),has.pop();
        }
        else{
            R++;
            int lst=0;
            while(R<n&&r[R]==i) has.push(R),R++;
            w[i]=R;
            if(ln==-1) ln=query(L,n-1);
            for(int j=i+1;j<min(ln,r[R]);++j) vis[j]=1,w[j]=has.front(),has.pop();
        }
    }
    // printf("%d %d %d\n",L,R,(int)has.size());
    vector<int> res(n);
    for(int i=0;i<n;++i) res[w[i]]=i; 
    // for(int i=0;i<n;++i) printf("%d ",res[i]);
    return res;
}

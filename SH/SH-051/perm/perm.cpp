#include "perm.h"
#include<set>
#include<cstring>
int qryl[30010],qryr[30010];
int demandl[30010],demandr[30010];
struct p{
    int l,r;
};
void init(int c, int t) {
    return;
}

std::vector<int> perm(int n) {
    //find zero
    std::vector<int> ans(n,-1);
    memset(qryl,0,sizeof(int)*(n+4));
    memset(qryr,0,sizeof(int)*(n+4));
    memset(demandl,0,sizeof(int)*(n+4));
    memset(demandr,0,sizeof(int)*(n+4));
    int zero=0;
    int l=0,r=n-1;
    while(l!=r){
        int mid=(l+r)>>1;
        int tmp=query(0,mid);
        if(tmp>0){
            qryl[mid]=tmp;
            r=mid;
        }else{
            l=mid+1;
        }
    }
    zero=l;
    ans[zero]=0;
    for(int i=l+1;i<n;i++){
        if(!qryl[i])qryl[i]=query(0,i);
    }
    for(int i=l,old=0,lastpos=0;i<n;old=qryl[i],i++){
        if(qryl[i]!=old){
            ans[i]=old;
            demandl[old]=demandr[old]=-1;
            for(int j=0;j<=qryl[i];j++){
                demandl[j]=i;
            }
            lastpos=qryl[i]+1;
        }
    }

    for(int i=l;i>-1;i--){
        qryr[i]=query(i,n-1);
    }
    for(int i=l,old=0,lastpos=0;i>-1;old=qryr[i],i--){
        if(qryr[i]!=old){
            ans[i]=old;
            demandl[old]=demandr[old]=-1;
            for(int j=lastpos;j<=qryr[i];j++){
                demandr[j]=i;
            }
            lastpos=qryr[i]+1;
        }
    }
    for(int i=l,old=0;i<n;old=qryl[i],i++){
        if(qryr[i]!=old){
            demandl[old]=demandr[old]=-1;
        }
    }
    for(int i=l,old=0;i>-1;old=qryr[i],i--){
        if(qryr[i]!=old){
            demandl[old]=demandr[old]=-1;
        }
    }
    int lastl=zero,lastr=zero-1;
    std::set<int> s;
    s.clear();
    for(int i=1;i<n;i++){
        if(demandl[i]!=-1){
            for(int j=lastr+1;j<=demandl[i]&&j<n;j++){
                if(ans[j]==-1)s.insert(j);
            }
            for(int j=lastl-1;j>=demandr[i]&&j>-1;j--){
                if(ans[j]==-1)s.insert(j);
            }
            ans[*s.begin()]=i;
            s.erase(s.begin());
        }
    }
    return ans;
}

#include "perm.h"
#include <bits/stdc++.h>
using namespace std;

int C,T;
int ans[30009];
int nbl=-1,nbr=-1;
void init(int c, int t) {
    C=c;T=t;
    return;
}

void insetFi(int fi){
    for(int i=nbl+1;i<nbr;i++){
        if(ans[i]==-1){
            ans[i]=fi;
            return;
        }
    }
}

vector<int> perm(int n) {
    for(int i=0;i<n;i++){
        ans[i]=-1;
    }
    for(int fi=0;fi<n;fi++){
        if(fi==0){
            int i=0,pd=(n-1)>>1,j=n-1;
            while(i!=j){
                if(j-i==1){
                    if(query(i,i)>0){
                        j=i;
                    }else{
                        i=j;
                    }
                }else{
                    int q1=query(i,pd);
                    if(q1>0){
                        j=pd;
                        pd=(i+j)>>1;
                    }else{
                        i=pd+1;
                        pd=(i+j)>>1;
                    }
                }
                
            }
            ans[i]=0;
            nbl=i;nbr=i;
        }else{
            if(nbl!=nbr){
                int qin=query(nbl,nbr);
                if(qin>fi){
                    for(int cfi=fi;cfi<qin;cfi++){
                        insetFi(cfi);
                    }
                    fi=qin-1;
                    continue;
                }
            }

            if(query(0,nbr)>fi){
                int qli=0,qlj=nbl-1,pd=(nbl-1)>>1;
                while(qli!=qlj){
                    if(qlj-qli==1){
                        if(query(qlj,nbr)>fi){
                            qli=qlj;
                        }else{
                            qlj=qli;
                        }
                    }else{
                        if(query(pd,nbr)>fi){
                            qli=pd;
                            pd=(qli+qlj)>>1;
                        }else{
                            qlj=pd-1;
                            pd=(qli+qlj)>>1;
                        }
                    }
                    
                }
                ans[qli]=fi;
                if(qli<nbl)nbl=qli;
                if(qli>nbr)nbr=qli;
            }else{
                int qli=nbr+1,qlj=n-1,pd=(qli+qlj)>>1;
                while(qli!=qlj){
                    if(qlj-qli==1){
                        if(query(nbl,qli)>fi){
                            qlj=qli;
                        }else{
                            qli=qlj;
                        }
                    }else{
                        if(query(nbl,pd)>fi){
                            qlj=pd;
                            pd=(qli+qlj)>>1;
                        }else{
                            qli=pd+1;
                            pd=(qli+qlj)>>1;
                        }
                    }
                    
                }
                ans[qli]=fi;
                if(qli<nbl)nbl=qli;
                if(qli>nbr)nbr=qli;
            } 
        }
    }
    vector<int> r;
    for(int i=0;i<n;i++){
        r.push_back(ans[i]);
    }
    return r;
}

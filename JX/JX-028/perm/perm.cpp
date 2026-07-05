#include "perm.h"
void init(int c,int t){
    return ;
}
std::vector<int> perm(int n){
    int ol,lr;
    int l,r,find;
    int cnt=1;
    int p0;
    lr=n-1;
    ol=0;
    std::vector<int> a(n);
    bool flg[30004];
    for(int i=0;i<n;i++){
        a[i]=-1;
        flg[i]=0;
    }
    //********************************
    l=0;
    r=n-1;
    find=0;
    while(l<r){
        int mid=(l+r+1)/2;
        if(query(mid,r)>find){
            l=mid;
        }else{
            r=mid-1;
        }
    }
    p0=l;
    a[p0]=0;
    //*******************************
    
    lr=ol=p0;int time=0;
    while(cnt<n-1&&time<=n){
        time++;
        //%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
        l=0;
        r=ol;
        find=cnt;
        int sj=0;
        while(l<r){
            int mid=(l+r+1)/2;
            if(query(mid,lr)>find){
                l=mid;
            }else{
                r=mid-1;
            }
        }
        int fl=l;
        if(query(fl,lr)>find){
            sj=1;
        }
        l=lr;
        r=n-1;
        while(l<r){
            int mid=(l+r)/2;
            if(query(ol,mid)>find){
                r=mid;
            }else{
                l=mid+1;
            }
        }
        int fr=l;
        // std::cout<<"^"<<fl<<" "<<fr<<" "<<sj<<std::endl;
        // %%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
        if(sj){
            // std::cout<<"("<<std::endl;
            a[fl]=cnt;
            ol=fl;
            flg[cnt]=1;
        }else{
            // std::cout<<")"<<std::endl;
            a[fr]=cnt;
            lr=fr;
            flg[cnt]=1;
        }
        int asdfghjkl=query(ol,lr);
        int pt=ol+1;
        for(int i=cnt+1;i<asdfghjkl;i++){
            while(a[pt]!=-1){
                pt++;
            }
            a[pt]=i;
        }
        cnt=asdfghjkl;
        // std::cout<<"@"<<ol<<" "<<lr<<cnt<<std::endl;
    }
    int pt=1;
    for(int i=0;i<n;i++){
        if(a[i]==-1){
            while(flg[pt]!=0){
                pt++;
            }
            a[i]=pt;
            flg[pt]=1;
        }
    }
    // for(int i=0;i<n;i++){
    //     std::cout<<a[i]<<" ";
    // }
    // std::cout<<std::endl;
    return a;
}
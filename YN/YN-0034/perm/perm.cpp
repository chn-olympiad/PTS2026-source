#include "perm.h"
#include <set>
void init(int c,int t)
{
    return ;
}
std::vector<int>perm(int n)
{
    const int N = 3e4;
    int a[N];
    int cc=0;
    int cnt=-1;
    int k=0;
    std::vector<int>w;
    std::vector<int>v;
    bool mark[N];
    for(int i=0;i<n;i++){
        for(int j=i;j<n;j++){
            cc=query(i,j);
            if(j==n-1&&i!=0){
                v.push_back(cc);
            }
            if(j==n-2&&i==1){
                k=cc;
            }
        }
    }
    v.push_back(k);
    for(int i=0;i<n;i++){

        mark[v[i]]=1;
    }
    for(int i=0;i<n;i++){
        if(!mark[i]){
            w.push_back(i);
        }
    }
//    for(auto i : w)std::cout<<i<<" ";
//    std::cout<<std::endl;
    int fc=-1;
    int sum[N]={};
    for(int i=0;i<n;i++){
        sum[v[i]]++;
        if(sum[v[i]]>1){
            v[i]=w[++fc];
        }
    }
    return v;
//    std::set<int>s;
//    int k=0;
//    int cc=0;
//    int m=-1;
//    for(int i=0;i<n;i++){
//        a[i]=1e9;
//    }
//    for(int i=n-1;i>=0;i--){
//        cc=query(0,i);
////        std::cout<<cc<<std::endl;
//        if(s.find(cc)!=s.end()){
//            a[i+1]=1e9;
//        }
//        else{
//            s.insert(cc);
//            a[i+1]=cc;
//        }
//    }
//    for(int i=1;i<n;i++){
//        for(int j=i;j<n;j++){
//            cc=query(i,j);
//            if(s.find(cc)==s.end()){
//                a[i-1]=cc;
//                s.insert(cc);
//            }
//        }
//    }
//    bool flag[N];
//    std::vector<int>vc;
//    for(auto i : s){
//        flag[i]=1;
//    }
//    for(int i=0;i<n;i++){
//        if(!flag[i]){
//            vc.push_back(i);
//        }
//    }
//    int fc=-1;
//    std::vector<int>v;
//    for(int i=0;i<n;i++){
//        if(a[i]==1e9){
//            v.push_back(vc[++fc]);
//        }
//        else{
//            v.push_back(a[i]);
//        }
//    }
//    return v;
}

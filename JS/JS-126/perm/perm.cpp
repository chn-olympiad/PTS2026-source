#include"perm.h"
typedef long long ll;
void init(int c,int t){
    return;
}
std::vector<int> perm(int n){
    int l=0,r=n-1,mid,pt,tmp,lst,lsti,lm[n+5]={0},rm[n+5]={0},num[n+5]={0};
    std::vector<int>ans;
    for(int i=1;i<=n;i++) ans.push_back(0);
    while(l<=r){
        mid=(l+r)/2;
        tmp=query(l,mid);
        if(l) lm[l-1]=std::max(lm[l-1],tmp);
        rm[mid+1]=std::max(rm[mid+1],tmp);
        if(tmp==0) l=mid+1;
        else{
            pt=mid;
            r=mid-1;
        }
    }
    ans[pt]=0;
    ans[n-1]=query(0,n-2);
    ans[0]=query(1,n-1);
    num[0]=num[ans[n-1]]=num[ans[0]]=1;
    lst=query(pt,n-1);
    for(int i=pt-1;i>=1;i--){
        tmp=query(i,n-1);
        if(tmp!=lst){
            ans[i]=lst;
            lm[i-1]=std::max(lm[i-1],tmp);
            num[lst]=1;
        }
        lst=tmp;
    }
    lst=query(0,pt);
    for(int i=pt+1;i<n-1;i++){
        tmp=query(0,i);
        if(tmp!=lst){
            ans[i]=lst;
            rm[i+1]=std::max(rm[i+1],tmp);
            num[lst]=1;
        }
        lst=tmp;
    }
    for(int i=n-1;i>=0;i--){
        lm[i]=std::max(lm[i],lm[i+1]);
    }
    for(int i=1;i<n;i++){
        rm[i]=std::max(rm[i],rm[i-1]);
    }
    for(int i=0;i<n;i++){
        if(ans[i]==0&&i!=pt){
            tmp=std::max(lm[i],rm[i]);
            while(num[tmp]==1) tmp++;
            num[tmp]=1;
            ans[i]=tmp++;
        }
    }
    return ans;
}

#include "perm.h"
const int N=3e4+5;
int pre[N],suf[N],h[N],a[N],b[N];
void init(int c, int t) {
    return;
}
std::vector<int> perm(int n) {
    pre[n-1]=0;suf[0]=0;int p=n-1;
    for(int i=0;i<n;i++) h[i]=0;
    for(int i=0;i<n-1;i++){
        pre[i]=query(i+1,n-1);h[pre[i]]=1;
        if(!pre[i]){p=i;break;}
    }
    for(int i=p+1;i<n;i++) suf[i]=query(0,i-1),h[suf[i]]=1;
    int pos=1;a[0]=pre[0];
    for(int i=p-1;i>=1;i--){
        if(pre[i]!=pre[i-1]) a[i]=pre[i];
        else{
            pos=std::max(pos,pre[i-1]+1);
            while(h[pos]) pos++;
            a[i]=pos;
        }
        h[a[i]]=1;
    }
    a[p]=0;a[n-1]=suf[n-1];pos=1;
    for(int i=p+1;i<n-1;i++){
        if(suf[i]!=suf[i+1]) a[i]=suf[i];
        else{
            pos=std::max(pos,suf[i+1]+1);
            while(h[pos]) pos++;
            a[i]=pos;
        }
        h[a[i]]=1;
    }
    std::vector<int> ans;
    for(int i=0;i<n;i++) ans.push_back(a[i]);
    return ans;
}

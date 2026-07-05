#include "perm.h"
const int N=3e4;
int pr[N+5],su[N+5];
void init(int c, int t) {    
    return;
}
inline int getpr(int i){
    if(pr[i]!=-1)return pr[i];
    else return pr[i]=query(0,i);
}
inline int getsu(int i,int n){
    if(su[i]!=-1)return su[i];
    else return su[i]=query(i,n-1); 
}
int res[N+5],ue[N+5],fa[N+5];
int find(int x){return (x==fa[x]?x:(fa[x]=find(fa[x])));}
std::vector<int> perm(int n) {
    for(int i=0;i<n;i++)pr[i]=su[i]=res[i]=-1,ue[i]=0,fa[i+1]=i+1;
    pr[n-1]=su[0]=n;
    int p;
    for(p=n-1;p>=0;p--){
        if(getpr(p)==0){
            p++;
            res[p]=0;ue[0]=1;
            break;
        }
    }
    for(int i=p;i>=0;i--)getsu(i,n);
    for(int i=p+1;i<n;i++)if(getpr(i-1)<getpr(i))res[i]=pr[i-1],ue[pr[i-1]]=1;
    for(int i=p-1;i>=0;i--)if(getsu(i,n)>getsu(i+1,n))res[i]=su[i+1],ue[su[i+1]]=1;
    for(int i=0;i<n;i++)if(res[i]!=-1)fa[i+1]=i;
    for(int i=p,lst=-1;i<n;i++){
        while(lst+1<=pr[i]){
            lst++;
            if(!ue[lst]){
                int pos=find(i+1)-1;
                ue[lst]=1;res[pos]=lst;
                fa[pos+1]=pos;
            }
        }
    }
    std::vector<int> ans(n,0);
    for(int i=0;i<n;i++)ans[i]=res[i];
    return ans;
}

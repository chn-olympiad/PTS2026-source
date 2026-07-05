#include "perm.h"
#include<bits/stdc++.h>
#define ll long long
#define getchar getchar_unlocked
#define putchar putchar_unlocked
using namespace std;
namespace IO{
    inline ll read(){
        ll res=0;
        bool flg=true;
        char c=getchar();
        while(c<'0'||'9'<c){
            if(c=='-') flg=false;
            c=getchar();
        }
        while('0'<=c&&c<='9'){
            res=(res<<3)+(res<<1)+(c&15);
            c=getchar();
        }return flg?res:-res;
    }
    inline void print(ll num){
        if(num>9) print(num/10);
        putchar('0'+num%10);
        return;
    }
    inline void write(ll num){
        if(num<0) putchar('-'),num=-num;
        print(num);
        putchar('\n');
        return;
    }
}
using namespace IO;
const int kMaxN=3e4+5;
int n,idx,xb[kMaxN],cnt;
vector<int> ans;
// int query(int l,int r){
//     return 0;
// }
inline int qu(int l,int r){
    if(l>r) swap(l,r);
    return query(l,r);
}
void init(int c, int t){
    idx=c;
    return;
}
inline void clczero(){
    int l=0,r=n-1,mid,tmp;
    while(l<r){
        mid=(l+r)>>1;
        tmp=query(l,mid);
        if(tmp==0) l=mid+1;
        else r=mid;
    }
    xb[0]=l;
    return;
}
inline void clcone(){
    int l,r,mid,tmp;
    if(xb[0]==0) l=1,r=n-1;
    else if(xb[0]==n-1) l=0,r=n-2;
    else{
        tmp=query(0,xb[0]);
        if(tmp==1) l=xb[0]+1,r=n-1;
        else l=0,r=xb[0]-1;
    }
    if(xb[0]<l){
        while(l<r){
            mid=(l+r)>>1;
            tmp=query(xb[0],mid);
            if(tmp==1) l=mid+1;
            else r=mid;
        }
    }
    else{
        while(l<r){
            mid=(l+r)>>1;
            tmp=query(mid,xb[0]);
            if(tmp==1) r=mid-1;
            else l=mid;
        }
    }
    xb[1]=l;
    return;
}
inline void Solve(){
    cnt=2;
    int i,tmp,L,R;
    if(xb[0]<xb[1]) L=xb[0],R=xb[1];
    else L=xb[1],R=xb[0];
    if(R-L>1){
        tmp=qu(L,R);
        for(i=L+1;cnt<tmp&&i<R;++i){
            if(ans[i]!=-1) continue;
            xb[cnt]=i;
            ans[i]=cnt;
            ++cnt;
        }
    }
    while(0<L||R<n-1){
        
    }
}
vector<int> perm(int abc){
    int i;
    n=abc;
    ans.resize(n);
    for(i=0;i<n;++i) ans[i]=-1,xb[i]=-1;
    clczero();
    ans[xb[0]]=0;
    clcone();
    ans[xb[1]]=1;
    Solve();
    return ans;

    // return std::vector<int>{4, 2, 5, 3, 0, 1};
}
// int main(){

//     return 0;
// }

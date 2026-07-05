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
int n,idx,xb[kMaxN];
int cnt,L,R;
// int pre[kMaxN],nxt[kMaxN];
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
inline void Solve(){
    cnt=1;
    L=xb[0],R=xb[0];
    int i,tmp,czs;
    bool flg;
    while(0<L||R<n-1){
        // cerr<<L<<' '<<R<<' '<<cnt<<'\n';
        flg=true;
        czs=-1;
        if(0<L&&R<n-1){
            czs=query(0,R);
            if(czs==cnt) flg=false;
        }
        if(0==L) flg=false;
        if(flg){
            flg=false;
            for(i=L-1;i>0;--i){
                tmp=query(i,R);
                if(tmp!=cnt){
                    flg=true;
                    break;
                }
            }
            if(flg){
                ans[i]=cnt;
                xb[cnt]=i;
                ++cnt;
                L=i;
                for(++i;i<R&&cnt<tmp;++i){
                    if(ans[i]!=-1) continue;
                    ans[i]=cnt;
                    xb[cnt]=i;
                    ++cnt;
                }
            }
            else{
                if(czs!=-1){
                    ans[0]=cnt;
                    xb[cnt]=0;
                    ++cnt;
                    L=0;
                    for(++i;i<R&&cnt<czs;++i){
                        if(ans[i]!=-1) continue;
                        ans[i]=cnt;
                        xb[cnt]=i;
                        ++cnt;
                    }
                }
                else{
                    ans[0]=cnt;
                    xb[cnt]=0;
                    ++cnt;
                    L=0;
                    break;
                }
            }
        }
        else{
            flg=false;
            for(i=R+1;i<n-1;++i){
                tmp=query(L,i);
                if(tmp!=cnt){
                    flg=true;
                    break;
                }
            }
            if(flg){
                ans[i]=cnt;
                xb[cnt]=i;
                ++cnt;
                R=i;
                for(--i;i>L&&cnt<tmp;--i){
                    if(ans[i]!=-1) continue;
                    ans[i]=cnt;
                    xb[cnt]=i;
                    ++cnt;
                }
            }
            else{
                if(czs!=-1){
                    ans[n-1]=cnt;
                    xb[cnt]=n-1;
                    ++cnt;
                    R=n-1;
                    czs=query(L,R);
                    for(--i;i>L&&cnt<czs;--i){
                        if(ans[i]!=-1) continue;
                        ans[i]=cnt;
                        xb[cnt]=i;
                        ++cnt;
                    }
                }
                else{
                    ans[n-1]=cnt;
                    xb[cnt]=n-1;
                    ++cnt;
                    R=n-1;
                    break;
                }
            }
        }
    }
    for(i=0;i<n;++i){
        if(ans[i]!=-1) continue;
        ans[i]=cnt;
        xb[cnt]=i;
        ++cnt;
    }return;
}
vector<int> perm(int abc){
    int i;
    n=abc;
    ans.resize(n);
    for(i=0;i<n;++i) ans[i]=-1,xb[i]=-1;
    clczero();
    ans[xb[0]]=0;
    Solve();
    // cerr<<"\n\n";
    // cerr<<"ANS : ";
    // for(i=0;i<n;++i) cerr<<ans[i]<<' ';
    // cerr<<'\n';
    return ans;

    // return std::vector<int>{4, 2, 5, 3, 0, 1};
}
// int main(){
//
//     return 0;
// }

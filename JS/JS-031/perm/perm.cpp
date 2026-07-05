#include<bits/stdc++.h>
#include"perm.h"
#define inf 0x3f3f3f3f
#define ll long long
#define rst(a,x) memset(a,x,sizeof(a))
#define cmin(a,b) a=min(a,b)
#define cmax(a,b) a=max(a,b)
#define ls p<<1
#define rs p<<1|1
#define lowbit(x) ((x)&-(x))
#define pb push_back
#define btp __builtin_popcount

using namespace std;

void init(int c,int t){
    return ;
}

const int N(3e4+5);

int Lv[N],Rv[N],n,a[N],b[N],stk[N];

vector <int> perm(int _n){
    n=_n;
    for(int i=1;i<=n;i++) Lv[i]=Rv[i]=a[i]=0;
    Lv[n]=n;
    Rv[1]=n;
    int p0=-1;
    for(int i=n-1;i;i--){
        Lv[i]=query(0,i-1);
        if(!Lv[i]){
            p0=i+1;
            break;
        }
    }
    for(int i=2;i<=p0;i++){
        Rv[i]=query(i-1,n-1);
    }
    int tot=0;
    for(int i=p0+1;i<=n;i++){
        if(Lv[i]!=Lv[i-1]){
            a[i]=Lv[i-1];
            b[++tot]=i;
        }
    }
    for(int i=p0-1;i;i--){
        if(Rv[i]!=Rv[i+1]){
            a[i]=Rv[i+1];
            b[++tot]=i;
        }
    }
    sort(b+1,b+tot+1,[&](int x,int y){
        return a[x]<a[y];
    });
    int tp=0,L=p0,R=p0;
    b[tot+1]=0;
    a[0]=n;
    for(int i=1;i<=tot;i++){
        int p=b[i];
        if(p>R){
            for(int j=R+1;j<p;j++){
                stk[++tp]=j;
            }
            R=p;
        }else{
            for(int j=L-1;j>p;j--){
                stk[++tp]=j;
            }
            L=p;
        }
        for(int j=a[p]+1;j<a[b[i+1]];j++){
            assert(tp);
            a[stk[tp--]]=j;
        }
    }
    vector <int> ans;
    for(int i=1;i<=n;i++) ans.pb(a[i]);
    // for(int i=1;i<=n;i++) cout<<a[i]<<' ';cout<<'\n';
    return ans;
}

// signed main(){
//     freopen(".in","r",stdin);
//     freopen(".out","w",stdout);
//     ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);



//     return 0;
// }
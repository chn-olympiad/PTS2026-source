#include "perm.h"
#include<bits/stdc++.h>
#define For(i,il,ir) for(int i=(il);i<=(ir);i++)
#define Rof(i,ir,il) for(int i=(ir);i>=(il);i--)
using namespace std;
const int maxn_tg=3e4+10;
typedef pair<int,int> pii_tg;

map<pii_tg,int> mp_tg;
void init(int c, int t) {
    return;
}

// int query(int l,int r){
//     cout<<l+1<<' '<<r+1<<endl;
//     int x;cin>>x;
//     return x;
// }

int ask(int l,int r,int n){
    if(l==1 && r==n) return n+1;
    pii_tg tmp=make_pair(l,r);
    if(mp_tg.count(tmp)) return mp_tg[tmp];
    else return mp_tg[tmp]=query(l-1,r-1);
}
int p_tg[maxn_tg];
int a_tg[maxn_tg],tot_tg;
vector<int> res_tg;
std::vector<int> perm(int n)
{
    mp_tg.clear(); res_tg.clear(); tot_tg=0;

    int L=1,R=n;
    while(L<R){
        int mid=(L+R>>1);
        if(ask(L,mid,n)) R=mid;
        else L=mid+1;
    }
    p_tg[L]=0;

    int val=1;
    while(val<=n-1)
    {
        bool flag;//0:left 1:right
        if(L==1) flag=1;
        else if(R==n) flag=0;
        else if(ask(1,R,n)>val) flag=0;
        else flag=1;

        if(flag==0){
            while(L>1){
                L--;
                int tmp=ask(L,R,n);
                if(tmp>val){
                    p_tg[L]=val;
                    For(i,val+1,tmp-1) p_tg[a_tg[tot_tg--]]=i;
                    val=tmp;
                    break;
                }else a_tg[++tot_tg]=L;
            }
        }else{
            while(R<n){
                R++;
                int tmp=ask(L,R,n);
                if(tmp>val){
                    p_tg[R]=val;
                    For(i,val+1,tmp-1) p_tg[a_tg[tot_tg--]]=i;
                    val=tmp;
                    break;
                }else a_tg[++tot_tg]=R;
            }
        }
    }
    For(i,1,n) res_tg.push_back(p_tg[i]);
    return res_tg;
}
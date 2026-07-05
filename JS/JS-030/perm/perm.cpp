#include<bits/stdc++.h>
#include"perm.h"
using namespace std;
#define ll long long
#define ul unsigned 
#define ull unsigned ll
#define db double
#define ldb longd db
#define fi first
#define se second
#define mp make_pair
#define pii pair<int,int>
#define pbI push_back
#define lowbit(x) ((x)&(-x))
#define ppc __builtin_popcount
#define mdI int mid=(l+r)>>1
#define rep(a,b,c) for(signed a=b;a<=c;a++)
#define vep(a,b,c) for(signed a=b;a>=c;a--)
#define inf 1000000000
#define MAXN 30010
#define MOD 998244353
#define gc getchar
//int FL;
//void zini(){FL=clock();}
//void zeit(){cerr<<(clock()-FL)*1.0/CLOCKS_PER_SEC<<endl;}
int qread(){
    char o=gc();int f=1,x=0;
    for(;!isdigit(o);o=gc())if(o=='-')f=-1;
    for(;isdigit(o);o=gc())x=x*10+o-'0';
    return f*x;
}
void chmi(int&x,int y){x=min(x,y);}
void chmx(int&x,int y){x=max(x,y);}
void chmd(int&x,int y){x+=y;if(x>=MOD)x-=MOD;}
void chmd(ll&x,ll y){x+=y;if(x>=MOD)x-=MOD;}
bool FLA;
bool FLB;
void init(int c,int t){
    //cerr<<((&FLB)-(&FLA))/1024.0/1024<<endl;//try to delete it
    return;
}
int n;
unordered_map<int,int>um[MAXN];
int que(int l,int r){
    if(l==0&&r==(n-1))return n;
    if(um[l].find(r)!=um[l].end())return um[l][r];
    return um[l][r]=query(l,r);
}
int ans[MAXN];
set<int>S;
vector<int>perm(int N){
    n=N;
    rep(i,0,n-1)S.insert(i);
    int L=-1,R=0;bool dir=0;//dir0 left
    vep(i,n-2,0){
        if(!que(0,i)){
            L=R=i+1;dir=(que(0,L)==1);ans[L]=0;S.erase(L);break;
        }
    }
    if(L==-1){
        L=0,R=0;dir=1;ans[L]=0;S.erase(L);
    }
    int lim=1;
    while(lim<n){
        if(!dir){
            assert(L);
            L--;
            if(que(L,n-1)>lim){
                ans[L]=lim;S.erase(L);
                while(que(0,R)>lim&&que(L,n-1)>lim){
                    if(lim!=ans[L]){
                        auto p=*S.lower_bound(L);
                        assert(p<=R);
                        S.erase(p);
                        ans[p]=lim;
                    }
                    /*lim bel [L,R]*/
                    lim++;
                }
                if(que(L,n-1)==lim){continue;}
                else{
                    dir^=1;
                }
            }
        }
        else{
            assert(L<n-1);
            R++;
            if(que(0,R)>lim){
                ans[R]=lim;S.erase(R);
                while(que(0,R)>lim&&que(L,n-1)>lim){
                    if(lim!=ans[R]){
                        auto p=*S.lower_bound(L);
                        assert(p<=R);
                        S.erase(p);
                        ans[p]=lim;
                    }
                    /*lim bel [L,R]*/
                    lim++;
                }
                if(que(0,R)==lim){continue;}
                else{
                    dir^=1;
                }
            }
        }
    }
    vector<int>Ans;rep(i,0,n-1)Ans.pbI(ans[i]);
    //rep(i,0,n-1)if(!ans[i])cerr<<i<<endl;
    rep(i,0,n-1)um[i].clear(),ans[i]=0;
    return Ans;
}

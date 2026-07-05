#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
#define fr(i,a,b) for(int i=(a);i<=(b);i++)
#define rf(i,a,b) for(int i=(a);i>=(b);i--)
#define pii pair<int,int>
#define LL long long
#define all(a) (a).begin(),(a).end()
#define FRE(f) freopen(f".in","r",stdin),freopen(f".out","w",stdout)
#ifdef DB
void db(auto&&x,auto&&...y){cout<<x<<",";if constexpr(sizeof...(y))db(y...);}
#define Z(x...) cout<<"#"<<__LINE__<<" "<<#x<<" = ";db(x);cout<<"\n";
#define ZZ(x,l,r) cout<<"#"<<__LINE__<<" "<<#x<<" = ";fr(IT,l,r)cout<<x[IT]<<" ";cout<<"\n";
#else
#define Z(...)
#define ZZ(...)
#define assert(...)
#endif
#define eb emplace_back
const int N=3e4+33; 
#define popcnt __builtin_popcount
typedef vector<int> vint;
typedef double RL;
mt19937 gen(random_device{}());
int C;
void init(int c, int t) {
    C=c;
    return;
}

int n;
// void bt(int i,int l,int r){
//     l(i)=l,r(i)=r;v(i)=-1;
//     if(l==r){return;}
//     int md=(l+r)/2;
//     bt(li,l,md);
//     bt(ri,md+1,r);
// }
// int at[N];
// int q(int i){    
//     assert(!(L<=l(i)&&r(i)<=R));
//     int w=query(min(L,l(i)),max(R,r(i)));
//     return w;
// }
// int find(int v,int i){
//     int w=q(li);
//     fr(vi,v,w-1)at[vi]=max(at[vi],li);
//     at[w]=max(at[w],ri);
//     if(w>v){
//         return find(v,li);
//     }else{
//         return find(v,ri);
//     }
// }
map<pii,int>mp;
int qry(int l,int r){
    if(mp.count({l,r}))return mp[{l,r}];
    return mp[{l,r}]=query(l-1,r-1);
}
static int a[N];
void soA(){
    static int b[N];
    fr(i,1,n){
        b[i]=qry(1,i);
    }
    int x=0;
    vint emp;
    fr(i,1,n){
        emp.eb(i);
        if(b[i]!=x){
            assert(b[i]>x);
            fr(v,x,b[i]-1){
                a[emp.back()]=v;
                emp.pop_back();
            }  
            x=b[i];
        }
        
        ZZ(a,1,n);
    }
     
    // set<int>st;
    // fr(v,0,n-1)st.insert(v);
    // fr(i,1,n)if(a[i]!=-1){
    //     st.erase(a[i]);
    // }
    // fr(i,1,n)if(a[i]==-1){
    //     assert(st.size());
    //     int w=*st.begin();
    //     a[i]=w;
    //     Z(i,w);
    //     st.erase(st.begin());
    // }
    ZZ(a,1,n);
}  
void complete(){
    set<int>st;
    fr(v,0,n-1)st.insert(v);
    fr(i,1,n)if(a[i]!=-1){
        st.erase(a[i]);
    }
    fr(i,1,n)if(a[i]==-1){
        assert(st.size());
        int w=*st.begin();
        a[i]=w;
        Z(i,w);
        st.erase(st.begin());
    }
}
void soBF(){
    const int E=1e2+5;
    static int f[E][E];
    fr(i,1,n){
        fr(j,i,n)f[i][j]=qry(i,j);
    }
    //find 0
    int p0=1;
    while(f[1][p0]==0)p0++;
    a[p0]=0;
    int L=p0,R=p0;
    Z(L,R);
    vint emp;
    int lst=0;
    auto ins=[&](int v){
        assert(emp.size());
        a[emp.back()]=v,emp.pop_back();
    };
    fr(v,1,n-1){
        if(f[L][R]>v){
            continue;
        }
        Z(v,L,R);
        assert(f[L][R]==v);
        int it=-1;
        if(f[1][R]>v){
            it=L;
            while(it>=1&&f[it][R]==v)it--;
            assert(it>=1);
        }else{
            assert(f[L][n]>v);
            it=R;
            while(it<=n&&f[L][it]==v)it++;
        }
        while(it<L)emp.eb(--L);
        if(emp.size()&&emp.back()==it)ins(v);
        while(R<it)emp.eb(++R);
        if(emp.size()&&emp.back()==it)ins(v);

        fr(w,lst+1,v-1){
            assert(emp.size());
            ins(w);
        }   
        lst=v;
    }
    fr(w,lst+1,n-1)ins(w);
    ZZ(a,1,n);
    
}
void soB(){
    int L=1,R=n;
    while(L<R){
        int md=(L+R)/2;
        if(qry(L,md)>0){
            R=md;
        }else{
            L=md+1;
        }
    }
    a[L]=0;
    fr(v,1,n-1){
        //find v
        if(L>1&&(R==n||qry(L-1,R)>v)){
            a[--L]=v;
        }else{
            a[++R]=v;
        }
    }
    complete();
}
void soNN(){
    int L=1,R=n;
    while(L<R){
        int md=(L+R)/2;
        if(qry(L,md)>0){
            R=md;
        }else{
            L=md+1;
        }
    }
    a[L]=0;
    assert(L==R);
    int lst=0;
    vint emp={};
    auto ins=[&](int v){
        assert(emp.size());
        a[emp.back()]=v,emp.pop_back();
    };
    fr(v,1,n-1){
        if(qry(L,R)>v)continue;
        int it=-1;
        if(qry(1,R)>v){
            int l=1,r=L-1;
            while(l<r){
                int md=(l+r)/2;
                if(qry(md+1,R)>v){
                    l=md+1;
                }else{
                    r=md;
                }
            }
            it=l;
        }else{
            int l=R+1,r=n;
            while(l<r){
                int md=(l+r)/2;
                if(qry(L,md)>v){
                    r=md;
                }else{
                    l=md+1;
                }
            }
            it=l;
        }

        while(it<L)emp.eb(--L);
        if(emp.size()&&emp.back()==it)ins(v);
        while(R<it)emp.eb(++R);
        if(emp.size()&&emp.back()==it)ins(v);

        fr(w,lst+1,v-1){
            assert(emp.size());
            ins(w);
        }   
        lst=v;
    }
    fr(w,lst+1,n-1)ins(w);
    assert(emp.empty());
    ZZ(a,1,n);
}
std::vector<int> perm(int nn) {
    mp.clear();
    ::n=nn;
    Z(n);
    fr(i,1,n)a[i]=-1;

    if(C==9||C==10){
        soA();
    }else if(C<=3){
        soBF();
    }else if(C==11||C==12){
        soB();
    }else{
        soNN();
    }
    ZZ(a,1,n);
    vint ans(a+1,a+n+1);
    return ans;
    
    assert(0);
    // fr(v,1,n)at[v]=1;
    // bt(1,1,n);
    // fr(v,0,n-1){

    //     find(v,at[v]);
    // }
    // return;
}

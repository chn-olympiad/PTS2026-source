#include<bits/stdc++.h>
using namespace std;
#define fr(i,a,b) for(int i=(a);i<=(b);i++)
#define rf(i,a,b) for(int i=(a);i>=(b);i--)
#define pii pair<int,int>
#define LL long long
#define FRE(f) freopen(f".in","r",stdin);freopen(f".out","w",stdout);
#ifdef DB
void db(auto&&x,auto&&...y){cerr<<x<<",";if constexpr(sizeof...(y))db(y...);}
#define Z(x...) cerr<<"#"<<__LINE__<<" "<<#x<<" = ";db(x);cerr<<"\n";
#define ZZ(x,l,r) cerr<<"#"<<__LINE__<<" "<<#x<<" = ";fr(IT,l,r)cout<<x[IT]<<" ";cerr<<"\n";
#else
#define Z(...)
#define ZZ(...)
#endif
mt19937 gen(chrono::steady_clock::now().time_since_epoch().count());
int rnd(int l,int r){return gen()%(r-l+1)+l;}
const int N=1e6+33,B=100;
int n,m,a[N],b[N];
void so(){
    cin>>n>>m;
    fr(i,1,n)cin>>a[i];
    fr(i,1,m)cin>>b[i];
    fr(z,0,(1<<n-m)-1){
        static int tmp[N];
        fr(i,1,n)tmp[B+i]=a[i];
        int hd=B+1,tl=B+n;
        fr(i,1,n-m){
            if(z>>i-1&1){
                int x=tmp[tl]^tmp[tl-1];
                tl-=2;
                tmp[--hd]=x;
            }else{
                int x=tmp[hd]^tmp[hd+1];
                hd+=2;
                tmp[++tl]=x;
            }         
        }
        if(equal(tmp+hd,tmp+tl+1,b+1)){
            cout<<"Yes\n";
            fr(i,1,n-m){
                cout<<(z>>i-1&1)+1<<" ";
            }cout<<"\n";
            return;
        }
    }
    cout<<"No\n";
}
signed main(){
    FRE("night");
    int C,T;
    cin>>C>>T;
    while(T--){
        so();
    }
    return 0;
}
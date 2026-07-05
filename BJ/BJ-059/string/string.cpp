#include<bits/stdc++.h>
using namespace std;
#define x first
#define y second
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
const int N=1e6+33;
int n,k;
string a,b;
bool operator<(string a,string b){
    for(int i=0;i<a.length()&&i<b.length();i++){
        if(a[i]!=b[i])return a[i]<b[i];
    }
    return a.length()<b.length();
}
bool ck(string b){
    if(b.find(a)==string::npos)return false;
    int cnt=0,l=b.length();
    fr(i,0,l-1){
        fr(j,i,l-1){
            string sb=b.substr(i,j-i+1);
            assert(sb.length()==j-i+1);
            if(sb<a){   
                cnt++;
            }
        }
    }
    return cnt==k;
}
const int inf=2e9,mx=1e4;
int f[N],ff[N];
pii g[N];

void IMP(){cout<<"Impossible\n";}
bool all0(){
    bool ok=1;
    fr(i,0,n-1)ok&=(a[i]=='0');
    return ok;
}
void so0(){
    fr(j,1,mx){
        ff[j]=0;
        fr(l,1,min(n-1,j)){
            ff[j]+=(j-l+1);            
        }
    }
    fr(i,0,k)f[i]=inf,g[i]={-2,-2};
    int bs=n*(n+1)/2-1;
    assert(ff[n]==bs);
    fr(i,n,mx){
        if(ff[i]>k)continue;
        f[ff[i]]=i;
        g[ff[i]]={i,0};
    }
    fr(i,bs,k){
        for(int j=1;j<=mx;j++){
            int t=j*(j+1)/2;            
            if(j>=n)t=ff[j];
            if(i+t>k)break;
            if(f[i+t]>f[i]+j+1){
                f[i+t]=f[i]+j+1;
                g[i+t]={j,i};
            }

        }
    }
    if(f[k]!=inf){
        string cur="";
        int w=k;
        while(w>0){
            if(!cur.empty())cur+='1';
            fr(_,1,g[w].x)cur+='0';
            w=g[w].y;
        }        
        cout<<cur<<"\n";
    }else{
        IMP();
    }
}
void so(){
    cin>>n>>k;
    cin>>a;
    if(all0()){return so0();}
    fr(l,n,15){
        fr(z,0,(1<<l)-1){
            b.resize(l);
            fr(i,0,l-1)b[i]=char((z>>i&1)+'0');
            if(ck(b)){
                cout<<b<<"\n";
                return;
            }
        }
    }
    IMP();
}
signed main(){
    FRE("string");
    ios::sync_with_stdio(0);
    cin.tie(0);
    int C,T;
    cin>>C>>T;
    while(T--)so();
    return 0;
}
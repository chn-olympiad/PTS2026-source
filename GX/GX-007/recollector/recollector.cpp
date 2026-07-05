#include<bits/stdc++.h>
using namespace std;
#define ll long long

const int MOD=998244353;
const int N=5005;
//const int MOD=7;

void pre(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
}

ll q_m(ll x){
    ll p=MOD-2;
    ll ans=1;
    while(p){
        if(p&1) ans*=x;
        x*=x;
        p>>=1;

        ans%=MOD;
        x%=MOD;
    }
    return (ans%MOD+MOD)%MOD;
}

ll tmp(ll a,ll b){//a>b
    if(b>a) swap(b,a);
    return (!(a%b)? b:tmp(b,a%b));
}

struct pr{
    ll a,b;
    pr add(pr x){
        if(a==0 && x.a==0){
            return{0,1};
        }
        ll t1=a*x.b + b*x.a;
        ll t2=b*x.b;
        ll t3=tmp(t2,t1);
        return {t1/t3,t2/t3};
    }
    pr mul(pr x){
        if(a==0 || x.a==0){
            return{0,1};
        }

        ll t1=a*x.a;
        ll t2=b*x.b;
        ll t3=tmp(t2,t1);
        return {t1/t3,t2/t3};
    }
    pr inv(){
        return {b,a};
    }
    pr neg(){
        return {b-a,b};
    }
    ll get_value(){
        return (a*(q_m(b)))%MOD;
    }
    void prt(){
        cout<<a<<"/"<<b<<endl;
    }
};


int n;
pr ans;

int top,to[N],nxt[N],hd[N];
void add(int u,int v){//u->v
    top++;
    nxt[top]=hd[u];
    hd[u]=top;
    to[top]=v;
}

ll sz[N];
pr d[N];
void get(int x){
    sz[x]=1;
    for(int i=hd[x]; i; i=nxt[i]){
        int p=to[i];
        get(p);
        sz[x]+=sz[p];
    }
    //cout<<"d["<<x<<"]="<<d[x]<<endl;
}

void get_d(int x){
    d[x]={1,1};
    if(!hd[x]) return;
    for(int i=hd[x]; i; i=nxt[i]){
        int p=to[i];
        get_d(p);
    }
    pr sum={0,1};
    for(int i=hd[x]; i; i=nxt[i]){
        int p=to[i];

        sum=sum.add(d[p]);
        //cout<<"d_"<<p<<":";
        //d[p].prt();
    }
    sum=sum.inv();
    //cout<<"sum:";
    //sum.prt();
    for(int i=hd[x]; i; i=nxt[i]){
        int p=to[i];
        pr p1=d[p].mul(sum);
        //cout<<endl<<x<<"->"<<p<<":";
        //p1.prt(); cout<<endl;
        d[x]=d[x].add( p1.mul(d[p]) );
        p1=p1.neg();
        p1.a*=sz[p];
        ans=ans.add(p1);
    }
}

void clean(){
    top=0;
    ans={0,1};
    for(int i=1;i<=n;i++) hd[i]=0;
}

void init(){
    cin>>n;
    clean();
    n--;
    while(n--){
        int u,v;
        cin>>u>>v;
        add(u,v);
    }
    get(1);
    get_d(1);
}
/*
void dp(int x,ll qw){
    if(!hd[x]) return;
    int sum=0;
    for(int i=hd[x]; i; i=nxt[i]){
        int p=to[i];
        //sum+=d[p];
    }
    int inv=q_m(sum);// get sum^(-1)
    //cout<<"inv_"<<sum<<"="<<inv<<endl;

    for(int i=hd[x]; i; i=nxt[i]){
        int p=to[i];
        //cout<<"____line:"<<x<<"->"<<p<<endl;
        //ll qw_nxt=(qw+((sum-d[p])*inv)%MOD)%MOD;
        //cout<<endl<<" = "<<qw<<" "<<d[p]<<" "<<inv<<" "<<qw_nxt<<endl;
        //ans=(ans+qw_nxt)%MOD;
        //cout<<"at_"<<x<<" ans="<<ans<<endl;
        //dp(p,qw_nxt);
    }
    //cout<<"sum["<<x<<"]="<<sum<<endl;
}
*/
int main(){
    /*
    pr a={32,48},b={0,1};
    a=a.add(b);
    a.prt();
    */
    pre();
    int c,t; cin>>c>>t;
    while(t--){
        init();
        //cout<<endl;
        //ans.prt();
        cout<<ans.get_value()<<endl;
        //d[1].prt();
       // cout<<ans.get_value()<<endl;
        //cout<<"ans="<<ans<<endl;
        //cout<<"_________"<<endl;
    }
    return 0;
}

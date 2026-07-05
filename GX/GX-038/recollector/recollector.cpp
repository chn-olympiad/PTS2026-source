#include<iostream>
#include<vector>
#define MXN 2510
#define ll long long
using namespace std;
const ll MOD=998244353;
bool a;
ll e[MXN][MXN],c,T,n,u,v,res;
ll pl[MXN][MXN],nt[MXN];
int ln[MXN][MXN],lf[MXN],rf[MXN],cf=0;
vector<int>nxt[MXN],son[MXN],ss[MXN];
bool b;
ll fpow(ll a,ll b){
    ll res=1;
    while(b){
        if(b&1)res=res*a%MOD;
        a=a*a%MOD;
        b/=2;
    }
    return res;
}
ll ny(ll a){
    return fpow(a,MOD-2);
}
inline ll read(){
    char c=getchar();ll x=0;
    for(c;!isdigit(c);c=getchar())
        ;
    for(c;isdigit(c);c=getchar())x=(x<<3)+(x<<1)+c-'0';
    return x;
}
void dfs1(ll f,ll st){
    //cout<<st<<endl;
    ss[st].push_back(st);
    if(nxt[st].size()==1&&nxt[st][0]==f){
        cf++;
        lf[st]=rf[st]=cf;
        ln[st][cf]=1;
        pl[st][cf]=1;

        return;
    }
    lf[st]=cf+1;
    for(int nx:nxt[st]){
        if(nx==f)continue;
        dfs1(st,nx);
        for(int ns:ss[nx])ss[st].push_back(ns);
        son[st].push_back(nx);
        for(int i=lf[nx];i<=rf[nx];i++)ln[st][i]=ln[nx][i]+1;
    }
    rf[st]=cf;
    //cout<<st<<" "<<lf[st]<<' '<<rf[st]<<endl;
    return;
}
void sch(ll st,ll sk,ll p,ll mx,ll d,ll u,ll mp){
    if(p==mx){
        //cout<<mp<<endl;
        res+=mp*u%MOD*nt[d]%MOD;
        while(res>=MOD)res-=MOD;
        return;
    }
    if(son[st][p]==sk){
        sch(st,sk,p+1,mx,d,u,mp);
        return;
    }
    ll nw=son[st][p];
    for(int i=lf[nw];i<=rf[nw];i++){
        sch(st,sk,p+1,mx,d+ln[nw][i],u,mp*pl[nw][i]%MOD);
    }
    return;
}
void dfs2(ll st){
    if(son[st].size()==0)return;
    for(int nx:son[st])dfs2(nx);
    for(int nx:son[st]){

        for(int i=lf[nx];i<=rf[nx];i++){

            res=0;
            sch(st,nx,0,son[st].size(),ln[nx][i],ln[nx][i],pl[nx][i]);
            pl[st][i]=res;
            //cout<<st<<"->"<<i<<" "<<res<<endl;
            for(int mv:son[st]){
                for(int i:ss[mv]){
                    if(mv==nx)e[st][i]+=e[mv][i]*res%MOD;
                    else e[st][i]+=(e[mv][i]+1)*res%MOD;
                    //e[st][i]%=MOD;
                }
            }
            //cout<<"==="<<st<<"==="<<endl;
            for(int i=1;i<=n;i++){
                e[st][i]%=MOD;

                //cout<<e[st][i]<<' ';
            }
            //cout<<endl;
        }
    }
    return;
}
//Glory in bruteforce
//w
int main(){
    //cout<<(double)(&b-&a)/1024.0/1024.0;
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    c=read();T=read();
    for(int i=1;i<=2500;i++)nt[i]=ny(i);
    while(T--){
        n=read();
        cf=0;
        for(int i=1;i<=n;i++){
            nxt[i].clear();
            son[i].clear();
            ss[i].clear();
            for(int j=1;j<=n;j++){
                e[i][j]=0;
                ln[i][j]=0;
                pl[i][j]=0;
            }
        }
        for(int i=1;i<n;i++){
            u=read();v=read();
            nxt[u].push_back(v);
            nxt[v].push_back(u);
        }
        dfs1(1,1);
        dfs2(1);
        ll s=0;
        for(int i=1;i<=n;i++){
            s+=e[1][i];
        //cout<<e[1][i]<<' ';
        }
        //cout<<endl;
        s%=MOD;
        cout<<s<<'\n';
    }
    return 0;
}
/*
0 1
19
5 18
15 2
6 13
12 1
2 8
19 18
7 19
18 14
19 17
6 2
16 19
15 5
12 10
11 3
10 9
4 12
8 12
11 12
*/

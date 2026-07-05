#include<iostream>
#include<vector>
#define MXN 2510
#define ll long long
using namespace std;
const ll MOD=998244353;
int n,k;
ll mn,inf=1e18,cr,T;
char s[MXN];
int c[MXN],r[MXN];
ll pc[MXN],twg,ml;
bool w2=0;
string rrr;
bool check(ll ln){
    ll res=0;
    //cout<<"w"
    bool flag=0;
    for(int i=1;i<=1+ln-n;i++){
        bool tp=1;
        //if(ln==4)cout<<"st:"<<i<<endl;
        for(int j=i;j<=i+n-1;j++){
            //if(ln==4)cout<<c[j]<<s[j-i+1]-'0'<<" "<<j<<" "<<j-i+1<<endl;
            if(c[j]!=s[j-i+1]-'0')tp=0;
        }
        flag|=tp;
    }
    //

    if(!flag)return 0;
    //cout<<"yy";
    for(int l=1;l<=ln;l++){
        for(int r=l;r<=ln;r++){
            bool w=0,e=0;
            for(int i=0;i<min(r-l+1,n);i++){
                if(c[l+i]<s[i+1]-'0'){res++;e=1;break;}
                else if(c[l+i]>s[i+1]-'0'){e=1;break;}
            }
            if(!e){
                if(r-l+1<n)res++;
            }
        }
    }


    return res==k;
}
void dfs(ll p,ll mx){
    c[p]=0;
    if(p>=n&&check(p)&&p<mn){
        for(int i=1;i<=p;i++)r[i]=c[i];
        mn=p;
    }
    if(p<mx&&p<mn)dfs(p+1,mx);
    c[p]=1;
    if(check(p)&&p<mn){
        for(int i=1;i<=p;i++)r[i]=c[i];
        mn=p;
    }
    if(p<mx&&p<mn)dfs(p+1,mx);
    //c[p]=0;
    return;
}
void dfs2(ll tot,ll g,ll p,bool iz,ll las,ll tg){
    //if(g==1)cout<<"g1"<<" "<<p<<" "<<tot-p+1<<" "<<iz<<endl;
    //cout<<"w";
    if(g>tot-p+1)return;
    if(g==0){
        //cout<<"w";
        ll res=0;
        for(int i=1;i<=tg;i++){
            ll t=min(n-1,c[i]);
            res+=(2*c[i]-t+1)*t/2;
        }
        //cout<<res<<endl;
        if(res==k&&tg-1+tot<ml){
            ml=tg-1+tot;
            for(int i=1;i<=tg;i++)r[i]=c[i];
            w2=1;twg=tg;
        }
        return;
    }
    //if(g==1)cout<<"www"<<" "<<c[g]<<" "<<tot-p+1<<endl;
    if(iz&&p<n){
        dfs2(tot,g,p+1,iz,las,tg);
        return;
    }
    if(g==tot-p+1){
            //cout<<"mn";
        c[g]=p-las;
        //cout<<"mn";
        dfs2(tot,g-1,p+1,0,p,tg);
        return;
    }
    else{
        //cout<<"mn";
        dfs2(tot,g,p+1,0,las,tg);

        if(w2)return;
        //if(!(g==1&&p!=tot)){
                //cout<<"ent";
            c[g]=p-las;
            dfs2(tot,g-1,p+1,0,p,tg);
        //}

    }
    return;
}
void solve1(){
    cin>>n>>k;
    mn=inf;
    for(int i=1;i<=n;i++)cin>>s[i];
    dfs(1,15);
    if(mn==inf)cout<<"Impossible\n";
    else {
        for(int i=1;i<=mn;i++)cout<<r[i];
        cout<<'\n';
    }
}
void solve2(){
    cin>>n>>k>>rrr;
    w2=0;
    ml=inf;
    //for(int i=n;i<=500;i++){
        for(int g=1;g<=3;g++){
            dfs2(500-g+1,g,1,1,0,g);
            if(w2)break;
        }
        //if(w2)break;
    //}
    if(w2){
        for(int i=twg;i>=1;i--){
            for(int j=1;j<=r[i];j++)cout<<'0';
            if(i!=1)cout<<'1';
        }
        cout<<'\n';
    }
    else cout<<"Impossible\n";
}
void solve3(){
    cin>>n>>k>>rrr;
    w2=0;
    ll si,sj;
    for(int i=n;i<=555;i++){
        for(int j=i;j>=n;j--){
            if((i+1)*i/2-(i-j+1)==k){
                si=i;sj=j;w2=1;break;
            }
        }
        if(w2)break;
    }
    if(w2){
        for(int i=1;i<=sj-n;i++)cout<<'0';
        for(int i=1;i<=n;i++)cout<<'1';
        for(int i=1;i<=si-sj;i++)cout<<'0';
        cout<<'\n';
    }
    else{
        cout<<"Impossible\n";
    }
}
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    cin>>cr>>T;
    //cr=7;
    while(T--){
        if(cr>=0&&cr<=3)solve1();
        else if(cr>=4&&cr<=6)solve2();
        else if(cr>=7&&cr<=9)solve3();
    }
    return 0;
}
/*
0 1
3 9
101

0101

0
01
010
0101

*/

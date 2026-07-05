#include<bits/stdc++.h>
using namespace std;
#define ll long long
#define ul unsigned 
#define ull unsigned ll
#define db double
#define ldb long db
#define mp make_pair
#define fi first
#define se second
#define pii pair<int,int>
#define pbI push_back
#define lowbit(x) ((x)&(-(x)))
#define ppc __builtin_popcount
#define mdI int mid=(l+r)>>1
#define inf 1000000000
#define rep(a,b,c) for(signed a=b;a<=c;a++)
#define vep(a,b,c) for(signed a=b;a>=c;a--)
#define MOD 998244353
#define gint __int128
#define gc getchar
#define MAXN 3010
int FL;
void zini(){FL=clock();}
void zeit(){cerr<<(clock()-FL)*1.0/CLOCKS_PER_SEC<<endl;}
ll qp(gint a,ll b,ll p=MOD){gint rs=1;while(b){if(b&1)rs=rs*a%p;a=a*a%p;b>>=1;}return rs;}
int qread(){
    char o=gc();int f=1,x=0;
    for(;!isdigit(o);o=gc())if(o=='-')f=-1;
    for(;isdigit(o);o=gc())x=x*10+o-'0';
    return f*x;
}
void chmx(int&x,int y){x=max(x,y);}
void chmi(int&x,int y){x=min(x,y);}
void chmd(int&x,int y){x+=y;if(x>=MOD)x-=MOD;}
void chmd(ll&x,ll y){x+=y;if(x>=MOD)x-=MOD;}
bool FLA;
int c;
int n,k;
string s,S;
int nxt[MAXN];
struct Node{
    int a,b,c,d;
    ull Hs(){return ((1ull*a*(k+1)+b)*(n+1)+c)*2+d;}
};
int va[210][2],to[210][2],va2[210][2];
bool can[210][210][2];
unordered_map<ull,pair<ull,bool> >um;
void print(ull A){
    if(!A)return;
    auto it=um[A];
    print(it.fi);
    putchar(it.se+'0');
}
void solve(){
    cin>>n>>k;
    cin>>s;S=s;s=" "+s+" ";
    nxt[1]=0;
    rep(i,2,n){
        int p=nxt[i-1];
        while(p&&s[i]!=s[p+1])p=nxt[p];
        if(s[i]==s[p+1])p++;
        nxt[i]=p;
    }
    memset(can,0,sizeof(can));
    rep(i,1,n+1){
        string T;
        rep(j,i,n){
            T+=s[j];
            if((T+(char)('0'+0))<S)can[i][j][0]=1;
            if((T+(char)('0'+1))<S)can[i][j][1]=1;
        }
        can[i][i-1][0]=S[0]=='1';
        can[i][i-1][1]=0;
    }
    memset(va,0,sizeof(va));memset(to,0,sizeof(to));memset(va2,0,sizeof(va2));
    va2[0][0]=S[0]=='1',va[0][1]=(n!=1)&&(S[0]=='1');va[0][0]=S!="0";
    rep(i,1,n){
        rep(A,0,1){
            string T="";T+=(char)('0'+A);
            if(T<S)va[i][A]++;
            vep(j,i,1){
                T=s[j]+T;
                if(T<S)va[i][A]++;
            }
            int p=i;
            while(p&&s[p+1]!=(A+'0'))p=nxt[p];
            if((A+'0')==s[p+1])p++;
            to[i][A]=p;
            rep(j,1,i-to[i][A]+1)va2[i][A]+=can[j][i][A];
        }
    }
    um.clear();
    queue<Node>q;q.push((Node){0,0,0,0});um[0]=mp(0,0);
    ull Ans=0;
    while(q.size()){
        Node X=q.front();q.pop();
        if(X.a==k&&X.d){Ans=X.Hs();break;}
        int a=X.a,b=X.b,c=X.c,d=X.d;
        rep(tr,0,1){
            int A=a,B=b,C=c,D=d;
            A+=b+va[c][tr];
            if(A>k)continue;
            if(s[c+1]!=(tr+'0')){
                C=to[c][tr];B+=va2[c][tr];
            }
            else{C++;}
            D|=(C==n);
            Node Y=(Node){A,B,C,D};
            if(um.find(Y.Hs())==um.end()){
                um[Y.Hs()]=mp(X.Hs(),tr);
                q.push(Y);
            }
        }
    }
    if(!Ans){
        puts("Impossible");
    }
    else{
        print(Ans);puts("");
    }
}
bool FLB;
signed main(){
    cerr<<((&FLB)-(&FLA))/1024.0/1024<<endl;
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    int t;cin>>c>>t;
    while(t--)solve();
}

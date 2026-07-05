#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair<int,int> pii;
typedef pair<int,ll> pil;
typedef pair<ll,int> pli;
typedef pair<ll,ll> pll;
template<typename T>
void chkmin(T &x,const T &y){x=min(x,y);}
template<typename T>
void chkmax(T &x,const T &y){x=max(x,y);}
const int inf=0x3f3f3f3f;
const ll infll=0x3f3f3f3f3f3f3f3f;
const int MOD=998244353;
void add(int &x,int y){
    x+=y;
    if(x>=MOD) x-=MOD;
}
int qpow(int a,ll b){
    int mul=1;
    while(b){
        if(b&1) mul=(ll)mul*a%MOD;
        a=(ll)a*a%MOD;
        b>>=1;
    }
    return mul;
}
const int N=205;
int n,k,nxt[N],trans[N][2],dep[N],cnt[N];
char s[N];
struct Stat{
    int match,k,cnt;
    bool flag;
    Stat(){
        match=k=cnt=0;
        flag=false;
    }
    bool operator==(const Stat &s)const{
        return match==s.match&&k==s.k&&cnt==s.cnt&&flag==s.flag;
    }
};
int xorshift(int x){
    x^=0xc2236;
    x^=x>>13;
    x^=x<<7;
    x^=x>>17;
    x^=0xc2236;
    return x;
}
struct Hsh{
    int operator()(const Stat &s)const{
        int tmp=xorshift(s.match)^xorshift(s.k)^xorshift(s.cnt);
        if(s.flag) tmp^=19491001;
        return tmp;
    }
};
unordered_map<Stat,string,Hsh> vis;
void kmp(){
    nxt[0]=dep[0]=0;
    trans[0][0]=trans[0][1]=0;
    trans[0][s[1]-'0']=1;
    cnt[0]=(s[1]=='1');
    for(int i=1;i<=n;i++){
        nxt[i]=trans[nxt[i-1]][s[i]-'0'];
        if(i==1) nxt[i]=0;
        for(int j=0;j<2;j++){
            if(i<n&&s[i+1]-'0'==j) trans[i][j]=i+1;
            else trans[i][j]=trans[nxt[i]][j];
        }
        dep[i]=dep[nxt[i]]+1;
        cnt[i]=cnt[nxt[i]];
        if(i<n&&s[i+1]=='1') cnt[i]++;
    }
    dep[n]--;
    // for(int i=1;i<=n;i++) printf("%d ",nxt[i]);printf("\n");
    // for(int i=1;i<=n;i++) printf("%d ",dep[i]);printf("\n");
    // for(int i=1;i<=n;i++) printf("%d ",cnt[i]);printf("\n");
    // for(int i=1;i<=n;i++) printf("%d ",trans[i][0]);printf("\n");
    // for(int i=1;i<=n;i++) printf("%d ",trans[i][1]);printf("\n");
}
void __INIT__(){}
void __SOLVE__(){
    scanf("%d%d",&n,&k);
    scanf("%s",s+1);
    int cnt0=0,cnt1=0;
    for(int i=1;i<=n;i++){
        if(s[i]=='0') cnt0++;
        else cnt1++;
    }
    if(cnt0==n){
        if(n==1){
            printf("Impossible\n");
            return;
        }
        n--;
        if(n*(n+1)/2>k) printf("Impossible\n");
        else{
            k+=n*(n-1)/2;
            pii mn{inf,0};
            for(int i=1;i<=k/n;i++){
                int len=i,x=k-n*i;
                for(int i=n;i>=1;i--){
                    while(i*(i+1)/2<=x) len+=i+1,x-=i*(i+1)/2;
                    if(!x) break;
                }
                chkmin(mn,{len,i});
            }
            for(int i=1;i<=mn.second;i++) printf("0");
            k-=n*mn.second;
            for(int i=k;i>=1;i--){
                while(i*(i+1)/2<=k){
                    printf("1");
                    for(int j=1;j<=i;j++) printf("0");
                    k-=i*(i+1)/2;
                }
                if(!k) break;
            }
            printf("\n");
        }
        return;
    }
    kmp();
    queue<Stat> q;
    vis.clear();
    q.push(Stat());
    vis[Stat()]="";
    while(q.size()){
        Stat u=q.front();
        q.pop();
        string str=vis[u];
        // cerr<<str<<' '<<u.match<<' '<<u.k<<' '<<u.cnt<<' '<<u.flag<<endl;
        if(u.flag&&u.k==k){
            cout<<str<<'\n';
            return;
        }
        if(u.match<n){
            Stat v=u;
            str.push_back(s[v.match+1]);
            if(s[v.match+1]=='0') v.cnt+=cnt[v.match];
            v.match++,v.k+=v.cnt+dep[v.match];
            if(v.match==n) v.flag=true;
            // cerr<<"1 "<<str<<' '<<v.match<<' '<<v.k<<' '<<v.cnt<<' '<<v.flag<<endl;
            if(v.k<=k&&(v.k==k||v.cnt<=k)&&!vis.count(v)) q.push(v),vis[v]=str;
            str.pop_back();
        }
        if(u.match==n||s[u.match+1]=='0'){
            Stat v=u;
            str.push_back('1');
            v.match=trans[v.match][1],v.k+=v.cnt+dep[v.match];
            if(v.match==n) v.flag=true;
            // cerr<<"2 "<<str<<' '<<v.match<<' '<<v.k<<' '<<v.cnt<<' '<<v.flag<<endl;
            if(v.k<=k&&(v.k==k||v.cnt<=k)&&!vis.count(v)) q.push(v),vis[v]=str;
            str.pop_back();
        }
        if(u.match==n||s[u.match+1]=='1'){
            Stat v=u;
            str.push_back('0');
            v.cnt+=cnt[v.match],v.match=trans[v.match][0],v.k+=v.cnt+dep[v.match];
            if(v.match==n) v.flag=true;
            // cerr<<"3 "<<str<<' '<<v.match<<' '<<v.k<<' '<<v.cnt<<' '<<v.flag<<endl;
            if(v.k<=k&&(v.k==k||v.cnt<=k)&&!vis.count(v)) q.push(v),vis[v]=str;
            str.pop_back();
        }
    }
    printf("Impossible\n");
}
int main(){
    #ifndef JZQ
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    #endif
    int T=1;
    scanf("%*d%d",&T);
    __INIT__();
    while(T--) __SOLVE__();
    return 0;
}
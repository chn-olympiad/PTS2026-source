#include<bits/stdc++.h>
using namespace std;
// #define int long long
#define pii pair<int,int> 
#define ll long long
#define All(v) v.begin(),v.end()
#define popc __builtin_popcount
#define lowbit(x) (x&-x)
#ifdef int
const int inf=1e18;
#else 
const int inf=1e9;
#endif
const int N=1e5+5;
int n,k,_,f[N][2];
pii lst[N][2];
string s;
inline int read(){
    int x(0),t(0);
    static char ch=getchar();
    while(!isdigit(ch)) t=ch=='-',ch=getchar();
    while(isdigit(ch)) x=(x<<1)+(x<<3)+(ch^48),ch=getchar();
    return t?-x:x;
}
inline void put(int x){
    if(x>=10) put(x/10);
    putchar(x%10+'0');
}
string t;
inline bool pd(int len){
    for(int i=0;i<=len-n;i++){
        int ok=1;
        for(int j=i;j<=i+n-1;j++) if(t[j]!=s[j-i]) ok=0;
        if(ok) return 1;
    }
    return 0;
}
inline int ck(int l,int r){
    int res=0;
    for(int i=l;i<=r;i++){
        string tmp="";
        for(int j=i;j<=r;j++){
            tmp+=t[j];
            if(tmp<s) res++;
            else break;
        }
    }
    return res;
}
int val[N];
int tmp[N],tt[N];
inline void work(){
    cin>>n>>k;
    cin>>s;
    if(_<=3){
        for(int len=n;len<=15;len++){
            t.resize(len);
            for(int S=0;S<(1<<len);S++){
                for(int i=1;i<=len;i++){
                    t[i-1]='0'+(S>>i-1&1);
                }
                if(pd(len)&&ck(0,len-1)==k){
                    cout<<t<<'\n';
                    return;
                }
            }
        }
        cout<<"Impossible\n";
        return ;
    }
    else if(4<=_&&_<=6){
        if(n==1) return cout<<"Impossible\n",void();
        for(int i=1;i<=n-1;i++) val[i]=i*(i+1)/2;
        for(int i=n;i<=k;i++) val[i]=(n-1)*i-(n-1)*(n-2)/2;
        fill(tmp+1,tmp+1+k,inf);
        fill(tt+1,tt+1+k,inf);
        for(int i=1;i<=k;i++) if(val[i]<=k) tmp[val[i]]=min(tmp[val[i]],i);
        for(int i=n;i<=k;i++) if(val[i]<=k) tt[val[i]]=min(tt[val[i]],i); 
        for(int i=1;i<=k;i++) f[i][0]=f[i][1]=inf;
        f[0][0]=0;
        f[0][1]=inf;
        for(int i=1;i<=k;i++){
            for(int j=1;j<=i;j++){
                if(f[i][0]>f[i-j][0]+tmp[j]+1) f[i][0]=f[i-j][0]+tmp[j]+1,lst[i][0]={j,0};
                if(f[i][1]>f[i-j][1]+tmp[j]+1) f[i][1]=f[i-j][1]+tmp[j]+1,lst[i][1]={j,1};
                if(f[i][1]>f[i-j][0]+tt[j]+1) f[i][1]=f[i-j][0]+tt[j]+1,lst[i][1]={j,0};
            }
        }
        if(f[k][1]>=inf) cout<<"Impossible\n";
        else{
            int now=k,op=1;
            while(now){
                int L=lst[now][op].first;
                const int lim=(op&&!lst[now][op].second?tt[L]:tmp[L]);
                for(int i=1;i<=lim;i++) cout<<'0';
                now-=L;
                op=lst[now][op].second;
                if(now) cout<<'1';
            }
            cout<<'\n';
        }
    }
}
signed main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    int T;cin>>_>>T;
    while(T--) work();
    return 0;
}
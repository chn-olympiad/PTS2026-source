#include <bits/stdc++.h>
#define F(i,l,r) for(int i=(l);i<=(r);i++)
#define DF(i,l,r) for(int i=(l);i>=(r);i--)
#define SZ(x) (int)x.size()-1
#define all(x) x.begin(),x.end()
#define ms(x,y) memset(x,y,sizeof(x))
#define pb push_back
using namespace std;
typedef long long LL;
typedef unsigned long long ull;
typedef pair<int,int> pii;
template<typename T> void chkmin(T &x,T y){ x=min(x,y);}
template<typename T> void chkmax(T &x,T y){ x=max(x,y);}
template<typename T> void read(T &x){
    x=0;int r=1;char ch=getchar();
    for(;!isdigit(ch);ch=getchar()) if(ch=='-') r=-1;
    for(;isdigit(ch);ch=getchar()) x=(x<<1)+(x<<3)+ch-48;
    x*=r;
}
const int N=255;
int n,m,a[N],b[N];
vector<int> cz,ans;
bool ok;
void dfs(vector<int> _a){
    if(_a.size()==m){
        bool flg=1;
        F(i,1,m) if(_a[i-1]!=b[i]){ flg=0;break;}
        if(flg) ans=cz,ok=1;
        return;
    }
    if(ok) return;
    vector<int> nwa;
    nwa.pb(_a[SZ(_a)]^_a[SZ(_a)-1]);
    F(i,0,SZ(_a)-2) nwa.pb(_a[i]);
    cz.pb(2),dfs(nwa),cz.pop_back();
    if(ok) return;
    nwa.clear();
    F(i,2,SZ(_a)) nwa.pb(_a[i]);
    nwa.pb(_a[0]^_a[1]);
    cz.pb(1),dfs(nwa),cz.pop_back();
}
bool ok1[N],ok2[N],tag1[N],tag2[N],mat[N][N][2];
int pre[N];
void work(){
    read(n),read(m);
    F(i,1,n) read(a[i]);
    F(i,1,m) read(b[i]);
    if(m==1){
        int xsa=0;F(i,1,n) xsa^=a[i];
        if(xsa!=b[1]) puts("No");
        else{
            puts("Yes");
            F(i,1,n-1) printf("1 ");puts("");
        }
        return;
    }
    if(n<=16&&m<=16){
        vector<int> _a;F(i,1,n) _a.pb(a[i]);
        ok=0,dfs(_a);
        if(ok){
            puts("Yes");
            for(int x:ans) printf("%d ",x);puts("");
        }
        else puts("No");
    }
    F(i,1,n) ok1[i]=ok2[i]=tag1[i]=tag2[i]=0;
    ok1[1]=1;
    while(true){
        int cho=0;
        F(i,1,n) if(ok1[i]&&!tag1[i]){ cho=i;break;}
        tag1[cho]=1;
        if(cho){
            F(i,1,cho) if(ok1[i]&&i+cho<=n) ok2[i+cho]=1;
            continue;
        }
        cho=0;
        F(i,1,n) if(ok2[i]&&!tag2[i]){ cho=i;break;}
        if(!cho) break;
        tag2[cho]=1;
        F(i,1,cho) if(ok2[i]&&i+cho<=n) ok1[i+cho]=1;
    }
    F(i,1,n) pre[i]=pre[i-1]^a[i];
    F(i,1,n+1) F(j,1,n+1) F(o,0,1) mat[i][j][o]=0;
    mat[n+1][m+1][0]=1;
    DF(i,n,1) F(j,1,m) F(o,0,1)
        F(k,i,o?i:n) if(mat[k+1][j+1][o]&&(pre[k]^pre[i-1])==b[j]&&ok1[k-i+1]) mat[i][j][o|(i==k)]=1;
    if(mat[1][1][0]||mat[1][1][1]){
        puts("Yes");
        F(i,1,n-m) printf("1 ");puts("");
    }
    else puts("No");
}
int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    int tid,T;read(tid),read(T);
    while(T--) work();    
    return 0;
}

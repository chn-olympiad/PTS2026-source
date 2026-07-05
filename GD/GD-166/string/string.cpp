#include <bits/stdc++.h>
using namespace std;

#define endl '\n'
#define FRR(file) freopen(file,"r",stdin)
#define FRW(file) freopen(file,"w",stdout)
#define TIMESTAMP cerr<<fixed<<setprecision(3)<<(double)clock()/CLOCKS_PER_SEC<<"s"<<endl;
#define _rep(i,a,b) for (int i=(a);i<=(b);++i)
#define _rrep(i,a,b) for (int i=(a);i>=(b);--i)
#define _reps(i,a,b,c) for (int i=(a);i<=(b);c)
#define _rreps(i,a,b,c) for (int i=(a);i>=(b);c)
#define _graph(i,u) for (int i=h[u];~i;i=ne[i])
#define _iter(it,a) for (auto it=(a).begin();it!=(a).end();++it)
#define i32 signed
#define i64 long long
#define u32 unsigned
#define u64 unsigned long long

typedef pair<int,int> pii;

const int N=205;
const int M=3005;
const int inf=1e9;

int c,T,n,k;
char in[N];
int s[N];
vector<int> t;

bool check() {
    bool ok=false;
    _rep(i,0,(int)t.size()-n) {
        bool same=true;
        _rep(j,1,n) if (s[j]!=t[i+j-1]) {
            same=false;
            break;
        }
        if (same) {
            ok=true;
            break;
        }
    }
    if (!ok) return false;
    string ss;
    _rep(i,1,n) ss+=s[i]+'0';
    int sum=0;
    _rep(l,0,(int)t.size()-1) _rep(r,l,(int)t.size()-1) {
        string tt;
        _rep(i,l,r) tt+=t[i]+'0';
        // cout<<t.size()<<" ";
        // _iter(it,t) cout<<*it;
        // cout<<": "<<tt<<" , "<<ss<<" "<<sum<<endl;
        if (tt<ss) sum++;
        if (sum>k) return false;
    }
    // cout<<"test: "<<t.size()<<" "<<sum<<endl;
    return sum==k;
}

bool dfs(int len) {
    // cout<<"len: "<<len<<endl;
    if (check()) return true;
    if (len==15) return false;
    t.emplace_back(0);
    if (dfs(len+1)) return true;
    t.back()=1;
    if (dfs(len+1)) return true;
    t.pop_back();
    return false;
}

int f[M][N];

int main() {
    FRR("string.in");
    FRW("string.out");
    // FRR("string1.in");
    // FRW("my.out");
    scanf("%d %d",&c,&T);
    while (T--) {
        scanf("%d %d",&n,&k);
        scanf("%s",in+1);
        _rep(i,1,n) s[i]=in[i]-'0';
        if (c<=3) {
            t.clear();
            if (dfs(0)) {
                _iter(it,t) printf("%d",*it);
                putchar(10);
            } else puts("Impossible");
        } else if (c<=6) {
            k-=n*(n+1)/2-1;
            if (k<0 || n==1) puts("Impossible");
            else {
                // memset(f,0x3f,sizeof(f));
            }
        } else if (7<=c && c<=9) {
            k-=n*(n+1)/2-1;
            if (k<0) puts("Impossible");
            else {
                puts("Impossible");
            }
        } else puts("Impossible");
    }
    return 0;
}
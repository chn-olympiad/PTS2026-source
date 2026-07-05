#include<bits/stdc++.h>
#define For(i,s,t) for(int i=(s);i<=(t);++i)
#define Down(i,s,t) for(int i=(s);i>=(t);--i)
#define inf 0x3f3f3f3f
#define Inf (1ll<<60)
#define lowbit(x) ((x)&(-(x)))
#define ls (i<<1)
#define rs (i<<1|1)
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
char buf[1<<20],*p1,*p2;
#define gc() (p1==p2 ? (p2=buf+fread(p1=buf,1,1<<20,stdin),p1==p2 ? EOF : *p1++) : *p1++)
#define read() ({\
    int x=0,f=1;\
    char c=gc();\
    while(c<'0' || '9'<c) f=(c=='-' ? -1 :1),c=gc();\
    while('0'<=c && c<='9') x=(x<<3)+(x<<1)+(c&15),c=gc();\
    x*f;\
})
inline int max(int x,int y){return x>y ? x : y;}
inline int min(int x,int y){return x<y ? x : y;}
inline ll max(ll x,ll y){return x>y ? x : y;}
inline ll min(ll x,ll y){return x<y ? x : y;}
const int N=300;
int tid,T,n,m,a[N],b[N];
deque<int> q;
void solve(){
    n=read(),m=read();
    For(i,1,n) a[i]=read();
    For(i,1,m) b[i]=read();
    if(m==1){
        int ans=0;
        For(i,1,n) ans^=a[i];
        if(ans!=b[1])
            printf("No\n");
        else{
            printf("Yes\n");
            For(i,1,n-1) printf("%d ",1);
            putchar('\n');
        }
        return;
    }
    if(n<=16 && m<=16){
        int lim=(1<<n-m)-1;
        bool flag=0;
        For(S,0,lim){
            q.clear();
            For(i,1,n) q.push_back(a[i]);
            int v1,v2;
            For(i,1,n-m)
                if((S>>i-1)&1){
                    v1=q.front(),q.pop_front();
                    v2=q.front(),q.pop_front();
                    q.push_back(v1^v2);
                }
                else{
                    v1=q.back(),q.pop_back();
                    v2=q.back(),q.pop_back();
                    q.push_front(v1^v2);
                }
            flag=1;
            For(i,1,m){
                if(q.front()!=b[i])
                    flag=0;
                q.pop_front();
            }
            if(flag){
                printf("Yes\n");
                For(i,1,n-m)
                    printf("%d ",(2-((S>>i-1)&1)));
                putchar('\n');
                break;
            }
        }
        if(!flag) printf("No\n");
        return;
    }
}
int main()
{
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    tid=read(),T=read();
    while(T--) solve();
    return 0;
}
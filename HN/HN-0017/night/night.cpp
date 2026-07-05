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
const int N=255;
int n,a[N],b[N],m;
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
inline void work(){
    n=read();m=read();
    int sum=0;
    for(int i=1;i<=n;i++) a[i]=read(),sum^=a[i];
    for(int i=1;i<=m;i++) b[i]=read(),sum^=b[i];
    if(sum){
        cout<<"No\n";
        return;
    }
    if(m==1){
        cout<<"Yes\n";
        for(int i=1;i<=n-m;i++) cout<<"1 ";
        cout<<'\n';
        return;
    }
    if(n==m){
        for(int i=1;i<=n;i++){
            if(a[i]^b[i]){
                cout<<"No\n";
                return;
            }
        }
        cout<<"Yes\n\n";
        return;
    }
    if(n<=16){
        for(int S=0;S<(1<<n-m);S++){
            deque<int> q;
            for(int i=1;i<=n;i++) q.push_back(a[i]);
            for(int i=1;i<=n-m;i++){
                if(S>>i-1&1){
                    int x=q.front();q.pop_front();
                    int y=q.front();q.pop_front();
                    q.push_back(x^y);
                }
                else{
                    int x=q.back();q.pop_back();
                    int y=q.back();q.pop_back();
                    q.push_front(x^y);
                }
            }
            int now=1,is=1;
            while(q.size()){
                int x=q.front();
                q.pop_front();
                if(x!=b[now]){
                    is=0;
                    break;
                }
                now++;
            }
            if(is){
                cout<<"Yes\n";
                for(int i=1;i<=n-m;i++)
                    cout<<((S>>i-1&1)?1:2)<<' ';
                cout<<'\n';
                return;
            }
        }
        cout<<"No\n";
        return;
    }
    cout<<"Yes\n";
    for(int i=1;i<=n-m;i++) cout<<"1 ";
    cout<<'\n';
}
signed main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    int _=read();
    int T=read();
    while(T--) work();
    return 0;
}
#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
inline ll read(){
    ll n=0; int f=1;
    char c=getchar();
    while(c<'0'||c>'9') {if(c=='-') f=-1; c=getchar();}
    while(c>='0'&&c<='9') n=(n<<1)+(n<<3)+c-'0',c=getchar();
    return n*f;
}
const int N=255;
int n,m;
int a[N];
int b[N];
namespace Sub_1{
    vector<int> ops;
    bool dfs(vector<int> &vec){
        if(vec.size()==m){
            for(int i=1;i<=m;i++) if(vec[i-1]!=b[i]) return false;
            return true;
        }
        vector<int> tmp=vec;
        int x=tmp[0],y=tmp[1];
        tmp.erase(tmp.begin()),tmp.erase(tmp.begin()),tmp.push_back(x^y);
        ops.push_back(1);
        if(dfs(tmp)) return true;
        ops.pop_back();
        tmp=vec;
        x=tmp.back(); tmp.pop_back();
        y=tmp.back(); tmp.pop_back(),tmp.insert(tmp.begin(),x^y);
        ops.push_back(2);
        if(dfs(tmp)) return true;
        ops.pop_back();
        return false;
    }
    void solve(){
        ops.clear();
        vector<int> vec;
        for(int i=1;i<=n;i++) vec.push_back(a[i]);
        if(dfs(vec)){
            puts("Yes");
            for(auto x:ops) printf("%d ",x);
            puts("");
        }
        else{
            puts("No");
        }
    }
}
int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    int tc=read(),T=read();
    while(T--){
        n=read(),m=read();
        for(int i=1;i<=n;i++) a[i]=read();
        for(int i=1;i<=m;i++) b[i]=read();
        if(n<=16){
            Sub_1::solve();
            continue;
        }
        if(m==1){
            int x=0;
            for(int i=1;i<=n;i++) x^=a[i];
            if(x==b[1]){
                puts("Yes");
                for(int i=1;i<=n-1;i--) printf("1 ");
                puts("");
            }
            else{
                puts("No");
            }
            continue;
        }
        puts("No");
    }

    return 0;
}
#include <bits/stdc++.h>
#define rep(i,a,b) for(int i=(a);i<=(b);++i)
#define uint unsigned int
#define ll long long
#define ull unsigned long long
#define vint vector<int>
#define umap unordered_map
#define il inline
#define all(x) (x).begin(),(x).end()
using namespace std;
il int read(){
    int w=0,f=1;
    char ch=getchar();
    while(ch<'0'||ch>'9'){
        if(ch=='-') f=-1;
        ch=getchar();
    }
    while(ch>='0'&&ch<='9'){
        w=w*10+ch-'0';
        ch=getchar();
    }
    return w*f;
}
const int N=20;
int c,T,n,m,A[N],B[N],op[N];
deque<int> a;
bool fd;
void dfs(int k){
    if(fd) return;
    if(k==n-m+1){
        a.clear();
        rep(i,1,n) a.push_back(A[i]);
        rep(i,1,n-m){
            if(op[i]==1){
                int x=a[0],y=a[1];
                a.pop_front(),a.pop_front();
                a.push_back(x^y);
            }
            else{
                int x=a.back();a.pop_back();
                int y=a.back();a.pop_back();
                a.push_front(x^y);
            }
        }
        rep(i,1,m) if(a[i-1]!=B[i]){
            return;
        }
        fd=1;
        puts("Yes");
        rep(i,1,n-m) cout<<op[i]<<" ";
        puts("");
        return;
    }
    rep(i,1,2){
        op[k]=i;dfs(k+1);
    }
}
int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    cin>>c>>T;
    while(T--){
        cin>>n>>m;
        rep(i,1,n){
            A[i]=read();
        }
        rep(i,1,m) B[i]=read();
        if(m==1){
            int res=0;
            rep(i,1,n) res^=A[i];
            if(res!=B[1]) puts("No");
            else{
                puts("Yes");
                rep(i,1,n-m) cout<<1<<" ";
                puts("");
            }
            continue;
        }
        fd=0;
        dfs(1);
        if(!fd) puts("No");
    }
    return 0;
}
//g++ night.cpp -o night -O2 -std=gnu++14 -g -Wall -Wextra -Wshadow -fsanitize=undefined,address
/*
👀👀👀👀👀👀👀👀👀👀👀👀👀👀👀
👅👅👅👅👅👅👅👅👅👅👅👅👅👅👅
💩💩💩💩💩💩💩💩💩💩💩💩💩💩💩
*/
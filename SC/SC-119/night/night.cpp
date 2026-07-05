#include<iostream>
#include<cstdio>
#include<deque>
#include<vector>
#include<cstring>
#include<algorithm>
using std::cin;
using std::cout;
#define db(x...) fprintf(stderr,x)
struct Code {
    Code() {
        freopen("night.in","r",stdin);
        freopen("night.out","w",stdout);
        std::ios::sync_with_stdio(0);
        cin.tie(0),cout.tie(0);
        cout.flush();
    }
    ~Code() {
        cout.flush();
        fclose(stdin);
        fclose(stdout);
    }
} code;
const int N=260;
int n,m;
int a[N],b[N];
int opt[N];
std::deque<int> cr;
bool dfs(int stp) {
    if(stp==n-m+1) {
        bool f=1;
        for(int i=0;i<m;i++)   
            f&=(cr[i]==b[i+1]);
        if(f) {
            cout<<"Yes\n";
            for(int i=1;i<=n-m;i++)
                cout<<opt[i]<<" \n"[i==n-m];
            return 1;
        }
        return 0;
    }
    int a=cr.front(); cr.pop_front();
    int b=cr.front(); cr.pop_front();
    cr.push_back(a^b);
    opt[stp]=1;
    if(dfs(stp+1)) return 1;
    cr.pop_back();
    cr.push_front(b),cr.push_front(a);
    a=cr.back(); cr.pop_back();
    b=cr.back(); cr.pop_back();
    cr.push_front(a^b);
    opt[stp]=2;
    if(dfs(stp+1)) return 1;
    cr.pop_front();
    cr.push_back(b),cr.push_back(a);
    return 0;
}
void slv() {
    cin>>n>>m;
    for(int i=1;i<=n;i++) cin>>a[i];
    for(int i=1;i<=m;i++) cin>>b[i];    
    if(m==1) {
        int x=0;
        for(int i=1;i<=n;i++) x^=a[i];
        if(x==b[1]) {
            cout<<"Yes\n";
            for(int i=0;i<n-m;i++)
                cout<<1<<" \n"[i==n-m-1];
        }
        else cout<<"No\n";
        return;
    }   
    cr.clear();
    for(int i=1;i<=n;i++) cr.push_back(a[i]);
    if(!dfs(1)) cout<<"No\n";
}
int main() {
    int tid,T; cin>>tid>>T;
    while(T--) slv();
    return 0;
}
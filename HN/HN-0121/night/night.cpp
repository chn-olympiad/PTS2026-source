#include<bits/stdc++.h>
using namespace std;
const int N=20;
int id,T,n,m,a[N],b[N];
int d[N*3],tail,head;
int t[N];
void push_back(int x){d[--tail]=x;}
void push_front(int x){d[++head]=x;}
void pop_back(){tail++;}
void pop_front(){head--;}
int top_back(){return d[tail];}
int top_front(){return d[head];}
void clear(){tail=N,head=N-1;}
bool check(){
    for(int i=tail;i<=head;i++)
        if(d[i]!=b[i-tail+1]) return 0;
    return 1;
}
bool dfs(int x){
    if(x>n-m){
        if(check()){
            cout<<"Yes\n";
            for(int i=1;i<=n-m;i++) cout<<t[i]<<' ';
            cout<<'\n';
            return 1;
        }
        return 0;
    }
    int a,b;
    a=top_back(),pop_back();
    b=top_back(),pop_back();
    push_front(a^b);
    t[x]=1;
    bool f=dfs(x+1);
    pop_front();
    push_back(b),push_back(a);
    if(f) return 1;
    a=top_front(),pop_front();
    b=top_front(),pop_front();
    push_back(a^b);
    t[x]=2;
    f=dfs(x+1);
    pop_back();
    push_front(b),push_front(a);
    return f;
}
void solve(){
    clear();
    cin>>n>>m;
    for(int i=1;i<=n;i++) scanf("%d",&a[i]),push_front(a[i]);
    for(int i=1;i<=m;i++) scanf("%d",&b[i]);
    if(m==1){
        int s=0;
        for(int i=1;i<=n;i++) s^=a[i];
        if(s==b[1]){
            cout<<"Yes\n";
            for(int i=1;i<n;i++) cout<<"1 ";
            cout<<'\n';
        }
        else cout<<"No\n";
        return ;
    }
    if(!dfs(1)) cout<<"No\n";
}
signed main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    cin>>id>>T;
    while(T--) solve();
    return 0;
}
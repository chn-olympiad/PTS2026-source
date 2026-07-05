#include<bits/stdc++.h>
#define ll long long
#define pb push_back
#define ppb pop_back
#define us unsigned
using namespace std;
int c,t;
int n,m;
int a[2010],b[2010];
bool is_ans=0;
deque<int> s;
int op[2010];
int pos=0,anspos=0;
int ansop[2010];
void clr(){
    pos=0;
    anspos=0;
    is_ans=0;
    memset(ansop,0,sizeof ansop);
    s=deque<int>();
}
bool chk(deque<int> x){
    for(int i=1;i<=m;++i){
        if(b[i]!=x.front()) return false;
        x.pop_front();
    }
    return true;
}
void dfs(deque<int> & x){
    if(is_ans==1) return;
    if(x.size()==m) {
        is_ans=chk(x);
        if(is_ans==1){
            for(int i=1;i<=pos;++i)
                ansop[i]=op[i];
            anspos=pos;
        }
        return;
    }
    int f1,f2;
    f1=x.front();
    x.pop_front();
    f2=x.front();
    x.pop_front();
    x.push_back(f1^f2);
    op[++pos]=1;
    dfs(x);
    op[pos--]=0;
    x.pop_back();
    x.push_front(f2);
    x.push_front(f1);

    int b2,b1;
    b1=x.back();
    x.pop_back();
    b2=x.back();
    x.pop_back();
    x.push_front(b2^b1);
    op[++pos]=2;
    dfs(x);
    op[pos--]=0;
    x.pop_front();
    x.push_back(b2);
    x.push_back(b1);
}
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    cin>>c>>t;
    while(t--){
        clr();
        cin>>n>>m;
        for(int i=1;i<=n;++i)
            cin>>a[i],s.push_back(a[i]);
        for(int i=1;i<=m;++i)
            cin>>b[i];
        if(n==m){
            bool flg=1;
            for(int i=1;i<=n;++i)
                if(a[i]!=b[i]) flg=0;
            if(flg==1) {
                cout<<"Yes\n\n";
                continue;
            }
        }
        if(n==1){
            if(a[1]!=b[1]) cout<<"No\n";
            else cout<<"Yes\n\n";
            continue;
        }
        dfs(s);
        if(is_ans==1) {
            cout<<"Yes\n";
            for(int i=1;i<=anspos;++i)
                cout<<ansop[i]<<" \n"[i==anspos];
        }
        else cout<<"No\n";
    }
    return 0;
}
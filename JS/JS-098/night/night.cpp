#include<bits/stdc++.h>
using namespace std;
const int N = 255;
int n,m,c,t;
int a[N],b[N];
deque<int> q;
int ans[N];
void sol1(){
    int x=n-m;
//    if(x==0){
//        for(int i=1;i<=n;i++){ if(a[i]!=b[i]) cout<<"No\n";return;}
//        cout<<"Yes\n";
//        return ;
//    }
    for(int S=0;S<(1<<x);S++){
        q.clear();
        for(int i=1;i<=n;i++) q.push_back(a[i]);
        for(int j=0;j<x;j++){
            if(S>>j&1){
                int _p,_q;
                _p=q[0];_q=q[1];
                q.pop_front();
                q.pop_front();
                q.push_back(_p^_q);
            }
            else{
                int _p,_q;
                _p=q.back();
                q.pop_back();
                _q=q.back();
                q.pop_back();
                q.push_front(_p^_q);
            }
        }
        bool fl=1;
        for(int i=1;i<=m;i++){
            if(q[i-1]!=b[i]){
                fl=0;
                break;
            }
        }
        if(fl){
            cout<<"Yes\n";
            for(int j=0;j<x;j++){
                if(S>>j&1) cout<<1<<" ";
                else cout<<2<<" ";
            }
            cout<<"\n";
            return ;
        }
    }
    cout<<"No\n";
}
void sol2(){
    int x=0;
    for(int i=1;i<=n;i++) x^=a[i];
    if(x==b[1]){
        cout<<"Yes\n";
        for(int i=1;i<n;i++) cout<<1<<" ";
        cout<<"\n";
    }
    else cout<<"No\n";
}
int s[N];
void gz1(int l,int r){
    cout<<"Yes\n";
}
void gz2(int l,int r){
    cout<<"Yes\n";
}
void sol3(){
    for(int i=1;i<=n;i++){
        for(int j=0;j<i;j++){
            int t=s[i]^s[j];
            if(t==b[1]){
                gz1(i+1,j);
                return ;
            }else if(t==b[2]){
                gz2(i+1,j);
                return ;
            }
        }
    }
    cout<<"No\n";
    return ;
}
bool check(){
    int x,y;
    x=y=0;
    for(int i=1;i<=n;i++) x^=a[i];
    for(int i=1;i<=m;i++) y^=b[i];
    if(x!=y) return 1;
    return 0;
}
int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    cin>>c>>t;
    while(t--){
        cin>>n>>m;
        for(int i=1;i<=n;i++) cin>>a[i];
        for(int i=1;i<=m;i++) cin>>b[i];
        if(check()){
            cout<<"No\n";
            continue;
        }
        if(c<=2) sol1();
        else if(c==3) sol2();
        else if(c<=6){
            sol3();
        }
    }
    return 0;
}

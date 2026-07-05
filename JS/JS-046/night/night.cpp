#include<bits/stdc++.h>
using namespace std;

int n,m;
deque<int>a,b;

void solve(){
    cin>>n>>m;
    a.resize(n);
    for(int&i:a)cin>>i;
    b.resize(m);
    for(int&i:b)cin>>i;
    if(m==1){
        int sm=0;
        for(int i:a)sm^=i;
        if(sm==b[0]){
            cout<<"Yes"<<endl;
            for(int i=1;i<n;i++)cout<<1<<" ";
            cout<<endl;
        }else{
            cout<<"No"<<endl;
        }
        return;
    }
    for(int S=0;S<1<<(n-m);S++){
        deque<int>c=a;
        for(int i=0;i<n-m;i++){
            if(S>>i&1){
                int p=c[0]^c[1];
                c.pop_front();
                c.pop_front();
                c.push_back(p);
            }else{
                int p=c[c.size()-1]^c[c.size()-2];
                c.pop_back();
                c.pop_back();
                c.push_front(p);
            }
        }
        if(c==b){
            cout<<"Yes"<<endl;
            for(int i=0;i<n-m;i++)cout<<2-(S>>i&1)<<" ";
            cout<<endl;
            return;
        }
    }
    cout<<"No"<<endl;
}

int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    cin.tie(0)->sync_with_stdio(0);
    int c,T;
    cin>>c>>T;
    while(T--)solve();
    return 0;
}
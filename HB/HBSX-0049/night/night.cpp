#include<bits/stdc++.h>
using namespace std;

int C,T;
int N,M;
deque<int> a,b;

inline bool check(int x)
{
    deque<int> m=a;
    for(int i=0;i<N-M;i++){
        if(x&(1<<i)){
            int x=m.back();
            m.pop_back();
            int y=m.back();
            m.pop_back();
            m.push_front(x^y);
        }
        else{
            int x=m.front();
            m.pop_front();
            int y=m.front();
            m.pop_front();
            m.push_back(x^y);
        }
    }
    if(m==b) return 1;
    return 0;
}
void solve()
{
    cin>>N>>M; int res=-1;
    a.clear(); b.clear();
    for(int i=1;i<=N;i++){
        int x; cin>>x;
        a.push_back(x);
    }
    for(int i=1;i<=M;i++){
        int x; cin>>x;
        b.push_back(x);
    }
    for(int i=0;i<(1<<N-M);i++){
        if(check(i)){
            res=i; break;
        } 
    }
    if(res==-1) cout<<"No\n";
    else{
        cout<<"Yes\n";
        for(int i=0;i<N-M;i++){
            if(res&(1<<i)) cout<<2<<' ';
            else cout<<1<<' ';
        }
        cout<<'\n';
    }
}

void solve1()
{
    cin>>N>>M; int sum=0;
    for(int i=1;i<=N;i++){
        int x; cin>>x; sum^=x;
    }
    int num; cin>>num;
    if(sum==num){
        cout<<"Yes\n";
        for(int i=1;i<=N-M;i++) cout<<1<<' ';
        cout<<'\n';
    }
    else cout<<"No\n";
}
void solve2()
{
    
}

int main()
{
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    cin>>C>>T;
    if(C<=2) while(T--) solve();
    if(C==3) while(T--) solve1();
    if(C<=6&&C>=4) while(T--) solve2();
}

// g++ -std=gnu++14 -O2 -static night.cpp -o night
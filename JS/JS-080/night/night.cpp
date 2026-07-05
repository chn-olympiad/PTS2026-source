//10:37 I want 24 but i can't
#include<bits/stdc++.h>
using namespace std;
int c,T;
namespace C12{
    void solve(){
        int n,m;
        cin>>n>>m;
        deque<int> A,B;
        for(int i=0,x;i<n;i++)cin>>x,A.push_back(x);
        for(int i=0,x;i<m;i++)cin>>x,B.push_back(x);
        for(int i=0;i<(1<<(n-m));i++){
            deque<int> q=A;
            for(int j=0;j<(n-m);j++){
                if(i&(1<<j)){
                    int ra=q.back();
                    q.pop_back();
                    int rb=q.back();
                    q.pop_back();
                    q.push_front(ra^rb);
                }else{
                    int la=q.front();
                    q.pop_front();
                    int lb=q.front();
                    q.pop_front();
                    q.push_back(la^lb);
                }
            }
            if(q==B){
                cout<<"Yes\n";
                for(int j=0;j<(n-m);j++)
                    cout<<(((i>>j)&1)+1)<<' ';
                cout<<'\n';
                return;
            }
        }
        cout<<"No\n";
    }
}
namespace C3{
    void solve(){
        int n,m,s;
        cin>>n>>m,s=0;
        for(int i=0,x;i<n;i++)cin>>x,s^=x;
        for(int i=0,x;i<m;i++)cin>>x,s^=x;
        if(s){
            cout<<"No\n";
        }else{
            cout<<"Yes\n";
            for(int i=0;i<n-m;i++)cout<<"1 ";
            cout<<endl;
        }
    };
}
main(){
    freopen("night.in","r",stdin),freopen("night.out","w",stdout);
    cin>>c>>T;
    if(c<=2){
        while(T--)C12::solve();
        return 0;
    }
    if(c==3){
        while(T--)C3::solve();
        return 0;
    }
}
/*
g++ -std=gnu++14 -O2 night.cpp -o night
./night
*/
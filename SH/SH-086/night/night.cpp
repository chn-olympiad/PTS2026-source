#include<iostream>
#include<deque>
using namespace std;
const int N=252;
int c,t,n,m,x;
bool yes;
deque<int>a,b,a1;
bool check(int x){
    a1=a;
    for(int j=0;j<n-m;j++)
        if((x>>j)&1){
            int t=a1.front();
            a1.pop_front();
            a1.push_back(t^a1.front());
            a1.pop_front();
        }else{
            int t=a1.back();
            a1.pop_back();
            a1.push_front(t^a1.back());
            a1.pop_back();
        }
    while(!a1.empty()){
        if(a1.front()!=b.front())return false;
        a1.pop_front(),b.pop_front();
    }
    return true;
}
int main(){
    ios::sync_with_stdio(false),cin.tie(nullptr);
    freopen("night.in","r",stdin),freopen("night.out","w",stdout);
    cin>>c>>t;
    for(int ti=0;ti<t;ti++){
        cin>>n>>m;
        a.clear();
        for(int i=0;i<n;i++)
            cin>>x,a.push_back(x);
        b.clear();
        for(int i=0;i<m;i++)
            cin>>x,b.push_back(x);
        yes=false;
        for(int i=0;i<1<<n-m;i++)
            if(check(i)){
                yes=true;
                cout<<"Yes\n";
                for(int j=0;j<n-m;j++)cout<<2-((i>>j)&1)<<" ";
                cout<<"\n";
            }
        if(!yes)cout<<"No\n";
    }
    return 0;
}

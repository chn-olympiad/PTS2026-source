#include<bits/stdc++.h>
using namespace std;
const int N=255;
int T;
int n,m;
int a[N],b[N];
class SOL{
public:
    deque<int> dq;
    bool fl;
    vector<int> ope;
    void dfs(){
        if(fl)return;
        if(dq.size()==m){
            deque<int> la=dq;
            for(int i=1;i<=m;++i){
                if(la.front()!=b[i])return;
                la.pop_front();
            }
            fl=1;
            cout<<"Yes\n";
            for(int op:ope)cout<<op<<' ';
            cout<<'\n';
            return;
        }
        ope.push_back(1);
        int x=dq.front();dq.pop_front();
        int y=dq.front();dq.pop_front();
        dq.push_back(x^y);
        dfs();
        ope.back()=2;
        dq.pop_back();
        dq.push_front(y);dq.push_front(x);
        x=dq.back();dq.pop_back();
        y=dq.back();dq.pop_back();
        dq.push_front(x^y);
        dfs();
        ope.pop_back();
        dq.pop_front();dq.push_back(y);dq.push_back(x);
    }
    void sol(){
        fl=0;
        while(!dq.empty())dq.pop_front();
        for(int i=1;i<=n;++i){
            dq.push_back(a[i]);
        }
        dfs();
        if(!fl){
            cout<<"No\n";
        }
    }
}sol_bl;
int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);
    cin>>T;
    cin>>T;
    while(T--){
        cin>>n>>m;
        for(int i=1;i<=n;++i)cin>>a[i];
        for(int i=1;i<=m;++i)cin>>b[i];
        if(n<=16){
            sol_bl.sol();
            continue;
        }
        if(m==1){
            int s=0;
            for(int i=1;i<=n;++i){
                s^=a[i];
            }
            if(s==b[1]){
                cout<<"Yes\n";
                for(int i=1;i<=n-m;++i)cout<<"2 ";
                cout<<'\n';
            }
            else cout<<"No\n";
            continue;
        }
    }
    return 0;
}
/*
g++ -o night night.cpp -O2 -std=c++14 && time ./night
*/
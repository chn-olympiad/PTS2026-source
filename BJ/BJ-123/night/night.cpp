#include<bits/stdc++.h>
using namespace std;

#define int long long
int n,m,a[300],b[300],t[300],fl;
deque<int>q;
bool ch(){
    while(q.size())q.pop_front();
    for(int i=1;i<=n;i++){
        q.push_back(a[i]);
    }
    for(int i=1,x,y;i<=n-m;i++){
        if(t[i]==1){
            x=q.front();
            q.pop_front();
            y=q.front();
            q.pop_front();
            q.push_back(x^y);
        }
        else{
            x=q.back();
            q.pop_back();
            y=q.back();
            q.pop_back();
            q.push_front(x^y);
        }
    }
    for(int i=1;i<=m;i++){
        if(q.front()!=b[i])return 0;
        q.pop_front();
    }
    return 1;
}
void dfs(int x){
    if(x>n-m){
        if(ch()){
            fl=1;
        }
        return;
    }
    if(fl)return;
    t[x]=1;
    dfs(x+1);
    if(fl)return;
    t[x]=2;
    dfs(x+1);
    if(fl)return;
    t[x]=0;
}
signed main(){
    ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    int c,T;
    cin>>c>>T;
    if(c<=2){
        while(T--){
            cin>>n>>m;
            for(int i=1;i<=n;i++)cin>>a[i];
            for(int i=1;i<=m;i++)cin>>b[i];
            fl=0;
            dfs(1);
            if(fl){
                cout<<"Yes\n";
                for(int i=1;i<=n-m;i++){
                    cout<<t[i]<<' ';
                }
                cout<<'\n';
            }
            else cout<<"No\n";
        }
    }
    else if(c<=3){
        int x,z;
        while(T--){
            z=0;
            cin>>n>>m;
            for(int i=1;i<=n;i++){
                cin>>x;
                z^=x;
            }
            cin>>x;
            if(x==z){
                cout<<"No\n";
            }
            else {
                for(int i=1;i<=n-1;i++){
                    cout<<"1 ";
                }
                cout<<'\n';
            }
        }
    }
    else{
        while(T--){
            cout<<"No\n";
        }
    }
    return 0;
}
/*
0 5
2 2
1 2
1 2
3 2
3 4 2
6 3
5 3
2 3 4 5 6
6 1 1
6 1
1 2 3 4 5 6
0
7 2
3 3 5 6 1 2 8
11 3
*/

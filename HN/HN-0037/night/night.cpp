#include<bits/stdc++.h>
using namespace std;
vector<int> ans;
bool flag;
int n,m;
const int maxn = 1e5+114;
int a[maxn],b[maxn];
void dfs(int h,deque<int> seq){
    if(h==n-m){
        bool f=true;
        for(int i=0;i<m;i++){
            if(seq[i]!=b[i]) f=false;
        }
        if(f==true){
            flag=true;
        }
        return ;
    }
    deque<int> ls,rs;
    ls=rs=seq;
    int x=ls.front();
    ls.pop_front();
    int y=ls.front();
    ls.pop_front();
    ls.push_back(x^y);
    ans.push_back(1);
    dfs(h+1,ls);
    if(flag==true) return ;
    ans.pop_back();
    x=rs.back();
    rs.pop_back();
    y=rs.back();
    rs.pop_back();
    rs.push_front(x^y);
    ans.push_back(2);
    dfs(h+1,rs);
    if(flag==true) return ;
    ans.pop_back();
}
void work(){
    flag=false;
    ans.clear();
    cin>>n>>m;
    for(int i=0;i<n;i++) cin>>a[i];
    for(int i=0;i<m;i++) cin>>b[i];
    if(n>16){
        int x=0;
        for(int i=0;i<n;i++) x^=a[i];
        for(int i=0;i<m;i++) x^=b[i];
        if(x!=0){
            cout<<"No\n";
        }else{
            cout<<"Yes\n";
            for(int i=1;i<=n-m;i++) cout<<1<<" ";
            cout<<"\n";
        }
        return ;
    }
    deque<int> s;
    for(int i=0;i<n;i++) s.push_back(a[i]);
    dfs(0,s);
    if(flag==true){
        cout<<"Yes\n";
        for(int opt:ans) cout<<opt<<" ";
        cout<<"\n";
    }else cout<<"No\n";
}
int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    int c,t;
    cin>>c>>t;
    while(t--) work();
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
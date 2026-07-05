#include<bits/stdc++.h>
using namespace std;
int c,_,n,m;
bool solved;
int a[251]={},b[251]={},op[17]={},tmp[17]={},tot=0;
deque<int> dq;
bool check(){
    int tin=0;
    while(dq.size()){
        int x=dq.front();
        tmp[++tin]=x;
        dq.pop_front();
    }
    bool flag=1;
    for(int i=1;i<=m;i++){
        if(b[i]!=tmp[i])flag=0;
    }
    for(int i=tin;i>=1;i--)dq.push_front(tmp[i]);
    return flag;
}
void dfs(int curlen){
    if(solved)return ;
    if(curlen==m){
        solved=check();
        return ;
    }
    int x = dq.front(); dq.pop_front();
    int y = dq.front(); dq.pop_front();
    dq.push_back(x^y);
    op[++tot]=1;
    dfs(curlen-1);
    if(solved)return ;
    dq.pop_back();
    dq.push_front(y);
    dq.push_front(x);
    tot--;
    x = dq.back(); dq.pop_back();
    y = dq.back(); dq.pop_back();
    dq.push_front(x^y);
    op[++tot]=2;
    dfs(curlen-1);
    if(solved)return ;
    dq.pop_front();
    dq.push_back(y);
    dq.push_back(x);
    tot--;
}
int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    cin>>c>>_;
    while(_--){
        cin>>n>>m;
        for(int i=1;i<=n;i++)cin>>a[i];
        for(int i=1;i<=m;i++)cin>>b[i];
        if(c==3){
            int tmp1=0,tmp2=0;
            for(int i=1;i<=n;i++)tmp1^=a[i];
            for(int i=1;i<=m;i++)tmp2^=b[i];
            if(tmp1==tmp2){
                cout<<"Yes\n";
                for(int i=1;i<=n-m;i++)cout<<"1 ";
                cout<<'\n';
            }else{
                cout<<"No\n";
            }
        }else if(c==1||c==2){
            dq.clear();
            for(int i=1;i<=n;i++)dq.push_back(a[i]);
            solved=0;
            tot=0;
            dfs(n);
            if(solved)cout<<"Yes\n";
            else cout<<"No\n";
            if(solved){
                for(int i=1;i<=tot;i++)cout<<op[i]<<" ";
                cout<<'\n';
            }
        }else{
            cout<<"No\n";
        }
    }
    return 0;
}

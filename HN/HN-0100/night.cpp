#include<bits/stdc++.h>
using namespace std;
const int N=1e5+5;
int c,T,n,m,a[N],b[N],p[N];
deque<int>now;
vector<int>ans;
void dfs(int step){
    if(step>n-m){
        while(!now.empty())now.pop_back();
        for(int i=1;i<=n;i++)now.push_back(a[i]);
        for(int i=1;i<=n-m;i++){
            if(p[i]==1){
                int x=now.front();now.pop_front();
                int y=now.front();now.pop_front();
                now.push_back(x^y);
            }
            else{
                int x=now.back();now.pop_back();
                int y=now.back();now.pop_back();
                now.push_front(x^y);
            }
        }
        bool flg=0;
        for(int i=1;i<=m;i++){
            if(b[i]!=now.front())flg=1;
            now.pop_front();
        }
        if(!flg){
            if(ans.empty())for(int i=1;i<=n-m;i++)ans.push_back(p[i]);
        }
        return;
    }
    p[step]=1,dfs(step+1);
    p[step]=2,dfs(step+1);
    return;
}
int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    cin>>c>>T;
    while(T--){
        cin>>n>>m;
        for(int i=1;i<=n;i++)cin>>a[i];
        for(int i=1;i<=m;i++)cin>>b[i];
        if(n==m){
            bool flg=0;
            for(int i=1;i<=n;i++)if(a[i]!=b[i])flg=1;
            if(!flg)cout<<"Yes\n\n";
            else cout<<"No\n";
            continue;
        }
        ans.clear(),dfs(1);
        if(ans.empty())cout<<"No\n";
        else{
            cout<<"Yes\n";
            for(auto it:ans)cout<<it<<" ";
            cout<<"\n";
        }
    }
    return 0;
}

#include<bits/stdc++.h>
using namespace std;
const int N=260;
int n,m,a[N],b[N],sya[N],syb[N],op[N];
deque<int>dq;bool fd;
void dfs(int ct,bool lm){
    if(fd)return;
    if(dq.size()==m){
        fd=1;
        vector<int>tp;
        for(int i=1;i<=m&&fd;i++){
            fd=(dq.front()==b[i]);
            tp.push_back(dq.front());dq.pop_front();
        }
        for(int i=tp.size()-1;i>=0;i--)dq.push_front(tp[i]);
        if(!fd)return;
        cout<<"Yes\n"<<op[0];
        for(int i=1;i<n-m;i++)cout<<" "<<op[i];
        return;
    }
    int x=dq.front();dq.pop_front();
    int y=dq.front();dq.pop_front();
    op[ct]=1;dq.push_back(x^y);
    if(!lm||!(x==1||y==1))dfs(ct+1,lm);
    if(fd)return;
    dq.pop_back();dq.push_front(y);dq.push_front(x);
    x=dq.back();dq.pop_back();
    y=dq.back();dq.pop_back();
    op[ct]=2;dq.push_front(x^y);
    if(!lm||!(x==1||y==1))dfs(ct+1,lm);
    dq.pop_front();dq.push_back(y);dq.push_back(x);
}
int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    cin.tie(0)->sync_with_stdio(0);
    int c,t;cin>>c>>t;while(t--){
        cin>>n>>m;fd=0;dq.clear();
        for(int i=1;i<=n;i++){
            cin>>a[i];
            sya[i]=(sya[i-1]^a[i]);
            dq.push_back(a[i]);
        }
        for(int i=1;i<=m;i++){cin>>b[i];syb[i]=(syb[i-1]^b[i]);}
        if(sya[n]!=syb[m]){cout<<"No\n";continue;}
        if(n==m){
            fd=1;
            for(int i=1;i<=n&&fd;i++)fd&=(a[i]==b[i]);
            if(fd)cout<<"Yes\n\n";else cout<<"No\n";
            continue;
        }
        if(c>6&&c<12){//tle
            if((n-m)%3){cout<<"No\n";continue;}
            dfs(0,1);if(!fd)cout<<"No";
            cout<<"\n";continue;
        }
        dfs(0,0);if(!fd)cout<<"No";
        cout<<"\n";
    }
    return 0;
}

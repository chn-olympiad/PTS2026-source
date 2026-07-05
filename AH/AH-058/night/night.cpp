#include<iostream>
#include<cstdio>
#include<queue>
#include<vector>
#include<map>
using namespace std;
int C,n,m;
void solve(){
    int n,m;
    cin>>n>>m;
    map<vector<int>,int>mp;
    queue<pair<vector<int>,vector<int> > >q;
    vector<int>s,t;
    for(int i=1;i<=n;i++){
        int u;
        cin>>u;
        s.push_back(u);
    }
    for(int j=1;j<=m;j++){
        int v;
        cin>>v;
        t.push_back(v);
    }
    q.push({s,vector<int>()});
    mp[s]=1;
    while(q.size()){
        auto p=q.front();
        q.pop();
        vector<int>x=p.first;
        vector<int>y=p.second;
        if(x==t){
            cout<<"Yes\n";
            for(int i=0;i<y.size();i++)cout<<y[i]<<" ";
            cout<<endl;
            return;
        }
        if(x.size()>=2){
            x.push_back(x[0]^x[1]);
            x.erase(x.begin(),x.begin()+2);
            y.push_back(1);
            if(mp[x]==0){
                mp[x]=1;
                q.push({x,y});
            }
            x=p.first;
            y=p.second;
            int a=x.back(),b;
            x.pop_back();
            b=x.back();
            x.pop_back();
            x.insert(x.begin(),a^b);
            y.push_back(2);
            if(mp[x]==0){
                mp[x]=1;
                q.push({x,y});
            }
        }
    }
    cout<<"No\n";
}
int a[1145],b[1145];
void solve2(){
    cin>>n>>m;
    int sum=0;
    for(int i=1;i<=n;i++){
        cin>>a[i];
        sum^=a[i];
    }
    for(int j=1;j<=m;j++){
        cin>>b[j];
        if(j!=1)b[1]^=b[j];
    }
    if(sum==b[1]){
        cout<<"Yes\n";
        for(int i=1;i<n;i++)cout<<"1 ";
        cout<<endl;
    }else{
        cout<<"No\n";
    }
}
int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    int T;
    cin>>C>>T;
    while(T--){
        if(C<=2)solve();
        else solve2();
    }
    fclose(stdin);
    fclose(stdout);
    return 0;
}

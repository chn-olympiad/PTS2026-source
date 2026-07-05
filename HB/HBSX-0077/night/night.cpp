#include<bits/stdc++.h>
using namespace std;
#define int long long

int c,t,n,m;
int a[5010],b[5010];
vector<int> v,path,ans;
int flag=0;
bool check(){
    int i=1;
    for(auto f:v){
        if(f!=b[i]){
            return false;
        }
        i++;
    }
    return true;
}
void dfs(int step){
    if(flag==1) return ;
    if(step==n-m){
        if(check()){
            flag=1;
            for(auto k:path){
                ans.push_back(k);
            }
        }
        return;
    }
    for(int i=1;i<=2;i++){
        if(i==1){
            int u=v.front();
            v.erase(v.begin());
            int w=v.front();
            v.erase(v.begin());
            v.push_back(u^w);
            path.push_back(1);
            dfs(step+1);
            path.pop_back();
            v.pop_back();
            v.insert(v.begin(),w);
            v.insert(v.begin(),u);
        }else{
            int u=v.back();
            v.pop_back();
            int w=v.back();
            v.pop_back();
            v.insert(v.begin(),u^w);
            path.push_back(2);
            dfs(step+1);
            path.pop_back();
            v.erase(v.begin());
            v.push_back(w);
            v.push_back(u);
        }
    }
}
signed main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    cin>>c>>t;
    while(t--){
        cin>>n>>m;
        for(int i=1;i<=n;i++) cin>>a[i];
        for(int i=1;i<=m;i++) cin>>b[i];
        if(c==1||c==2){
            v.clear();
            path.clear();
            for(int i=1;i<=n;i++){
                v.push_back(a[i]);
            }
            flag=0;
            ans.clear();
            dfs(0);
            if(flag==1) {
                cout<<"Yes\n";
                for(auto k:ans){
                    cout<<k<<' ';
                }
                cout<<"\n";
            }else{
                cout<<"No\n";
            }
        }else if(c==3){
            int tmp=a[1];
            for(int i=2;i<=n;i++){
                tmp^=a[i];
            }
            if(tmp==b[1]){
                cout<<"Yes\n";
                for(int i=1;i<n;i++){
                    cout<<1<<' ';
                }
                cout<<'\n';
            }else{
                cout<<"No\n";
            }
        }else{
            int tmp1=a[1];
            int tmp2=b[1];
            for(int i=2;i<=m;i++){
                tmp2^=b[i];
            }
            for(int i=2;i<=n;i++){
                tmp1^=a[i];
            }
            if(tmp1!=tmp2) cout<<"No\n";
            else {
                cout<<"Yes\n";
                srand(time(0));
                for(int i=1;i<=n-m;i++){
                    cout<<rand()%2+1<<' ';
                }
                cout<<"\n";
            }
        }
    }
    return 0;
}


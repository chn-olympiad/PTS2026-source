#include<iostream>
#include<algorithm>
#include<vector>

using namespace std;

int n,m;
int a[255];
int b[255];

vector<int>ans;
static inline bool dfs(const vector<int>&vec){
    if((int)vec.size()==m){
        for(int i=0;i<(int)vec.size();++i)
            if(vec[i]!=b[i+1])
                return false;
        return true;
    }
    vector<int>nxt;
    for(int i=2;i<(int)vec.size();++i)
        nxt.push_back(vec[i]);
    nxt.push_back(vec[0]^vec[1]);
    if(dfs(nxt)){
        ans.push_back(1);
        return true;
    }
    nxt.clear();
    nxt.push_back(vec[vec.size()-1]^vec[vec.size()-2]);
    for(int i=0;i+2<(int)vec.size();++i)
        nxt.push_back(vec[i]);
    if(dfs(nxt)){
        ans.push_back(2);
        return true;
    }
    return false;
}
static inline void solveBF(){
    ans.clear();
    vector<int>ori(a+1,a+n+1);
    if(dfs(ori)){
        cout<<"Yes\n";
        reverse(ans.begin(),ans.end());
        for(auto x:ans)
            cout<<x<<' ';
        cout<<'\n';
    }else{
        cout<<"No\n";
    }
}

signed main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    ios::sync_with_stdio(false);
    cin.tie(0);
    int _id,T;
    cin>>_id>>T;
    while(T--){
        cin>>n>>m;
        for(int i=1;i<=n;++i)
            cin>>a[i];
        for(int i=1;i<=m;++i)
            cin>>b[i];
        if(m==1){
            int w=0;
            for(int i=1;i<=n;++i)
                w^=a[i];
            if(w==b[1]){
                cout<<"Yes\n";
                for(int i=1;i<n;++i)
                    cout<<"1 ";
                cout<<'\n';
            }else{
                cout<<"No\n";
            }
        }else if(1<=_id&&_id<=2){
            solveBF();
        }
    }
    return 0;
}
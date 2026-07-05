#include<bits/stdc++.h>
#define int long long
//const int mod=998244353;
using namespace std;
int n,m;
int a[259];
int b[259];
bool tg;
void dfs(vector<int> s){
    if(s.size()==m){
        for(int i=0;i<m;i++){
            if(s[i]!=b[i+1]){
                return;
            }
        }
        tg=1;
        cout<<"Yes"<<endl;
        for(int i=1;i<=n-m;i++){
            cout<<1<<" ";
        }
        cout<<endl;
        return;
    }
    vector<int> t;
    t.clear();
    for(int i=2;i<s.size();i++){
        t.push_back(s[i]);
    }
    t.push_back(s[0]^s[1]);
    dfs(t);
    if(tg){
        return;
    }
    t.clear();
    for(int i=0;i<s.size()-2;i++){
        t.push_back(s[i]);
    }
    t.push_back(s[s.size()-1]^s[s.size()-2]);
    dfs(t);
}
void _main(){
    cin>>n>>m;
    int ans;
    ans=0;
    for(int i=1;i<=n;i++){
        cin>>a[i];
        ans^=a[i];
    }
    for(int i=1;i<=m;i++){
        cin>>b[i];
        ans^=b[i];
    }
    if(ans){
        cout<<"No"<<endl;
        return;
    }
    if(m==1){
        cout<<"Yes"<<endl;
        for(int i=1;i<=n-m;i++){
            cout<<1<<" ";
        }
        cout<<endl;
        return;
    }
    if(m!=2){
        tg=0;
        vector<int> s;
        s.clear();
        for(int i=1;i<=n;i++){
            s.push_back(a[i]);
        }
        dfs(s);
        if(!tg){
            cout<<"No"<<endl;
        }
        return;
    }
    for(int i=0;i<n;i++){
        for(int j=i+1;j<=n;j++){
            if(i%3==(n-j)%3){
                continue;
            }
            if((j-i)%3==0){
                continue;
            }
            int ans;
            ans=0;
            for(int c=1;c<=i;c++){
                ans^=a[c];
            }
            for(int c=j+1;c<=n;c++){
                ans^=a[c];
            }
            bool fl;
            fl=1;
            if((i%3-(n-j)%3+3)%3==1){
                fl=0;
            }
            if((j-i)%3==2){
                fl^=1;
            }
            if(!fl){
                if(ans==b[1]){
                    cout<<"Yes"<<endl;
                    for(int i=1;i<=n-m;i++){
                        cout<<1<<" ";
                    }
                    cout<<endl;
                    return;
                }
            }else{
                if(ans==b[2]){
                    cout<<"Yes"<<endl;
                    for(int i=1;i<=n-m;i++){
                        cout<<1<<" ";
                    }
                    cout<<endl;
                    return;
                }
            }
        }
    }
    cout<<"No"<<endl;
}
signed main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    std::ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    int c,t;
    cin>>c>>t;
    while(t--){
        _main();
    }
    return 0;
}

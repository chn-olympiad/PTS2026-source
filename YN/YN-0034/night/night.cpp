#include <bits/stdc++.h>
#define int long long
using namespace std;
int c,t;
int n,m,sum;
vector<int>v1,v2,dp,sol;
bool ans;
void solve(int a,int b,int cnt)
{
    if(ans==1)return ;
    if(cnt>sum)return ;
    if(a==b){
//        for(auto i : dp)cout<<i<<" ";
        for(int i=0;i<a;i++){
            if(v1[i]!=v2[i]){
                return ;
            }
        }
//        for(auto i : v1){
//            cout<<i<<" ";
//        }cout<<endl;
//        for(auto i : v2){
//            cout<<i<<" ";
//        }cout<<endl;
        ans=1;
        for(auto i : dp){
            sol.push_back(i);
        }
        return ;
    }
    int blg=v1[a-1]^v1[a-2];
//    cout<<v1[a-1]<<" "<<v1[a-2]<<endl;
    int w=v1[a-1],u=v1[a-2];
    v1.pop_back();
    v1.pop_back();
    v1.insert(v1.begin(),blg);
    dp.push_back(2);
//    for(auto i : v1)cout<<i<<" ";
//    cout<<endl;
    solve(a-1,b,cnt+1);
    dp.pop_back();
    v1.push_back(u);
    v1.push_back(w);
    v1.erase(v1.begin());
    int blog=v1[0]^v1[1];
    int x=v1[0],y=v1[1];
    v1.erase(v1.begin());
    v1.erase(v1.begin());
    v1.push_back(blog);
    dp.push_back(1);
    solve(a-1,b,cnt+1);
    dp.pop_back();
    v1.pop_back();
    v1.insert(v1.begin(),y);
    v1.insert(v1.begin(),x);
}
signed main()
{
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);
    cin>>c>>t;
    while(t--){
        ans=0;
        v1.clear();
        v2.clear();
        dp.clear();
        sol.clear();
        cin>>n>>m;
        for(int i=1;i<=n;i++){
            int x;
            cin>>x;
            v1.push_back(x);
        }
        for(int i=1;i<=m;i++){
            int x;
            cin>>x;
            v2.push_back(x);
        }
        if(c>2){
            cout<<"No"<<endl;
        }
        else{
           sum=n-m;
        solve(n,m,0);
        if(ans){
            cout<<"Yes"<<endl;
            for(auto i : sol){
                cout<<i<<" ";
            }cout<<endl;
        }
        else{
            cout<<"No"<<endl;
        }
        }

    }
    return 0;
}

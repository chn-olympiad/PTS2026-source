#include<bits/stdc++.h>
using namespace std;
int c[100005],g;
vector<int> tr[100005];
int solve(int s,int t,int r){
    if (s==t) return 1;
    if (s==g){
        if (r>=2) return 1;
        else return 0;
    }
    else{
        if (t==g&&r>=2) return 1;
        else if (r>=3) return 1;
        else return 0;
    }
}
int solve2(int s,int t,int r){
    int ans=0;
    if (s!=g) ans+=solve(s,s,r);
    if (t!=g) ans+=solve(s,t,r);
    ans+=solve(s,g,r);
    return ans;
}
int main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    int C;
    cin>>C;
    int n;
    cin>>n;
    for (int i=1;i<n;i++){
        int u,v;
        cin>>u>>v;
        tr[u].push_back(v);
        tr[v].push_back(u);
        c[u]++,c[v]++;
    }
    for (int i=1;i<=n;i++){
        if (c[i]>1){
            g=i;
            break;
        }
    }
    int Q;
    cin>>Q;
    while (Q--){
        int s,t,ox,oy,r,ans=0;
        cin>>s>>t>>ox>>oy>>r;
        if (s==t) cout<<1<<endl;
        else if (ox==0&&oy==0){
            ans=solve(s,t,r);
        }
        else if (ox==0&&oy==1){
            ans=solve2(s,t,r);
        }
        else if (ox==1&&oy==0){
            ans=solve2(s,t,r);
        }
        else{
            if (s!=g) ans+=solve2(s,t,r);
            if (t!=g) ans+=solve(t,s,r);
            ans++;
            if (r>=2){
                if (s!=g) ans++;
                if (t!=g) ans++;
            }
        }
        cout<<ans<<endl;
    }
    return 0;
}
/*
0
6
1 2
2 3
2 4
2 5
2 6
*/

#include "starmap.h"
#include<bits/stdc++.h>
using namespace std;
const int N=500;
int a[N+2][N+2];
int b[N+2][N+2];
int flag[N+2];
void init(int c, int t) {
    return;
}
stack<int> st;
int vis[N+2];
bool dfs(int u,int fa,int n){
    if(vis[u]){
        return 1;
    }
    st.push(u);
    vis[u]=1;
    for(int i=1;i<=n;i++) if(i!=fa){
        int x=u,y=i;
        if(x>y) swap(x,y);
        if(!b[x][y]) continue;
        if(dfs(i,u,n)){
            vis[u]=0;
            return 1;
        }
    }
    vis[u]=0;
    st.pop();
    return 0;
}
void change(int x,int y){
    if(x>y) swap(x,y);
    b[x][y]^=1;
}
void add(int x,int y,int z){
    invert({x,y,z});
    change(x,y);
    change(y,z);
    change(x,z);
}
random_device rd;
mt19937 rnd(rd());
double rand(double l,double r){
    return uniform_real_distribution<double>(l,r)(rnd);
}
void starmap(int n, int m, int k, int p, vector<int> u, vector<int> v) {
    for(int i=1;i<=n;i++){
        flag[i]=0;
        for(int j=i+1;j<=n;j++){
            a[i][j]=0;
        }
    }
    for(int i=0;i<m;i++){
        a[u[i]][v[i]]=a[v[i]][u[i]]=1;
        flag[u[i]]^=1;
        flag[v[i]]^=1;
    }
    if(k==2){
        report(n*(n-1)/2);
        for(int i=1;i<=n;i++){
            for(int j=i+1;j<=n;j++) if(!a[i][j]){
                invert({i,j});
            }
        }
    }
    else if(k==3){
        int cnt=0;
        for(int i=1;i<=n;i++) cnt+=flag[i];
        if(n&1) report(n*(n-1)/2-cnt/2);
        else report(n*(n-1)/2-(n-cnt)/2);
        for(int i=1;i<=n;i++){
            for(int j=i+1;j<=n;j++){
                b[i][j]=1;
            }
        }
        vector<int> temp;
        for(int i=1;i<=n;i++) if((~n&1)^flag[i]) temp.emplace_back(i);
        for(int i=0;i<temp.size();i+=2){
            b[temp[i]][temp[i+1]]=0;
        }
        for(int i=1;i<=n;i++){
            for(int j=i+1;j<=n;j++){
                b[i][j]^=a[i][j];
            }
        }
        for(int i=1;i<=n;i++){
            while(dfs(i,0,n)){
                int now=st.top();
                st.pop();
                add(i,now,st.top());
                while(st.top()!=i){
                    now=st.top();
                    st.pop();
                    if(st.top()==i) break;
                    add(i,now,st.top());
                }
                st.pop();
            }
        }
    }
    else{
        int ans=0;
        set<vector<int>> op;
        for(int i=1;i<=n;i++){
            for(int j=i+1;j<=n;j++){
                ans+=a[i][j];
            }
        }
        int now=ans;
        set<vector<int>> temp;
        for(long double T=1e3;T>1e-15;T*=0.99995){
            vector<int> p(n);
            for(int i=0;i<n;i++){
                p[i]=i+1;
            }
            shuffle(p.begin(),p.end(),rnd);
            vector<int> S;
            for(int i=0;i<k;i++){
                S.emplace_back(p[i]);
            }
            int delta=0;
            for(int i:S){
                for(int j:S) if(i<j){
                    if(a[i][j]) delta--;
                    else delta++;
                }
            }
            if(exp(delta/T)>rand(0,1)){
                if(temp.find(S)!=temp.end()){
                    temp.erase(S);
                }
                else{
                    temp.insert(S);
                }
                for(int i:S){
                    for(int j:S) if(i<j){
                        a[i][j]^=1;
                    }
                }
                now+=delta;
            }
            if(now>ans){
                ans=now;
                op=temp;
            }
        }
        report(ans);
        // cout<<ans<<endl;
        if(op.size()>p) return;
        for(auto i:op){
            // for(int j:i){
            //     cout<<j<<" ";
            // }
            // cout<<"\n";
            invert(i);
        }
    }
}

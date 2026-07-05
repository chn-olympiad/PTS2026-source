#include<bits/stdc++.h>
using namespace std;
constexpr int N=1e6+7;
int id,n,m,root;
int ls[N],nx[N],to[N],cnt,num[N];
int f(int s,int t){
    if(s==root&&t==root) return 1+0;
    if(s==root) return 1+1;
    if(t==root) return 1+1;
    if(s==t) return 1+0;
    return 1+2;
}
int main(){
    ios::sync_with_stdio(false),cin.tie(nullptr),cout.tie(nullptr);
    cin>>id>>n;
    if(id==1){
        for(int i=1,u,v;i<n;++i){
            cin>>u>>v;
            nx[++cnt]=ls[u],to[ls[u]=cnt]=v;
            nx[++cnt]=ls[v],to[ls[v]=cnt]=u;
            num[u]++;
            num[v]++;
        }
        for(int i=1;i<=n;++i)if(num[i]==n-1)
            root=i;
        cin>>m;
        for(int i=1,s,t,ox,oy,r;i<=m;++i){
            cin>>s>>t>>ox>>oy>>r;
            if(ox==0&&oy==0){cout<<(f(s,t)<=r)<<"\n";continue;}
            if(ox==0){
                if(s==root&&t==root){
                    cout<<(f(s,t)<=r)<<"\n";
                    continue;
                }
                if(s==root||t==root){
                    cout<<(f(s,s)<=r)+(f(s,t)<=r)<<"\n";
                    continue;
                }
                if(s==t){
                    cout<<(f(s,s)<=r)<<"\n";
                    continue;
                }
                cout<<(f(s,s)<=r)+(f(s,root)<=r)+(f(s,t)<=r)<<"\n";
            }
            if(oy==0){
                if(s==root&&t==root){
                    cout<<(f(s,t)<=r)<<"\n";
                    continue;
                }
                if(s==root||t==root){
                    cout<<(f(s,t)<=r)+(f(t,t)<=r)<<"\n";
                    continue;
                }
                if(s==t){
                    cout<<(f(s,s)<=r)<<"\n";
                    continue;
                }
                cout<<(f(s,t)<=r)+(f(root,t)<=r)+(f(t,t)<=r)<<"\n";
            }
            if(s==root&&t==root){
                cout<<(f(s,t)<=r)<<"\n";
                continue;
            }
            if(s==root||t==root){
                cout<<(f(s,t)<=r)+(f(t,t)<=r)+(f(s,s)<=r)+(f(s,t)<=r)<<"\n";
                continue;
            }
            if(s==t){
                cout<<(f(s,t)<=r)<<"\n";
                continue;
            }
            cout<<(f(s,s)<=r)+(f(s,root)<=r)+(f(s,t)<=r)+(f(s,t)<=r)+(f(root,t)<=r)+(f(t,t)<=r)<<"\n";
        }
        return 0;
    }
    if(id==2){
        for(int i=1,u,v;i<n;++i){
            cin>>u>>v;
            nx[++cnt]=ls[u],to[ls[u]=cnt]=v;
            nx[++cnt]=ls[v],to[ls[v]=cnt]=u;
        }
    }
}
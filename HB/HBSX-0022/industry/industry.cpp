#include<bits/stdc++.h>
using namespace std;
int c,n,m,d[100005],f[100005][18],id[2005],idx;
vector<int> e[100005];
struct node{
    int dep;
    vector<int> h;
}h[2005];
void dfs(int x){
    for(int i=1;i<=17;i++)f[x][i]=f[f[x][i-1]][i-1];
    for(auto i:e[x])if(!d[i]){
        d[i]=d[x]+1;
        f[i][0]=x;
        dfs(i);
    }
}
int lca(int x,int y){
    if(d[x]>d[y])swap(x,y);
    for(int i=17;~i;i--)if(d[f[y][i]]>=d[x])y=f[y][i];
    if(x==y)return x;
    for(int i=17;~i;i--)if(f[x][i]!=f[y][i])x=f[x][i],y=f[y][i];
    return f[x][0];
}
int cmp(int x,int y){
    if(h[x].dep>h[y].dep)return 1;
    if(h[x].dep<h[y].dep)return 3;
    for(int i=0;;i++){
        if(h[x].h.size()==i&&h[y].h.size()==i)return 2;
        if(h[x].h.size()==i)return 3;
        if(h[y].h.size()==i)return 1;
        int tmp=cmp(h[x].h[i],h[y].h[i]);
        if(tmp==1)return 1;
        if(tmp==3)return 3;
    }
}
void dfs1(int x,int y){
    h[x].h.clear();
    h[x].dep=0;
    if(x!=y&&e[x].size()==1){
        h[x].dep=1;
        return;
    }
    for(auto i:e[x])if(i!=y){
        dfs1(i,x);
        h[x].dep=max(h[x].dep,h[i].dep+1);
        for(auto j:h[i].h)h[x].h.push_back(j);
        h[x].h.push_back(i);
    }
    sort(h[x].h.begin(),h[x].h.end(),[](int x,int y){return (cmp(x,y)==1);});
}
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    cin>>c>>n;
    for(int i=1;i<n;i++){
        int x,y;
        cin>>x>>y;
        e[x].push_back(y);
        e[y].push_back(x);
    }
    if(c==1){
        int rt1;
        for(int i=1;i<=n;i++)if(e[i].size()==n-1){rt1=i;break;}
        cin>>m;
        auto f=[rt1](int x,int y){
            if(x==rt1){
                if(y==rt1)return 1;
                return 2;
            }
            if(x==y)return 1;
            if(y==rt1)return 2;
            return 3;
        };
        while(m--){
            int s,t,op1,op2,lim,ans=0;
            cin>>s>>t>>op1>>op2>>lim;
            if(!op1||(op1&&s==t)){
                if(!op2)ans+=(f(s,t)<=lim);
                else{
                    if(s==t)ans+=(f(s,t)<=lim);
                    else{
                        ans+=(f(s,rt1)<=lim);
                        if(s!=rt1)ans+=(f(s,s)<=lim);
                        if(t!=rt1)ans+=(f(s,t)<=lim);
                    }
                }
            }else{
                if(!op2)ans+=(f(rt1,t)<=lim);
                else{
                    if(s==t)ans+=(f(rt1,t)<=lim);
                    else{
                        ans+=(f(rt1,rt1)<=lim);
                        if(s!=rt1)ans+=(f(rt1,s)<=lim);
                        if(t!=rt1)ans+=(f(rt1,t)<=lim);
                    }
                }if(s!=rt1){
                    if(!op2)ans+=(f(s,t)<=lim);
                    else{
                        if(s==t)ans+=(f(s,t)<=lim);
                        else{
                            ans+=(f(s,rt1)<=lim);
                            if(s!=rt1)ans+=(f(s,s)<=lim);
                            if(t!=rt1)ans+=(f(s,t)<=lim);
                        }
                    }
                }if(t!=rt1){
                    if(!op2)ans+=(f(t,t)<=lim);
                    else{
                        if(s==t)ans+=(f(t,t)<=lim);
                        else{
                            ans+=(f(t,rt1)<=lim);
                            if(s!=rt1)ans+=(f(t,s)<=lim);
                            if(t!=rt1)ans+=(f(t,t)<=lim);
                        }
                    }
                }
            }
            cout<<ans<<endl;
        }
    }
    else if(c==2){
        d[1]=1;
        dfs(1);
        cin>>m;
        while(m--){
            int s,t,op1,op2,lim;
            cin>>s>>t>>op1>>op2>>lim;
            if(!op1){
                if(!op2)cout<<(s==t)<<endl;
                if(op2)cout<<"1\n";
            }else{
                if(!op2)cout<<"1\n";
                else{
                    int fa=lca(s,t);
                    cout<<d[s]+d[t]-2*d[fa]+1<<endl;
                }
            }
        }
    }
    else{
        cin>>m;
        while(m--){
            int s,t,op1,op2,lim;
            cin>>s>>t>>op1>>op2>>lim;
            dfs1(s,s);
            int cnt=1;
            for(int i=1;i<=n;i++)cnt+=(cmp(i,t)==1);
            cout<<(cnt<=lim)<<endl;
        }
    }
    return 0;
}
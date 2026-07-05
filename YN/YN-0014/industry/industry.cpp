#include<bits/stdc++.h>
using namespace std;
const int N=1e5+5;
int c,n,q,siz[N],in[N],cent;
vector<int>e[N];
void dfs(int x,int f){
    siz[x]=1;
    for(int i=0;i<e[x].size();i++){
        int v=e[x][i];
        if(v==f)continue;
        dfs(v,x);
        siz[x]+=siz[v];
    }
}
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    cin>>c;
    if(c==1){
        cin>>n;
        for(int i=1;i<n;i++){
            int x,y;
            cin>>x>>y;
            e[x].push_back(y);
            e[y].push_back(x);
            in[x]++;
            in[y]++;
            if(in[x]>1)cent=x;
            if(in[y]>1)cent=y;
        }
        cin>>q;
        for(int i=1;i<=q;i++){
            int s,t,posx,posy,rk;
            cin>>s>>t>>posx>>posy>>rk;
            int res=0;
            vector<int>a,b;
            if(posx==0)a.push_back(s);
            else{
                if(s==cent||t==cent){
                    a.push_back(s);
                    a.push_back(t);
                }
                else{
                    a.push_back(s);
                    a.push_back(t);
                    a.push_back(cent);
                }
            }
            if(posy==0)b.push_back(t);
            else{
                if(s==cent||t==cent){
                    b.push_back(s);
                    b.push_back(t);
                }
                else{
                    b.push_back(s);
                    b.push_back(t);
                    b.push_back(cent);
                }
            }
            for(int j=0;j<a.size();j++){
                for(int k=0;k<b.size();k++){
                    int u=a[j],v=b[k];
                    if(u==v)res++;
                    else if(u==cent)res+=(rk>1);
                    else{
                        if(v==cent)res+=(rk>1);
                        else res+=(rk>2);
                    }
                }
            }
            cout<<res<<'\n';
        }
        return 0;
    }
    cin>>n;
    for(int i=1;i<n;i++){
        int x,y;
        cin>>x>>y;
        e[x].push_back(y);
        e[y].push_back(x);
    }
    cin>>q;
    for(int i=1;i<=q;i++){
        int s,t,posx,posy,rk;
        cin>>s>>t>>posx>>posy>>rk;
        dfs(s,0);
        int sum=1;
        for(int j=1;j<=n;j++)sum+=(siz[j]>siz[t]);
        cout<<(sum<=rk)<<'\n';
    }
    return 0;
}

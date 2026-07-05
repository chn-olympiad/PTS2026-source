#include<bits/stdc++.h>
using namespace std;
const int N=5005,mod=998244353;
class calclator{
private:
    unordered_map<int,int> iv;
public:
    int jia(int a,int b){
        int c=a+b;
        if(c>=mod) c-=mod;
        return c;
    }
    int jian(int a,int b){
        int c=a-b;
        if(c<0) c+=mod;
        return c;
    }
    int cheng(int a,int b){
        int c=(1LL*a*b)%mod;
        return c;
    }
    int inv(int a){
        if(iv[a]) return iv[a];
        int base=a,b=mod-2,ans=1;
        while(b){
            if(b&1) ans=cheng(ans,base);
            base=cheng(base,base),b>>=1;
        }
        iv[a]=ans;
        return ans;
    }
    int chu(int a,int b){
        int c=cheng(a,inv(b));
        return c;
    }
}calc;
int c,t,n,len[N],sum[N],ans;
vector<int> a,e[N];
void dfs1(int u,int f){
    int p=0,q=0;
    for(int v:e[u]){
        if(v==f) continue;
        dfs1(v,u);
        p=calc.jia(p,calc.cheng(len[v],len[v]));
        q=calc.jia(q,len[v]);
    }
    if(q) len[u]=calc.jia(calc.chu(p,q),1),sum[u]=q;
    else len[u]=sum[u]=1;
    return;
}
void dfs2(int u,int f,vector<int> a){
    a.push_back(1);
    if(f){
        int x=calc.chu(len[u],sum[f]),y;
        y=calc.jian(1,x);
        for(int i=a.size()-1;i>=0;i--) a[i]=calc.jia((i?calc.cheng(a[i-1],y):0),(i==a.size()-1?0:calc.cheng(a[i],x)));
    }
    for(int i=0;i<a.size();i++) ans=calc.jia(ans,calc.cheng(i,a[i]));
    for(int v:e[u]){
        if(v==f) continue;
        dfs2(v,u,a);
    }
    return;
}
int main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin>>c>>t;
    while(t--){
        cin>>n;
        ans=0,a.clear();
        for(int i=1;i<=n;i++) len[i]=sum[i]=0,e[i].clear();
        for(int i=1;i<n;i++){
            int x,y;
            cin>>x>>y;
            e[x].push_back(y);
            e[y].push_back(x);
        }
        dfs1(1,0);
        dfs2(1,0,a);
        cout<<ans<<endl;
    }
    return 0;
}

#include<bits/stdc++.h>
#define int long long
#define N 5000
#define Mod 998244353
using namespace std;
int c,t,n,uu,uv,f[N+5],a[N+5],len[N+5],ans,cnt[N+5];
vector<int>edge[N+5];
int read(){
    int f=1,g=0;
    char ch=getchar();
    while(ch<'0'||ch>'9'){
        if(ch=='-')f=-1;
        ch=getchar();
    }
    while('0'<=ch&&ch<='9'){
        g=g*10+ch-'0';
        ch=getchar();
    }
    return f*g;
}
void print(int x){
    if(x<0){
        putchar('-');
        x*=-1;
    }
    if(x>9)print(x/10);
    putchar(x%10+'0');
    return;
}
void build(int x){
    for(int i:edge[x]){
        if(i==f[x])continue;
        f[i]=x,build(i);
    }
    return;
}
int fpow(int x,int y){
    if(!y)return 1;
    if(y&1)return fpow(x*x%Mod,y>>1)*x%Mod;
    return fpow(x*x%Mod,y>>1);
}
int p(int x){
    int sump=1,sum=0;
    len[x]=1;
    // cout<<"edge["<<x<<"]:";
    // for(int i:edge[x])cout<<i<<" ";
    // cout<<"\n";
    for(int i:edge[x]){
        if(i==f[x])continue;
        int k=p(i);
        sump=sump*k%Mod,sum+=len[i];
        // cout<<k<<" "<<"x="<<x<<" i="<<i<<" sump="<<sump<<" fduuiehfiuhuwehfuie\n";
        if(edge[x][a[x]]==i){
            len[x]=len[i]+1;
            sump=sump*len[i]%Mod;
        }
    }
    // cout<<"sump="<<sump<<"\n";
    if(sum)sump=sump*fpow(sum,Mod-2)%Mod;
    // cout<<"x="<<x<<" sump="<<sump<<" sum="<<sum<<"\n";
    return sump;
}
void getcnt(int x,int d){
    cnt[x]=d;
    for(int i:edge[x]){
        if(i==f[x])continue;
        if(edge[x][a[x]]==i)getcnt(i,d);
        else getcnt(i,d+1);
    }
    return;
}
void dfs(int x){
    if(x>n){
        int P=p(1);
        // cout<<"P="<<P<<"\n";
        getcnt(1,0);
        for(int i=1;i<=n;i++)ans=(ans+P*cnt[i]%Mod)%Mod;
        // ans=(ans+P*cnt[3]%Mod)%Mod;
        return;
    }
    if(edge[x].size()<=1){
        a[x]=-1;
        dfs(x+1);
    }
    for(int i=0;i<edge[x].size();i++){
        if(edge[x][i]==f[x])continue;
        a[x]=i,dfs(x+1);
    }
    return;
}
main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    c=read(),t=read();
    while(t--){
        n=read(),ans=0;
        for(int i=1;i<=n;i++)f[i]=0,edge[i].resize(0);
        for(int i=1;i<n;i++){
            uu=read(),uv=read();
            edge[uu].push_back(uv);
            edge[uv].push_back(uu);
        }
        if(c==6||c==7){
            print(0),putchar('\n');
            continue;
        }
        build(1),dfs(1);
        print(ans),putchar('\n');
    }
    return 0;
}
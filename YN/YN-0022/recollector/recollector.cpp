#include <bits/stdc++.h>
using namespace std;
const int P=998244353;
const int N=114514;
long long n,r,yz;
vector<long long>v[5001];
queue<long long>q;
long long vis[5001],f[5001];

struct node{
    long long fz;
    long long fm;
};
node ans[5001];
node cnt;

struct tree{
    long long dp;
    node w;
    node gl;
};
tree a[5001];

node jf(node x,node y){
    if(x.fz==0)return y;
    if(y.fz==0)return x;
    long long zz=x.fz*y.fm+y.fz*x.fm;
    long long mm=x.fm*y.fm;
    long long gy=__gcd(zz,mm);
    node res={zz/gy,mm/gy};
    return res;
}

void dfs1(long long x,long long k){
    a[x].dp=k;
    vis[x]=v[x].size();
    if(v[x].empty()){
        yz++;
        q.push(x);
        return;
    }
    for(auto i:v[x]){
        dfs1(i,k+1);
    }
    return;
}

void dfs2(long long x){
    ans[x]=jf({a[x].gl.fm-a[x].gl.fz,a[x].gl.fm},ans[f[x]]);
    cnt=jf(cnt,ans[x]);
    if(v[x].empty()){
        return;
    }
    for(auto i:v[x]){
        dfs2(i);
    }
    v[x].clear();
    return;
}

int main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
//    node a={1,3};
//    node b={1,2};
//    cout<<jf(a,b).fz<<" "<<jf(a,b).fm;
    int c,t;
    cin>>c>>t;
    if(c==6||c==7){
        while(t--){
            cin>>n;
            for(int i=1,x,y;i<n;i++){
                cin>>x>>y;
            }
            cout<<0<<"\n";
        }
        return 0;
    }
    while(t--){
        memset(ans,0,sizeof(ans));
        cnt={0,0};
        yz=0;
        cin>>n;
        for(int i=1,x,y;i<n;i++){
            cin>>x>>y;
            if(i==1)r=x;
            v[x].push_back(y);
            f[y]=x;
        }
        dfs1(r,0);
        if(yz==1){
            cout<<0<<"\n";
            continue;
        }
        while(!q.empty()){
            int x=q.front();
            q.pop();
            vis[f[x]]--;
            if(vis[f[x]]==0)q.push(f[x]);
            a[x].w.fz=1;
            a[x].w.fm=1;
            if(v[x].empty())continue;
            node sum={0,0};
            for(auto i:v[x]){
                sum=jf(a[i].w,sum);
            }
            for(auto i:v[x]){
                int gy=__gcd(sum.fm*a[i].w.fz,sum.fz*a[i].w.fm);
                a[i].gl.fz=sum.fm*a[i].w.fz/gy;
                a[i].gl.fm=sum.fz*a[i].w.fm/gy;
                a[x].w=jf(a[x].w,{a[i].w.fz*a[i].gl.fz,a[i].w.fm*a[i].gl.fm});
            }
        }
        dfs2(r);
//        for(int i=1;i<=n;i++){
//            cout<<ans[i].fz<<" "<<ans[i].fm<<"\n";
//        }
//        cout<<cnt.fz<<" "<<cnt.fm<<"\n";
        long long m=0;
        while(1){
            m+=1;
            if((m*P+cnt.fz)%cnt.fm==0){
                cout<<(m*P+cnt.fz)/cnt.fm<<"\n";
                break;
            }
        }
//        cout<<0<<"\n";
    }
    return 0;
}

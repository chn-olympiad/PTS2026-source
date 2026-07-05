#include<iostream>
#include<vector>
#include<algorithm>
#define MXN 50
using namespace std;
int n,m,c,u,v,s,t,o1,o2,r;
struct Node{
    vector<int>nxt,son;
    bool sorted;
}nd[MXN];
bool operator ==(Node a,Node b){
    if(a.son.size()==0&&b.son.size()==0)return 1;
    if(a.son.size()!=b.son.size())return 0;
    sort(a.son.begin(),a.son.end());
    sort(b.son.begin(),b.son.end());
    for(int i=0;i<a.son.size();i++){
        if(!(nd[a.son[i]]==nd[b.son[i]]))return 0;
    }
    return 1;
}

bool operator <(Node a,Node b){
    if(a.son.size()==0&&b.son.size()==0)return 0;
    sort(a.son.begin(),a.son.end());
    sort(b.son.begin(),b.son.end());
    int sa=a.son.size(),sb=b.son.size();
    for(int i=0;i<min(a.son.size(),b.son.size());i++){
        if(nd[a.son[sa-i-1]]<nd[b.son[sb-i-1]])return 1;
    }
    return a.son.size()<b.son.size();
}

void clearson(){
    for(int i=1;i<=n;i++)nd[i].son.clear();
}
void build(int f,int st){
    for(int nx:nd[st].nxt){
        if(nx==f)continue;
        build(st,nx);
        nd[st].son.push_back(nx);
        for(int nnx:nd[nx].son)nd[st].son.push_back(nnx);
    }
    return;
}
int main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    cin>>c>>n;
    for(int i=1;i<n;i++){
        cin>>u>>v;
        nd[u].nxt.push_back(v);
        nd[v].nxt.push_back(u);
    }
    cin>>m;
    for(int i=1;i<=m;i++){
        cin>>s>>t>>o1>>o2>>r;
        clearson();
        build(s,s);
        int res=1;
        for(int z=1;z<=n;z++){
            res+=((!(nd[z]<nd[t]))&&(!(nd[z]==nd[t])));
        }
        //cout<<res<<' ';
        if(res<=r)cout<<1<<endl;
        else cout<<0<<endl;
    }
    return 0;
}

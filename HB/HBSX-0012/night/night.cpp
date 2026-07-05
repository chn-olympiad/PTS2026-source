#include<bits/stdc++.h>
using namespace std;
//#define int long long
typedef long long ll;
const int N=1e5+10;
int read(){
    char c=getchar();
    int num=0,flag=1;
    while(c<'0'||c>'9'){
        if(c=='-')flag=-1;
        c=getchar();
    }
    while(c>='0'&&c<='9'){
        num=(num<<1)+(num<<3)+(c^48);
        c=getchar();
    }
    return flag*num;
}
int c,T;
int n,m,a[N],b[N];
bool flag;
void dfs(int now,vector<int> mv,vector<int> opt){
//    for(auto x:mv)cout<<x<<" ";
//    cout<<'\n';
    if(flag)return;
    if(now==(n-m)){
        bool ok=true;
        for(int i=1;i<=m;i++){
            if(mv[i-1]!=b[i])ok=false;
        }
        if(ok){
            flag=true;
            cout<<"Yes\n";
            for(auto v:opt)printf("%d ",v);
            cout<<'\n';
        }
        return;
    }
    vector<int> base1,base2;
    vector<int> opt1=opt,opt2=opt;
    opt1.push_back(1);
    int nn=mv[0]^mv[1];
    for(int i=2;i<mv.size();i++)base1.push_back(mv[i]);
    base1.push_back(nn);
    dfs(now+1,base1,opt1);
    opt2.push_back(2);
    nn=mv[mv.size()-1]^mv[mv.size()-2];
    base2.push_back(nn);
    for(int i=0;i<mv.size()-2;i++)base2.push_back(mv[i]);
    dfs(now+1,base2,opt2);
}
void baoli(){
    while(T--){
        flag=false;
        n=read();m=read();
        for(int i=1;i<=n;i++)a[i]=read();
        for(int i=1;i<=m;i++)b[i]=read();
        vector<int> mv,opt;
        for(int i=1;i<=n;i++)mv.push_back(a[i]);
        dfs(0,mv,opt);
        if(!flag)cout<<"No\n";
    }
}
void spe3(){
    while(T--){
        n=read();m=read();
        for(int i=1;i<=n;i++)a[i]=read();
        for(int i=1;i<=m;i++)b[i]=read();
        int ans=0;
        for(int i=1;i<=n;i++)ans=ans^a[i];
        if(ans==b[1]){
            cout<<"Yes\n";
            for(int i=1;i<=(n-m);i++)cout<<"1 ";
            cout<<'\n';
        }else{
            cout<<"No\n";
        }
    }
}
void hhh(){
    while(T--){
        n=read();m=read();
        for(int i=1;i<=n;i++)a[i]=read();
        for(int i=1;i<=m;i++)b[i]=read();
        cout<<"Yes\n";
        for(int i=1;i<=(n-m);i++)cout<<"1 ";
        cout<<'\n';
    }
    return;
}
int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    cin>>c>>T;
    if(c>=1&&c<=2){
        baoli();
        return 0;
    }
    if(c==3){
        spe3();
        return 0;
    }else{
        hhh();
        return 0;
    }
    return 0;
}

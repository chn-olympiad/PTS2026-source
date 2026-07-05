#include<iostream>
using namespace std;
const int N=1e3+10,M=3e2+10;
int c,T,n,m,pa[N],pb[N],ta[N],*a=ta+M,lb,rb;
int stk[N],sidx;
bool check(){
    // for(int i=1;i<=m;i++)cout<<a[lb+i-1]<<" \n"[i==m];
    for(int i=1;i<=m;i++){
        if(a[lb+i-1]!=pb[i])return false;
    }
    return true;
}
bool dfs(){
    if(rb-lb+1==m){
        return check();
    }
    int tx=0,ty=0;
    stk[++sidx]=2;
    tx=a[rb-1],ty=a[rb];
    rb-=2,lb--;
    a[lb]=tx^ty;
    if(dfs())return true;
    rb+=2,lb++;
    a[rb-1]=tx,a[rb]=ty;
    stk[sidx]=1;
    tx=a[lb],ty=a[lb+1];
    lb+=2,rb++;
    a[rb]=tx^ty;
    if(dfs())return true;
    lb-=2,rb--;
    a[lb]=tx,a[lb+1]=ty;
    sidx--;
    return false;
}
void run(){
    cin>>n>>m;
    sidx=0;
    for(int i=1;i<=n;i++){
        cin>>pa[i];
        a[i]=pa[i];
    }
    for(int i=1;i<=m;i++){
        cin>>pb[i];
    }
    if(c==3){
        pa[0]=0;
        for(int i=1;i<=n;i++)pa[0]^=pa[i];
        if(pa[0]!=pb[1]){
            cout<<"No\n";
            return;
        }
        cout<<"Yes\n";
        for(int i=1;i<=n-m;i++)cout<<1<<" \n"[i==n-m];
        return;
    }
    lb=1,rb=n;
    if(!dfs()){
        cout<<"No\n";
        return;
    }
    cout<<"Yes\n";
    for(int i=1;i<=sidx;i++)cout<<stk[i]<<" \n"[i==sidx];
    if(!sidx)cout<<'\n';
}
int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    cin.tie(0);
    cout.tie(0);
    ios::sync_with_stdio(0);
    cin>>c>>T;
    while(T--)run();
}
#include<bits/stdc++.h>
#define ll long long
using namespace std;
const int N=205,K=6005;
int c,T,n,k,a[N],b[K];
bool check(int L){
    int tot=0;bool fg=0;
    for(int i=1;i<=L;i++){
        bool end=0;
        for(int j=0;j<n;j++){
            if(a[j+1]==b[i+j]){
                if(j<n-1)tot++;
                continue;
            }
            end=1;
            if(a[j+1]<b[i+j])break;
            tot+=L-i-j+1;
            break;
        }
        if(!end)fg=1;
    }
    if(fg&&tot==k)return 1;
    return 0;
}
void b1(){
    for(int L=n;L<=15;L++){
       for(int i=0;i<(1<<L);i++){
            for(int j=1;j<=L;j++)b[j]=(i>>(j-1))&1;
            if(check(L)){
                for(int j=1;j<=L;j++)cout<<b[j];
                cout<<"\n";return;
            }
        } 
    }
    cout<<"Impossible\n";
}
int F[K],f[K][K],g[K][K];
void b2(){
    for(int i=1;i<=2*k;i++)F[i]=F[i-1]+min(i,n-1);//,cout<<F[i]<<" ";cout<<endl;
    for(int j=1;j<=2*k;j++)f[j][0]=1e9;
    int lst;
    for(int i=0;i<=2*k;i++){
        for(int j=1;j<=k;j++){
            if(F[j]>i){
                f[i][j]=f[i][j-1],g[i][j]=0;continue;
            }
            lst=j;
            f[i][j]=1e9;
            if(f[i-F[j]][j]+j+1<f[i][j-1]){
                f[i][j]=f[i-F[j]][j]+j+1;
                g[i][j]=j;
            }
            else{
                f[i][j]=f[i][j-1];
                g[i][j]=0;
            }
        }
    }
    int mn=1e9,st=-1;
    for(int i=n;i<=k;i++){
        if(k<F[i])break;
        if(i+1+f[k-F[i]][k]<mn){
            mn=i+1+f[k-F[i]][k];st=i;
        }
    }
    if(st==-1){
        cout<<"Impossible\n";return ;
    }
    k-=F[st];
    int L=f[k][k],len=L+st+1;
    //cout<<st<<" "<<L<<endl;
    for(int i=0;i<st;i++)b[len-i]=0;b[len-st]=1;
    while(L){
        if(!g[k][lst]){
            lst--;
            continue;
        }
        for(int i=0;i<g[k][lst];i++)b[L-i]=0;
        b[L-g[k][lst]]=1;
        L-=g[k][lst]+1;
        k-=F[g[k][lst]];
    }
    for(int i=2;i<=len;i++)cout<<b[i];
    cout<<"\n";
}
void solve(){
    
    
    cin>>n>>k;
    for(int i=1;i<=n;i++){
        char x;cin>>x;a[i]=(x-'0');
    }
    if(c<=3){
        b1();return ;
    }
    if(c<=6){
        b2();return ;
    }
    //if(c<=9){
    //   b3();return ;
    //}
}
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    cin>>c>>T;
    while(T--){
        solve();
    }
    return 0;
} 
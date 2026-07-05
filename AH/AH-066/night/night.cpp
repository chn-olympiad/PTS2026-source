#include<iostream>
#include<cstdio>
#include<cstring>
using namespace std;
int  c,t,n,m,a[300010],b[300010],k[300010],op[100010],cnt;
bool s;
void dfs(int l,int r){
    if(r-l+1==m){
        for(int i=l,q=1;i<=r;i++,q++){
            if(k[i]!=b[q]) return ;
        }
        cout<<"Yes\n";
        for(int i=1;i<=cnt;i++){
            cout<<op[i]<<" ";
        }
        cout<<endl;
        s=1;
        return ;
    }
    int ls=k[l-1];
    k[l-1]=(k[r]^k[r-1]);
    op[++cnt]=2;
    dfs(l-1,r-2);
    k[l-1]=ls;
    cnt--;
    if(s) return ;
    ls=k[r+1];
    k[r+1]=(k[l]^k[l+1]);
    op[++cnt]=1;
    dfs(l+2,r+1);
    cnt--;
    k[r+1]=ls;
    return ;
}
int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    cin>>c>>t;
    while(t--){
            memset(k,0,sizeof(k));
            memset(a,0,sizeof(a));
        cin>>n>>m;
        for(int i=1;i<=n;i++) cin>>k[i+n];
        for(int j=1;j<=m;j++) cin>>b[j];
        for(int j=1;j<=n;j++) a[n+j]=k[n+j];
        if(c==3){
                int we=0;
            for(int i=1;i<=n;i++){
                we^=k[i+n];
            }
            if(we==b[1]){
                cout<<"Yes\n";
                for(int i=1;i<=n-1;i++){
                    cout<<1<<" ";
                }
            }
        } else {
        dfs(n+1,2*n);
        if(!s) cout<<"No"<<endl;
        s=0;
        cnt=0;
        }
    }
    fclose(stdin);
    fclose(stdout);
    return 0;
}

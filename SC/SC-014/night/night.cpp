#include<bits/stdc++.h>
using namespace std;
int cid,T,n,m,a[100010],b[100010],f[1010][1010],s[100010];
int qwq[100010];
void solve(){
    cin>>n>>m;
    for(int i=1;i<=n;i++)cin>>a[i];
    for(int i=1;i<=m;i++)cin>>b[i];
    if(n<=16){
        int qaq=0;
        for(int s=0;s<(1<<(n-m));s++){
            int tl=200,tr=199;
            for(int i=1;i<=n;i++)qwq[++tr]=a[i];
            for(int i=1;i<=n-m;i++)
                if((s>>(i-1))&1){
                    int x=qwq[tr]^qwq[tr-1];tr-=2;
                    qwq[--tl]=x;
                }else{
                    int x=qwq[tl]^qwq[tl+1];tl+=2;
                    qwq[++tr]=x;
                }
            int flg=0;
            for(int i=tl,j=1;i<=tr;i++,j++)
                if(qwq[i]!=b[j])
                    flg=1;
            if(!flg){
                cout<<"Yes\n";
                for(int i=1;i<=n-m;i++)
                    if((s>>(i-1))&1)
                        cout<<2<<' ';
                    else
                        cout<<1<<' ';
                cout<<'\n';
                qaq=1;
                break;
            }
        }
        if(!qaq){
            cout<<"No\n";
            
        }
        return;
    }else if(m==1){
        int x=0;
        for(int i=1;i<=n;i++)
            x^=a[i];
        if(x==b[1]){
            cout<<"Yes\n";
            for(int i=1;i<=n-m;i++)cout<<"1 ";cout<<'\n';
        }else
            cout<<"No\n";
        return;
    }else{
        int qaq=0;
        for(int i=1;i<=n;i++)s[i]=s[i-1]^a[i];
        for(int i=3;i<=n&&i<=m;i++){
            if(a[i]!=b[i])break;
            for(int i=1;i<=n;i++)
                for(int j=1;j<=m;j++)
                    f[i][j]=0;
            f[i][i]=1;
            for(int j=i+1;j<=m;j++){
                for(int k=i+1;k<=n;k++){
                    for(int d=k-4;d>=i;d-=3)
                        if(b[j]==(s[d]^s[k]))
                            f[j][k]|=f[j-1][d];
                }
            }
            if(f[m][n]){
                cout<<"Yes\n";
                for(int i=1;i<=n-m;i++)cout<<"1 ";cout<<'\n';
                qaq=1;
                break;
            }
        }
        if(!qaq){
            cout<<"No\n";
            ;
        }
    }
}
int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
    for(cin>>cid>>T;T;T--)solve();
    return 0;
}
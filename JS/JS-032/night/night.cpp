#include <bits/stdc++.h>
using namespace std;
namespace brute{
    int a[17],b[17],c[17];
    void solve(){
        int n,m;
        cin>>n>>m;
        for(int i=1;i<=n;i++){
            cin>>a[i];
        }
        for(int i=1;i<=m;i++){
            cin>>b[i];
        }
        for(int i=0;i<(1<<n-m);i++){
            int tot=n;
            memcpy(c,a,sizeof(a));
            for(int j=0;j<n-m;j++){
                if(i&(1<<j)){
                    for(int i=tot;i;i--){
                        c[i+1]=c[i];
                    }
                    c[1]=c[tot+1]^c[tot];
                    tot--;
                }else{
                    int num=c[1]^c[2];
                    c[tot+1]=num;
                    for(int i=1;i<tot;i++){
                        c[i]=c[i+2];
                    }
                    tot--;
                }
            }
            bool ok=1;
            for(int i=1;i<=m;i++){
                if(c[i]!=b[i]){
                    ok=0;
                }
            }
            if(ok){
                cout<<"Yes\n";
                for(int j=0;j<(n-m);j++){
                    if(i&(1<<j)){
                        cout<<2<<' ';
                    }else{
                        cout<<1<<' ';
                    }
                }
                cout<<'\n';
                return ;
            }
        }
        cout<<"No"<<'\n';
    }
}
namespace one{
    int a[100005],b[100005];
    void solve(){
        int n,m;
        cin>>n>>m;
        int tot=0;
        for(int i=1;i<=n;i++){
            cin>>a[i];
            tot^=a[i];
        }
        for(int i=1;i<=m;i++){
            cin>>b[i];
        }
        if(b[1]==tot){
            cout<<"Yes\n";
            for(int i=1;i<=n-m;i++){
                cout<<1<<' ';
            }
            cout<<'\n';
        }else{
            cout<<"No\n";
        }
    }
}
namespace two{
    int a[251],b[251],qzh[251];
    void make(int l,int r){
        while(l>=2||r>=2){
            if(l>=2){
                cout<<1<<' ';
                l-=2;
                r++;
            }else{
                cout<<2<<' ';
                l++;
                r-=2;
            }
        }
    }
    void solve(){
        int n,m;
        cin>>n>>m;
        for(int i=1;i<=n;i++){
            cin>>a[i];
            qzh[i]=qzh[i-1]^a[i];
        }
        for(int i=1;i<=m;i++){
            cin>>b[i];
        }
        if(m==1){
            int tot=0;
            for(int i=1;i<=n;i++){
                tot^=a[i];
            }
            for(int i=1;i<=m;i++){
            }
            if(b[1]==tot){
                cout<<"Yes\n";
                for(int i=1;i<=n-m;i++){
                    cout<<1<<' ';
                }
                cout<<'\n';
            }else{
                cout<<"No\n";
            }
            return ;
        }
        if(qzh[n]!=(b[1]^b[2])){
            cout<<"No\n";
            return ;
        }
        for(int l=1;l<=n;l++){
            for(int r=l;r<=n;r++){
                if(l==1&&r==n)continue;
                int numl=l-1,numr=n-r;
                int num=qzh[r]^qzh[l-1];
                if(num==b[1]){
                    int c=((numr-numl)%3+3)%3;
                    if(c==2){
                        if((r-l+1)%3==2){
                            cout<<"Yes\n";
                            int cntl=numl,cntr=numr;
                            make(cntl,cntr);
                            make(0,r-l+1);
                            cout<<'\n';
                            return ;
                        }
                    }
                    if(c==1){
                        if((r-l+1)%3==1){
                            cout<<"Yes\n";
                            int cntl=numl,cntr=numr;
                            make(cntl,cntr);
                            make(r-l+1,0);
                            cout<<'\n';
                            return ;
                        }
                    }
                }
                if(num==b[2]){
                    int c=((numr-numl)%3+3)%3;
                    if(c==2){
                        if((r-l+1)%3==1){
                            cout<<"Yes\n";
                            int cntl=numl,cntr=numr;
                            make(cntl,cntr);
                            make(0,r-l+1);
                            cout<<'\n';
                            return ;
                        }
                    }
                    if(c==1){
                        if((r-l+1)%3==2){
                            cout<<"Yes\n";
                            int cntl=numl,cntr=numr;
                            make(cntl,cntr);
                            make(r-l+1,0);
                            cout<<'\n';
                            return ;
                        }
                    }
                }
            }
        }
        cout<<"No\n";
        return ;
    }
}
namespace B{
    int a[251],b[251],qzh[251],qzhb[251];
    bool ok[251][251];
    void solve(){
        int n,m;
        cin>>n>>m;
        for(int i=1;i<=n;i++){
            cin>>a[i];
            qzh[i]=qzh[i-1]^a[i];
        }
        for(int i=1;i<=m;i++){
            cin>>b[i];
            qzhb[i]=qzhb[i-1]^b[i];
        }
        memset(ok,0,sizeof(ok));
        ok[3][3]=1;
        for(int i=4;i<=m;i++){
            for(int j=i;j<=n;j++)for(int k=j-1;k>=i-1;k-=3){
                if(b[i]==(qzh[j]^qzh[k])){
                    ok[i][j]|=ok[i-1][k];
                }
            }
        }
        if(ok[m][n]){
            cout<<"Yes\n";
            for(int i=1;i<=n-m;i++){
                cout<<1<<' ';
            }
            cout<<'\n';
        }else{
            cout<<"No\n";
        }
        return ;
    }
}
int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    int c,T;
    cin>>c>>T;
    if(c<=2){
        while(T--)brute::solve();
    }else if(c<=3){
        while(T--)one::solve();
    }else if(c<=6){
        while(T--){
            two::solve();
        }
    }else{
        while(T--)B::solve();
    }
}
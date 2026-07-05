#include<bits/stdc++.h>
using namespace std;
int m,a[100100],b[100100];
int f[55][55][55];
int g[55][55],c[100100];
int pdf;
int aa[100100],ap[100100];
void print(int n){
    for (int i=1;i<=n-m;i++)
    cout<<1<<" ";cout<<"\n";
}
void solve1(int rev,int n){
    // cerr<<"$$$\n";
    // cout<<g[3][2]<<"!!!\n";
    for (int o=2;o<=n+1;o++)
    // int o=n+1;
    {
        memset(f,0,sizeof(f));
        int tot=0;
        for (int i=o;i<=n;i++)c[++tot]=a[i];
        for (int i=1;i<o;i++)c[++tot]=a[i];
        // for (int i=1;i<=n;i++)cout<<c[i]<<" ";cout<<"\n";
        for (int i=1;i<=n;i++){
            c[i]^=c[i-1];
        }
        // cout<<c[1]<<"!!!"<<b[1]<<"\n";
        for (int r=n+1-o;r<=n;r++)
        for (int st=1;st<=m;st++)
        if(c[r]==b[st]&&g[n+1-o][r-(n+1-o)])f[r][st][1]=1;//,cout<<o<<" "<<r<<"@@@"<<st<<" "<<rev<<"\n";
        // for (int r=1;r<=n;r++)
        // for (int st=1;st<=m;st++)
        // if(c[r]==b[st]&&c[r]!=1)cout<<o<<" "<<r<<"@@@"<<st<<" "<<c[r]<<" "<<rev<<"\n";
        for (int r=n+1-o+1;r<=n;r++){
            for (int st=1;st<=m;st++){
                for (int p=1;st+p-1<=m;p++){
                    for (int i=r-1;i>=n+1-o;i--){
                        if((c[r]^c[i])==b[st+p-1]){
                            if(g[0][r-i])f[r][st][p]|=f[i][st][p-1];
                        }
                    }
                }
            }
        }
        // cout<<o<<" "<<n+1-o+1<<" "<<n-m+1<<" "<<c[n-m+1]<<" "<<b[1]<<"~~~\n";
        if(n+1-o<=n-m+1&&c[n-m+1]==b[1]){
            // cout<<o<<"!!!\n";
            bool pd=1;int r=n-m+1;
            for (int i=n-m+2;i<=n;i++)
            if((c[i]^c[i-1])!=b[i-(n-m+1)+1]){pd=0;break;}
            if(pd&&g[r-(n+1-o)][n+1-o])return cout<<"Yes\n",print(n),pdf=1,void();
        }
        for (int r=n+1-o;r<=n;r++){
            int st=n-r+1,p=m-(n-r);
            if(p<0||st<0)continue;
            bool pd=1;
            for (int i=r+1;i<=n;i++)
            if((c[i]^c[i-1])!=b[i-r]){pd=0;break;}
            // if(pd)cerr<<r<<" "<<st<<" "<<p<<" "<<f[r][st][p]<<" "<<g[0][2]<<"###\n";
            if(pd&&f[r][st][p]){
                return cout<<"Yes\n",print(n),pdf=1,void();
            }
        }
        for (int r=n+1-o;r<=n;r++){
            for (int rr=r+1;rr<=n;rr++){
                int st=n-rr+2,p=m-(n-rr+1);
                bool pd=1;
                for (int i=rr+1;i<=n;i++)
                if((c[i]^c[i-1])!=b[i-rr+1]){pd=0;break;}
                if((c[rr]^c[r])!=b[1])pd=0;
                // if(pd)cout<<r<<" "<<rr<<" "<<f[r][st][p]<<" "<<p<<"$$$\n";
                if(pd&&f[r][st][p]&&g[rr-r][0]){return cout<<"Yes\n",print(n),pdf=1,void();}
            }
        }
        // if(f[n][1][m])return cout<<"Yes\n",pd=1,void();
    }
    // exit(0);
}
void solve(){
    int n;
    cin>>n>>m;
    for (int i=1;i<=n;i++)
    cin>>a[i];//,a[i]=a[i-1]^a[i];
    for (int i=1;i<=m;i++)
    cin>>b[i];
    int sum=0,sum2=0;
    for (int i=1;i<=n;i++)sum^=a[i];
    for (int i=1;i<=m;i++)sum2^=b[i];
    if(sum!=sum2)return cout<<"No\n",void();
    // cout<<"Yes\n"<<"\n";
    // cout<<"$$$\n";
    // return ;
    if(m==1){
        cout<<"Yes\n";
        for (int i=1;i<n;i++)cout<<1<<" ";cout<<"\n";
        return ;
    }
    for (int i=0;i<=n;i++)
    for (int j=0;j<=n;j++)g[i][j]=0;
    g[1][0]=1;
    for (int len=2;len<=n;len++){
        for (int i=0;i<=len;i++){
            int j=len-i;
            if(i>=2)g[i][j]|=g[i-2][j+1];
            if(j>=2)g[i][j]|=g[i+1][j-2];
        }
    }
    pdf=0;
    // for (int i=1;i<=n;i++)aa[i]=a[i];
    // for (int i=n+1;i>=1;i-=2){
    //     int tot=0;
    //     for (int j=i;j<=n;j+=2){
    //         ap[++tot]=aa[j]^aa[j+1];
    //     }
    //     for (int j=1;j<i;j++)ap[++tot]=aa[j];
    //     for (int j=1;j<=tot;j++)
    //     a[j]=ap[j];
    //     solve1(0,tot);if(pdf)return ;
    //     reverse(a+1,a+tot+1);
    //     reverse(b+1,b+m+1);
    //     solve1(1,tot);if(pdf)return ;
    //     reverse(a+1,a+tot+1);
    //     reverse(b+1,b+m+1);
    // }
    // for (int i=0;i<=n;i+=2){
    //     int tot=0;
    //     for (int j=i+1;j<=n;j++)ap[++tot]=aa[j];
    //     for (int j=1;j<=i;j+=2)ap[++tot]=aa[j]^aa[j+1];
    //     // for (int j=1;j<=n;j+=2){
    //     //     ap[++tot]=aa[j]^aa[j+1];
    //     // }
    //     // for (int j=1;j<i;j++)ap[++tot]=aa[j];
    //     for (int j=1;j<=tot;j++)
    //     a[j]=ap[j];
    //     solve1(0,tot);if(pdf)return ;
    //     reverse(a+1,a+tot+1);
    //     reverse(b+1,b+m+1);
    //     solve1(1,tot);if(pdf)return ;
    //     reverse(a+1,a+tot+1);
    //     reverse(b+1,b+m+1);
    // }
    // for (int i=0;i<=n;i++)
    // for (int j=0;j<=n;j++)g[i][j]=0;
    // g[0][1]=1;
    // for (int len=2;len<=n;len++){
    //     for (int i=0;i<=len;i++){
    //         int j=len-i;
    //         if(i>=2)g[i][j]|=g[i-2][j+1];
    //         if(j>=2)g[i][j]|=g[i+1][j-2];
    //     }
    // }

    solve1(0,n);if(pdf)return ;
    reverse(a+1,a+n+1);
    reverse(b+1,b+m+1);
    solve1(1,n);if(pdf)return ;
    
    // if(f[1][n][1][m])cout<<"Yes\n"<<"\n";
    // else 
    cout<<"No\n";
}
int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);
    int id,T;
    cin>>id>>T;
    while(T--)solve();
}
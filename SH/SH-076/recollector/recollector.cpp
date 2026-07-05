#include<bits/stdc++.h>
using namespace std;
#define int long long
const int mod=998244353,N=5e3+10;
int n;
vector<int>v[N];
int p[N][N],dep[N],inv[N],sz[N];
int e[N][N];
int fp(int x,int y){
    if(y==0)return 1;
    int z=fp(x,y>>1);
    z=z*z%mod;
    if(y&1)return z*x%mod;
    return z;
}
void dfs(int x,int fa){
    dep[x]=1;
    sz[x]=1;
    int a[N];
    int aa[N];
    a[0]=1;
    aa[0]=1;
    int ch=v[x].size()-(x!=1);
    if(ch==0){
        p[x][1]=1;
        return ;
    }
    int ell=0;
    for(int i=0;i<v[x].size();i++){
        int y=v[x][i];
        if(y==fa)continue;
        dfs(y,x);
        dep[x]=max(dep[x],dep[y]+1);
        ell=(ell+e[y][0])%mod;
        sz[x]+=sz[y];
        for(int j=n;j>=0;j--){
            int uu=0;
            for(int k=0;k<=dep[y];k++){
                if(j>=k)uu=(uu+p[y][k]*a[j-k]%mod)%mod;
            }
            a[j]=uu;
        }
        a[0]=0;
        for(int j=n;j>=0;j--){
            int uu=0;
            for(int k=0;k<=dep[y];k++){
                if(j>=k)uu=(uu+e[y][k]+aa[j-k]%mod)%mod;
            }
            aa[j]=uu;
        }
        aa[0]=0;
        // if(x==1){
        //     for(int i=0;i<=n;i++){
        //         cout<<a[i]<<" ";
        //     }
        //     cout<<endl;
        // }    
    }
    for(int i=0;i<=n;i++){
        p[x][i]=0;
        e[x][i]=0;
    }
    for(int i=0;i<v[x].size();i++){
        int y=v[x][i];
        if(y==fa)continue;
        int b[N];
        int bb[N];
        int now=0,noww=0;
        while(p[y][now]==0)now++;
        // if(x==1){
        //     cout<<now<<endl;
        // }
        for(int j=1;j<=n;j++)b[j]=a[j+now];
        for(int j=1;j<=n;j++)bb[j]=aa[j+1];
        for(int j=1;j<=n;j++){
            for(int k=1;k+1<=j;k++){
                b[j]=(b[j]-p[y][j+now-k]*b[k]%mod+mod)%mod;
            }
            b[j]=b[j]*fp(p[y][now],mod-2)%mod;
        }
        if(noww<=n){
            for(int j=1;j<=n;j++){
                for(int k=1;k+1<=j;k++){
                    bb[j]=(bb[j]-e[y][k]-bb[k]+mod)%mod;
                }
                bb[j]=(bb[j]-e[y][j]+mod)%mod;
            }    
            
            // for(int j=n;j>=1;j--){
            //     for(int k=1;k<=dep[y];k++){
            //         if(j>=k)bb[j]=(bb[j]-e[y][k]+mod)%mod;
            //     }
            // }
        }else{
            for(int i=0;i<=n;i++)bb[i]=0;
        }
        
        if(x==1){
            // for(int i=1;i<=n;i++){
            //     cout<<b[i]<<" ";
            // }
            // cout<<endl;
            // cout<<y<<endl;
        //    cout<<"ww"<<(p[x][4]+p[y][4-1]*(4-1)%mod*b[2]%mod*fp(2+4-1,mod-2)%mod)%mod<<endl;
        }
        if(ch==1){
            for(int i=1;i<=dep[x];i++){
                p[x][i]=p[y][i-1];
                e[x][i]=e[y][i];
            }
        }else{
            for(int j=1;j<=dep[x];j++){
                for(int k=1;k<=n;k++){
                    int ww=p[y][j-1]*(j-1)%mod*b[k]%mod*fp(k+j-1,mod-2)%mod;
                    p[x][j]=(p[x][j]+ww)%mod;
                    e[x][j]=(e[x][j]+(e[y][j-1]*fp(p[y][j-1],mod-2)%mod+ell-e[y][0]+mod+sz[x]-1-sz[y])%mod*ww%mod)%mod;
                    //if(x==1&&ww)
                    //   cout<<j<<k<<" "<<e[y][j-1]*fp(p[y][j-1],mod-2)%mod<<" "<<ell-e[y][0]+sz[x]-1-sz[y]<<endl;
                    //e[x][j]=(e[x][j]+(e[y][j-1]*fp(p[y][j-1],mod-2)%mod+bb[k]+mod+sz[x]-1-sz[y])%mod*ww%mod)%mod;
                }
            }   
        }
        // if(x==1){
        //     cout<<e[x][3]<<" "<<e[x][4]<<endl;
        // }
    }
    for(int i=1;i<=n;i++){
        e[x][0]=(e[x][0]+e[x][i])%mod;
    }
}
signed main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    for(int i=0;i<N;i++){
        inv[i]=fp(i,mod-2);
    }
    //cout<<fp(499122177,mod-2);
    //cout<<6*inv[5]%mod;
    int c,t;cin>>c>>t;
    while(t--){
        cin>>n;
        for(int i=0;i<=n;i++){
            v[i].clear();
        }
        for(int i=1;i<=n;i++)sz[i]=0;
        for(int i=1;i<n;i++){
            int x,y;cin>>x>>y;
            v[x].push_back(y);
            v[y].push_back(x);
        }
        dfs(1,0);
        //for(int i=1;i<=n;i++)cout<<dep[i]<<" ";
        //cout<<endl;
        // for(int i=1;i<=n;i++){
        //     for(int j=0;j<=n;j++){
        //         cout<<p[i][j]<<" ";
        //     }
        //     cout<<endl;
        // }
        // for(int i=1;i<=n;i++){
        //     for(int j=0;j<=n;j++){
        //         cout<<e[i][j]<<" ";
        //     }
        //     cout<<endl;
        // }
        cout<<e[1][0]<<endl;
    }
    return 0;
}
#include<bits/stdc++.h>
#define LL long long
#define vec vector<int>
#define sz(x) ((int)(x).size())
#define fr(x) freopen(#x".in","r",stdin);freopen(#x".out","w",stdout);
using namespace std;
const int N=255;
int id,T,n,m,a[N],b[N],A[N],B[N];
namespace sol1
{
    bool o;
    vec A,B;
    void dfs(vec a,vec ans){
        if(o==1) return;
        if(a.size()==m){
            if(a==B){
                o=1;
                cout<<"Yes\n";
                for(int i:ans) cout<<i<<" ";cout<<"\n";
            }
            return;
        }
        vec b;
        for(int i=2;i<sz(a);i++) b.push_back(a[i]);
        b.push_back(a[0]^a[1]);

        ans.push_back(1);dfs(b,ans);

        b.clear();b.push_back(a[sz(a)-1]^a[sz(a)-2]);
        for(int i=0;i<sz(a)-2;i++) b.push_back(a[i]);

        ans.pop_back(),ans.push_back(2);dfs(b,ans);
    }
    inline void sol(){
        A.resize(n),B.resize(m);o=0;
        for(int i=1;i<=n;i++) A[i-1]=a[i];
        for(int i=1;i<=m;i++) B[i-1]=b[i];
        
        dfs(A,{});
        if(!o) cout<<"No\n";
    }
}
namespace sol2
{
    bool f[N][N];int pre[N][N];
    inline void init(){
        f[0][1]=1;
        for(int i=1;i<=250;i++) for(int j=0;j<=i;j++) if(f[j][i-j]){
            if(j) f[j-1][i-j+2]=1,pre[j-1][i-j+2]=2;
            if(i-j) f[j+2][i-j-1]=1,pre[j+2][i-j-1]=1;
        }
    }
    void print(int x,int y,int z){
        if(x==0&&y==1) return;
        cout<<(pre[x][y]^z)<<" ";
        if(pre[x][y]==1) print(x-2,y+1,z);
        else print(x+1,y-2,z);
    }
    inline void sol(){
        // for(int i=1;i<=n;i++){
        //     if(a[i]==b[1]&&f[i-1][n-i]){
        //         cout<<"Yes\n";
        //         print(i-1,n-i,0);cout<<"\n";
        //         return;
        //     }
        // }
        // for(int i=1;i<=n;i++){
        //     if(a[i]==b[2]&&f[n-i][i-1]){
        //         cout<<"Yes\n";
        //         print(n-i,i-1,3);cout<<"\n";
        //         return;
        //     }
        // }
        for(int l=1;l<=n;l++) for(int r=l;r<=n;r++){
            int B=A[r]^A[l-1];
            int l1=l-1,l2=r-l+1,l3=n-r;
            if(B==b[1]){
                if((l1!=1||l3>=2)&&(l3>=1||!(l1%2))){
                    int d1=l2,d2=l3+(l1/2);
                    if(l1&1) d2--;
                    if(!((d1-1)%3)&&!((d2-1)%3)){
                        cout<<"Yes\n";
                        for(int j=1;j<=l1/2;j++) cout<<"1 ";
                        if(l2&1) cout<<"2 1 ";
                        while(d1!=1) cout<<"1 1 2 ",d1-=3;
                        while(d2!=1) cout<<"2 2 1 ",d2-=3;
                        cout<<"\n";
                        return;
                    }
                }
            }
            l1=l-1,l2=r-l+1,l3=n-r;
            if(B==b[2]){
                swap(l1,l3);
                if((l1!=1||l3>=2)&&(l3>=1||!(l1%2))){
                    int d1=l2,d2=l3+(l1/2);
                    if(l1&1) d2--;
                    if(!((d1-1)%3)&&!((d2-1)%3)){
                        cout<<"Yes\n";
                        for(int j=1;j<=l1/2;j++) cout<<"2 ";
                        if(l2&1) cout<<"1 2 ";
                        while(d1!=1) cout<<"2 2 1 ",d1-=3;
                        while(d2!=1) cout<<"1 1 2 ",d2-=3;
                        cout<<"\n";
                        return;
                    }
                }
            }
        }
        cout<<"No\n";
    }
}
namespace sol3
{
    bool f[N][N];int pre[N][N];
    inline void sol(){
        memset(f,0,sizeof(f));
        f[n+1][m+1]=1;
        for(int i=n;i>3;i--) for(int j=m;j>3;j--){
            for(int k=4;i+k-1<=n;k+=3) if((A[i+k-1]^A[i-1])==b[j])
                f[i][j]|=f[i+k][j+1],pre[i][j]=k;
        }
        for(int i=3;i<=m;i++){
            if(a[i]!=b[i]) break;
            if(f[i+1][i+1]){
                cout<<"Yes\n";
                vector<int>ar;
                int nx=i+1,ny=i+1;
                while(nx!=n+1){
                    int z=pre[nx][ny];ar.push_back(z);
                    nx+=z,ny++;
                }
                reverse(ar.begin(),ar.end());
                for(int j:ar){
                    while(j!=4) cout<<"2 2 1 ",j-=3;
                    cout<<"2 2 ";
                }
                for(int j:ar) cout<<"1 ";cout<<"\n";
                return;
            }
        }
        cout<<"No\n";
    }
}
int main()
{
    fr(night)
    ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);cin>>id>>T;
    sol2::init();
    while(T--){
        cin>>n>>m;
        for(int i=1;i<=n;i++) cin>>a[i],A[i]=A[i-1]^a[i];
        for(int i=1;i<=m;i++) cin>>b[i],B[i]=B[i-1]^b[i];
        if(A[n]^B[m]){
            cout<<"No\n";continue;
        }
        if(m==1){cout<<"Yes\n";continue;}
        if(n<=16){sol1::sol();continue;}
        if(7<=id&&id<=11){sol3::sol();continue;}
        if(m==2){sol2::sol();continue;}
    }
    
    return 0;
}
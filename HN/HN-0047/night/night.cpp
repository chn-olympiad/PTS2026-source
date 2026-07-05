#include <bits/stdc++.h>
using namespace std;
const int N=255;
int n,m,a[N],b[N];

void read(){
    cin>>n>>m;
    for(int i=1;i<=n;i++) cin>>a[i];
    for(int i=1;i<=m;i++) cin>>b[i];
}


namespace sub1{
    int que[N<<1];
    void sol(){
        int l,r;
        for(int s=0;s<(1<<(n-m));s++){
            l=N+1,r=N+n;
            for(int i=1;i<=n;i++) que[i+N]=a[i];
            for(int j=0;j<n-m;j++){
                if(s>>j&1) que[--l]=(que[r]^que[r-1]),r-=2;
                else que[++r]=(que[l]^que[l+1]),l+=2;
            }
            int fl=1;
            for(int i=1;i<=m;i++) if(b[i]!=que[i-1+l]) fl=0;
            if(fl==1){
                cout<<"Yes\n";
                for(int j=0;j<n-m;j++) cout<<(s>>j&1)+1<<' ';
                cout<<'\n';
                return ;
            }
        }
        cout<<"No\n";
    }
}
namespace sub2{
    void sol(){
        int res=0;
        for(int i=1;i<=n;i++) res ^= a[i];
        if(res==b[1]){
            cout<<"Yes\n";
            for(int i=1;i<=n-m;i++) cout<<"1 ";
            cout<<'\n';
        }else cout<<"No\n";
    }
}
namespace sub3{
    int que[N<<1],S[N<<1],col[N<<1];
    int ed;
    vector<int> ans;
    void get(int l,int r){
        S[l-1]=0;
        for(int i=l;i<=r;i++) S[i]=(S[i-1]^que[i]);
        int fl,fr;
        for(int i=l+2;i<=r;i+=3){
            for(int j=i;j>=l;j--) if((j-l+1)%3!=1){
                if(ed==1) break;
                if((S[i]^S[j-1])==b[1] && (S[r]^S[i]^S[j-1])==b[2]){
                    ed=1;
                    fl=j,fr=i;
                }
            }
        }
        for(int i=l;i<=r;i+=3){
            for(int j=i;j<=r;j++) if((j-l+1)%3!=0){
                if(ed==1) break;
                if((S[i-1]^S[j])==b[2] && (S[r]^S[i-1]^S[j])==b[1]){
                    ed=1;
                    fl=i,fr=j;
                }
            }
        }
        if(ed==0) return ;
        for(int i=l;i<=r;i++) col[i]=0;
        for(int i=fl;i<=fr;i++) col[i]=1;
        int lim=r-l+1-m;
        for(int i=1;i<=lim;i++){
            if(col[l]==col[l+1]) ans.push_back(1),col[++r]=col[l],l+=2;
            else if(col[r]==col[r-1]) ans.push_back(2),col[--l]=col[r],r-=2;
            else assert(0);
        }
    }
    void sol(){
        if(n==2){
            if(a[1]==b[1] && a[2]==b[2]) cout<<"Yes\n\n";
            else cout<<"No\n";
            return ;
        }
        int len=n%3,l,r;
        ans.clear();
        ed=0;
        for(int s=0;s<(1<<len);s++){
            l=N+1,r=N+n;
            for(int i=1;i<=n;i++) que[i+N]=a[i];
            for(int j=0;j<len;j++){
                if(s>>j&1) que[--l]=(que[r]^que[r-1]),r-=2;
                else que[++r]=(que[l]^que[l+1]),l+=2;
            }
            get(l,r);
            if(ed==1){
                cout<<"Yes\n";
                for(int j=0;j<len;j++) cout<<(s>>j&1)+1<<' ';
                for(int p:ans) cout<<p<<' '; cout<<'\n';
                return ;
            }
        }
        cout<<"No\n";
    }
}
namespace sub4{
    int S[N],f[N][N];
    void sol(){
        S[0]=0;
        for(int i=1;i<=n;i++) S[i]=(S[i-1]^a[i]);
        for(int i=0;i<=n;i++) for(int j=0;j<=n;j++) f[i][j]=0;
        f[2][2]=-1;
        for(int i=3;i<=n;i++) if(a[i]==b[i] && f[i-1][i-1]==-1) f[i][i]=-1;
        for(int i=3;i<=n;i++) for(int j=3;j<=m;j++){
            for(int k=3;k<=i;k++) if((i-k+1)%3==1 && (S[i]^S[k-1])==b[j]){
                if(f[i][j]!=0) break;
                if(f[k-1][j-1]) f[i][j]=k;
            }
        }
        for(int i=n+1;i>=4;i-=3){
            if((S[n]^S[i-1]^a[1])!=b[1] || b[2]!=a[2] || !f[i-1][m]) continue;
            vector<int> ans;
            for(int j=1;j<(n-i+1)/3;j++){
                ans.push_back(2),ans.push_back(2);
                ans.push_back(1);
            }
            if((n-i+1)>0){
                ans.push_back(2);
                ans.push_back(1);
                ans.push_back(2);
            }
            int l=i-1,r=m,cnt=0;
            while(f[l][r]!=-1){
                int k=f[l][r];
                cnt++;
                for(int i=1;i<=(l-k+1)/3;i++){
                    ans.push_back(2),ans.push_back(2);
                    if(i<(l-k+1)/3) ans.push_back(1);
                }
                l=k-1,r--;
            }
            for(int i=1;i<=cnt;i++) ans.push_back(1);
            cout<<"Yes\n";
            for(int p:ans) cout<<p<<' '; cout<<'\n';
            return ;
        }
        cout<<"No\n";
    }
}

int main(){
    ios::sync_with_stdio(false);
    std::cin.tie(0);
    std::cout.tie(0);
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    int tid,T=1;
    cin>>tid>>T;
    while(T--){
        read();
        if(tid==0) sub1::sol();
        else if(tid==1 || tid==2) sub1::sol();
        else if(m==1) sub2::sol();
        else if(m==2) sub3::sol();
        else if(7<=tid && tid<=11) sub4::sol();
    }


    cerr<<1.0*clock()/CLOCKS_PER_SEC<<'\n';
    return 0;
}
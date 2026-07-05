#include<bits/stdc++.h>
using namespace std;

bool bg;
int C;
namespace GSK{
template<typename T>
void read(T &a){
    a=0;char c;int f=1;
    while(!isdigit(c=getchar()))if(c=='-')f=-1;
    do a=a*10+c-'0';
    while(isdigit(c=getchar()));
    a*=f;
}
// f 11112222111 -> 12
// g 2222211112222 -> 12
int n,m;
const int MAXN=255;
int a[MAXN],b[MAXN],c[MAXN];
bool f[MAXN][MAXN][MAXN],g[MAXN][MAXN][MAXN];
void init(){
    f[1][1][0]=true;
    g[0][1][1]=true;
    for(int s=3;s<=250;++s){
        for(int i=0;i<=s;++i){
            for(int j=0;j<=s-i;++j){
                int k=s-i-j;
                if(i>=2){
                    f[i][j][k]|=f[i-2][j][k+1];
                    g[i][j][k]|=g[i-2][j][k+1];
                }else if(i==0&&j>=2){
                    f[i][j][k]|=g[j-2][k][1];
                    g[i][j][k]|=f[j-2][k][1];
                }
                if(k>=2){
                    f[i][j][k]|=f[i+1][j][k-2];
                    g[i][j][k]|=g[i+1][j][k-2];
                }else if(k==0&&j>=2){
                    f[i][j][k]|=g[1][i][j-2];
                    g[i][j][k]|=f[1][i][j-2];
                }
            }
        }
    }

}
void Construct(int fl,int i,int j,int k,vector<int> &oans){
    if(i+j+k==2)return;
    if(fl==0){
        if(i>=2&&f[i-2][j][k+1]){
            oans.emplace_back(1);
            return Construct(0,i-2,j,k+1,oans);
        }else if(i==0&&j>=2&&g[j-2][k][1]){
            oans.emplace_back(1);
            return Construct(1,j-2,k,1,oans);
        }
        if(k>=2&&f[i+1][j][k-2]){
            oans.emplace_back(2);
            return Construct(0,i+1,j,k-2,oans);
        }else if(k==0&&j>=2&&g[1][i][j-2]){
            oans.emplace_back(2);
            return Construct(1,1,i,j-2,oans);
        }
    }else{
        if(i>=2&&g[i-2][j][k+1]){
            oans.emplace_back(1);
            return Construct(1,i-2,j,k+1,oans);
        }else if(i==0&&j>=2&&f[j-2][k][1]){
            oans.emplace_back(1);
            return Construct(0,j-2,k,1,oans);
        }
        if(k>=2&&g[i+1][j][k-2]){
            oans.emplace_back(2);
            return Construct(1,i+1,j,k-2,oans);
        }else if(k==0&&j>=2&&f[1][i][j-2]){
            oans.emplace_back(2);
            return Construct(0,1,i,j-2,oans);
        }
    }
}
void main(){
    read(n),read(m);
    for(int i=1;i<=n;++i)read(a[i]);
    for(int i=1;i<=m;++i)read(b[i]);
    if(n-m<=16){
        for(int i=0;i<1<<(n-m);++i){
            deque<int> q;
            for(int j=1;j<=n;++j)q.emplace_back(a[j]);
            for(int j=0;j<n-m;++j){
                if(~i>>j&1){
                    int tmp=q.front();q.pop_front();
                    tmp^=q.front();q.pop_front();
                    q.emplace_back(tmp);
                }else{
                    int tmp=q.back();q.pop_back();
                    tmp^=q.back();q.pop_back();
                    q.emplace_front(tmp);
                }
            }
            bool ok=1;
            for(int j=1;j<=m;++j)ok&=q.front()==b[j],q.pop_front();
            if(ok){
                puts("Yes");
                if(n==m)puts("");
                else{
                    for(int j=0;j<n-m;++j)printf("%d%c",(~i>>j&1?1:2)," \n"[j+1==n-m]);
                }
                return;
            }
        }
        puts("No");
        return;
    }
    if(m==1){
        int sum=0;
        for(int i=1;i<=n;++i)sum^=a[i];
        if(sum==b[1]){
            puts("Yes");
            for(int i=1;i<=n-m;++i)printf("1%c"," \n"[i==n-m]);
        }else puts("No");
        return;
    }
    if(m==2){
        int sum=0;
        for(int i=1;i<=n;++i)sum^=a[i];
        for(int i=1;i<=n;++i){
            int s=0;
            for(int j=i;j<=n;++j){
                s^=a[j];
                // printf("%d %d | %d %d\n",s,sum^s,b[1],b[2]);
                if(s==b[1]&&(s^sum)==b[2]){
                    // printf("g %d %d %d\n",i-1,j-i+1,n-j);
                    if(g[i-1][j-i+1][n-j]){
                        puts("Yes");
                        vector<int> oans;
                        Construct(1,i-1,j-i+1,n-j,oans);
                        // printf("o %d %d\n",oans.size(),n-m);
                        for(int i=0;i<oans.size();++i)printf("%d%c",oans[i]," \n"[i+1==n-m]);
                        return;
                    }
                }
                if(s==b[2]&&(s^sum)==b[1]){
                    // printf("f %d %d %d\n",i-1,j-i+1,n-j);
                    if(f[i-1][j-i+1][n-j]){
                        puts("Yes");
                        vector<int> oans;
                        Construct(0,i-1,j-i+1,n-j,oans);
                        // printf("o %d %d\n",oans.size(),n-m);
                        for(int i=0;i<oans.size();++i)printf("%d%c",oans[i]," \n"[i+1==n-m]);
                        return;
                    }
                }
            }
        }
        puts("No");
        return;
    }

}
}
bool ed;
signed main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    int T;cin>>C>>T;
    GSK::init();
    while(T--)GSK::main();
    // cerr<<"Time "<<(double)clock()/CLOCKS_PER_SEC<<endl;
    // cerr<<"Memo "<<(&ed-&bg)/1024.0/1024<<endl;
    return 0;
}
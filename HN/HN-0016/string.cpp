#include<iostream>
#include<vector>

using namespace std;

const int inf=1e9;

int n,k;
int a[205];
int b[205];

static inline void solveA(){
    for(int L=n;L<=15;++L){
        for(int S=0;S<(1<<L);++S){
            for(int i=0;i<L;++i)
                b[i]=(S>>i)&1;
            bool fl=false;
            for(int i=0;i+n-1<L;++i){
                bool ok=true;
                for(int j=0;j<n;++j){
                    if(b[i+j]!=a[j+1]){
                        ok=false;
                        break;
                    }
                }
                if(ok){
                    fl=true;
                    break;
                }
            }
            if(!fl)
                continue;
            int cnt=0;
            for(int l=0;l<L;++l){
                for(int r=l+1;r<=L;++r){
                    bool ok=true;
                    bool eq=true;
                    for(int i=0;i<r-l;++i){
                        if(a[i+1]!=b[l+i]){
                            ok=b[l+i]<a[i+1];
                            eq=false;
                            break;
                        }
                    }
                    if(eq)
                        ok=r-l<n;
                    if(ok)
                        ++cnt;
                }
            }
            if(cnt==k){
                for(int i=0;i<L;++i)
                    cout<<b[i];
                cout<<'\n';
                return;
            }
        }
    }
    cout<<"Impossible\n";
}
vector<int>ans;
static inline int calc(int x){
    int y=min(n-1,x);
    return y*(x+1)-y*(y+1)/2;
}
static inline bool dfs(int x,int las){
    if(!x)
        return true;
    for(int i=las;i;--i){
        int w=calc(i);
        if(w<=x&&dfs(x-w,i)){
            ans.push_back(i);
            return true;
        }
    }
    return false;
}
static inline void solveB(){
    if(k<calc(n)||n==1){
        cout<<"Impossible\n";
        return;
    }
    vector<int>ret;
    int sm=0;
    for(int i=1;i<=3000;++i){
        int w=calc(i);
        if(w>k)
            break;
        ans.clear();
        if(dfs(k-w,50)){
            ans.push_back(i);
            int s=(int)ans.size()-1;
            for(auto x:ans)
                s+=x;
            if(ret.empty()||s<sm){
                ret=ans;
                sm=s;
            }
        }
    }
    for(int i=1;i<=ret[0];++i)
        cout<<'0';
    for(int i=1;i<(int)ret.size();++i){
        cout<<'1';
        for(int j=1;j<=ret[i];++j)
            cout<<'0';
    }
    cout<<'\n';
    // for(int i=1;i<=10;++i)
    //     cerr<<calc(i)<<' ';
    // cerr<<endl;
}
namespace C{
int dp[205][2005][55];
pair<pair<pair<int,int>,int>,int>pre[205][2005][55];
static inline void solveC(){
    for(int i=0;i<=200;++i){
        for(int j=0;j<=k;++j){
            for(int x=0;x<=n;++x){
                dp[i][j][x]=-1;
                pre[i][j][x]={{{0,0},0},0};
            }
        }
    }
    dp[0][0][0]=0;
    for(int i=0;i<=200;++i){
        for(int j=0;j<=k;++j){
            for(int x=0;x<=i&&x<=n;++x){
                if(dp[i][j][x]!=-1){
                    dp[i][j][x]=max(dp[i][j][x],x);
                    if(i+j+1<=k&&dp[i][j][x]>dp[i+1][i+j+1][0]){
                        dp[i+1][i+j+1][0]=dp[i][j][x];
                        pre[i+1][i+j+1][0]={{{i,j},x},0};
                    }
                    int nj=j+((x>=n-1)?(n-1):(i+1));
                    int w=max(dp[i][j][x],x+1);
                    if(nj<=k&&w>=dp[i+1][nj][min(x+1,n)]){
                        dp[i+1][nj][min(x+1,n)]=w;
                        pre[i+1][nj][min(x+1,n)]={{{i,j},x},1};
                    }
                }
            }
        }
    }
    for(int i=1;i<=200;++i){
        for(int x=0;x<=n;++x){
            if(dp[i][k][x]>=n){
                ans.clear();
                int u=i,v=k,w=x;
                while(u){
                    auto p=pre[u][v][w];
                    u=p.first.first.first;
                    v=p.first.first.second;
                    w=p.first.second;
                    ans.push_back(p.second);
                }
                for(auto j:ans)
                    cout<<j;
                // cout<<i<<' '<<k<<' '<<x<<' '<<dp[i][k][x];
                cout<<'\n';
                return;
            }
        }
    }
    // if(k==19){
    //     for(int x=0;x<=n;++x)
    //         cerr<<dp[4][10][x]<<' ';
    //     cerr<<endl;
    //     for(int x=0;x<=n;++x)
    //         cerr<<dp[5][15][x]<<' ';
    //     cerr<<endl;
    //     for(int x=0;x<=n;++x)
    //         cerr<<dp[6][19][x]<<' ';
    //     cerr<<endl;
    // }
    cout<<"Impossible\n";
}
}

signed main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    ios::sync_with_stdio(false);
    cin.tie(0);
    int _id,T;
    cin>>_id>>T;
    while(T--){
        cin>>n>>k;
        for(int i=1;i<=n;++i){
            char c;
            cin>>c;
            a[i]=c-'0';
        }
        if(1<=_id&&_id<=3){
            solveA();
        }else if(4<=_id&&_id<=6){
            solveB();
        }else if(7<=_id&&_id<=9){
            C::solveC();
        }
    }
    return 0;
}
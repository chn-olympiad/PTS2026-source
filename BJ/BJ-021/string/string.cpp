#include<bits/stdc++.h>
#define up(i,l,r) for(int i=(l);i<=(r);++i)
#define down(i,l,r) for(int i=(l);i>=(r);--i)
#define pi pair<int,int>
#define p1 first
#define p2 second
#define m_p make_pair
#define pb push_back
#define eb emplace_back
using namespace std;
typedef long long ll;
inline ll read(){
    ll x=0;short t=1;char ch=getchar();
    while(ch<'0'||ch>'9'){if(ch=='-')t=-1;ch=getchar();}
    while(ch>='0'&&ch<='9')x=x*10+ch-'0',ch=getchar();
    return x*t;
}
const int N=55,K=2005,B=65;
const int L=500;
int n,k;
bitset<K>dp[L+5][N][B][2][2];
int vis[L+5][N][B][2][2];
char s[N];int nxt[N][2],d1[N][2],d2[N][2],sp[N][2];
namespace all_zero{
    bitset<2005>B[2005][2][2];
    int f[2005];
    bool chk(){up(i,1,n)if(s[i]!='0')return 0;return 1;}
    inline int S(int l,int r){return (l+r)*(r-l+1)/2;}
    void slv(){
        up(i,1,2000){f[i]=0;up(j,1,min(i,n-1))f[i]+=i-j+1;}
        up(i,0,2000)up(p,0,1)up(q,0,1)B[i][p][q].reset();
        B[0][1][0][0]=1;
        function<void(int,int,int,int)>dfs=[&](int x,int y,int p,int q){
            if(!x)return;
            if(p){dfs(x-1,y,0,q);cout<<"1";return;}
            up(j,1,x)up(o,0,1)if(y>=f[j]&&B[x-j][1][o][y-f[j]]&&((o|(j>=n))==q)){
                dfs(x-j,y-f[j],1,o);
                up(i,1,j)cout<<"0";return;
            }
        };
        up(i,1,2000){
            up(p,0,1)B[i][1][p]|=B[i-1][0][p];
            up(j,0,i-1)if(f[i-j]<=k)up(p,0,1)B[i][0][p|(i-j>=n)]|=B[j][1][p]<<f[i-j];
            if(B[i][0][1][k]){
                dfs(i,k,0,1);cout<<endl;
                return;
            }
        }
        cout<<"Impossible"<<endl;
    }
}
void slv(){
    n=read(),k=read();scanf("%s",s+1);
    if(all_zero::chk()){all_zero::slv();return;}
    memset(vis,0,sizeof(vis));
    up(i,0,L)up(j,0,N-1)up(k,0,B-1)up(p,0,1)up(q,0,1)dp[i][j][k][p][q].reset();
    up(i,1,n)up(j,0,1){
        nxt[i][j]=i+1;
        d1[i][j]=d2[i][j]=0;
        vector<int>ve;
        if(!j){
            if(s[i]=='1')ve.eb(1),d2[i][j]++;
            else d1[i][j]+=i-1;
        }else{
            if(i==n)d1[i][j]+=n-1;
            else d1[i][j]+=i;
        }
        if(!j)s[i]^=1;
        up(k,2,i){
            if(j){
                int c=0;
                while(c<i-k+1&&s[1+c]==s[k+c])c++;
                if(i==n&&c==i-k+1){nxt[i][j]=k;break;}
                if(c==i-k+1)d1[i][j]+=c;
                else if(s[1+c]<s[k+c])d1[i][j]+=c;
                else ve.eb(k),d2[i][j]++;
            }else{
                int c=0;
                while(c<i-k+1&&s[1+c]==s[k+c])c++;
                if(c==i-k+1){nxt[i][j]=k;break;}
                if(s[1+c]<s[k+c])d1[i][j]+=c;
                else ve.eb(k),d2[i][j]++;
            }
        }
        for(int p:ve)d1[i][j]+=nxt[i][j]-p;
        if(!j)s[i]^=1;
    }
    up(i,1,n)up(j,0,1){
        sp[i][j]=0;
        if(!j){
            if(s[i]=='1')sp[i][j]+=i;
            else sp[i][j]+=i-1;
        }else{
            if(i==n)sp[i][j]+=n-1;
            else sp[i][j]+=i;
        }
        if(!j)s[i]^=1;
        up(k,2,i){
            if(j){
                int c=0;
                while(c<i-k+1&&s[1+c]==s[k+c])c++;
                if(c==i-k+1)sp[i][j]+=c;
                else if(s[1+c]<s[k+c])sp[i][j]+=c;
                else sp[i][j]+=i-k+1;
            }else{
                int c=0;
                while(c<i-k+1&&s[1+c]==s[k+c])c++;
                if(c==i-k+1)sp[i][j]+=c;
                else if(s[1+c]<s[k+c])sp[i][j]+=c;
                else sp[i][j]+=i-k+1;
            }
        }
        if(!j)s[i]^=1;
    }
    // cout<<sp[n][1]<<endl;
    // up(i,1,n)up(j,0,1)printf("i = %d j = %d nxt = %d d1 = %d d2 = %d sp = %d\n",i,j,nxt[i][j],d1[i][j],d2[i][j],sp[i][j]);
    up(i,0,n-1)dp[1][i+1][0][0][0][0]=vis[1][i+1][0][0][0]=1;
    up(i,1,n)dp[1][i][0][i==n][1][0]=vis[1][i][0][i==n][1]=1;
    string ans;
    up(i,1,L){
        if(ans.size()&&i>=ans.size())break;
        up(j,1,n)up(_,0,B-1)up(p,0,1)up(q,0,1)/*if(dp[i][j][_][p][q].any())*/if(vis[i][j][_][p][q]){
            if(p){
                int L=j*_+sp[j][q];
                if(k>=L&&dp[i][j][_][p][q][k-L]&&i+j-1<(ans.size()?ans.size():int(1e9))){
                    // cout<<"expected len = "<<i+j-1<<endl;
                    // cout<<"test "<<i<<" "<<j<<" "<<_<<" "<<p<<" "<<q<<" "<<L<<" "<<sp[j][q]<<endl;
                    ans.clear();
                    function<void(int,int,int,int,int,int,int)>dfs=[&](int a,int b,int c,int d,int e,int f,int las){
                        // cout<<"dfs"<<a<<" "<<b<<" "<<c<<" "<<d<<" "<<e<<" "<<f<<endl;
                        bool fl=0;
                        up(j,1,n)up(p,0,1)up(q,0,1){
                            if(fl)continue;
                            int to=nxt[j][q];
                            if(j-to+2<=b);else continue;
                            if(j<n&&q)continue;
                            int o=e;{
                                int ni=a-to+1;
                                int _=c-d2[j][q];
                                int np=p|(b==n&&o);
                                int nk=f-d1[j][q]-_*(to-1);
                                if(np==d&&ni>=1&&_>=0&&nk>=0&&dp[ni][j][_][p][q][nk]){
                                    dfs(ni,j,_,p,q,nk,a);
                                    fl=1;
                                    break;
                                }
                            }
                        }
                        up(i,1,min(b,las-a)){
                            char r=s[i];if(i==b&&(!e))r^=1;
                            ans.pb(r);
                        }
                    };dfs(i,j,_,p,q,k-L,1e9);
                    // cout<<ans<<endl;
                }
            }
            if(j<n&&q)continue;
            if(_+d2[j][q]>=B)continue;
            int to=nxt[j][q];
            if(i+to-1>L)continue;
            auto now=dp[i][j][_][p][q];now<<=d1[j][q]+_*(to-1);
            if(!now.any())continue;
            // cout<<"trs"<<i<<" "<<j<<" "<<_<<" "<<p<<" "<<q<<" "<<"+ = "<<d1[j][q]+_*j<<endl;
            up(d,j-to+2,n)up(o,0,1){
                dp[i+to-1][d][_+d2[j][q]][p|(d==n&&o)][o]|=now;
                vis[i+to-1][d][_+d2[j][q]][p|(d==n&&o)][o]=1;
            }
        }
    }
    if(ans.empty())ans="Impossible";
    cout<<ans<<endl;
}
int main(){
    freopen("string.in","r",stdin),freopen("string.out","w",stdout);
    int c=read(),t=read();while(t--)slv();
    return 0;
}
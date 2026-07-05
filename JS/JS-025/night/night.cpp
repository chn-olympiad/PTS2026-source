#include<bits/stdc++.h>
using namespace std;
// #define int long long
#define ala(a,b,c) (a)+(b),(a)+(c)+1
#define alv(a) (a).begin(),(a).end()
#define ms0(a) memset(a,0,sizeof a)
#define msp(a) memset(a,0x3f,sizeof a)
#define msn(a) memset(a,-1,sizeof a)
#define msd(a) memset(a,0xcf,sizeof a)
#define pii pair<int,int>
#define arr(x) array<int,x>
#define endl '\n'
#define ok cerr<<"OK"<<endl
#define yes cout<<"Yes"<<endl
#define no cout<<"No"<<endl,void()
int Case=1;
const int mod=998244353;
const int inf=1e9;
const double eps=1e-6;
const int N=257,M=1e5+17;
template<class t> inline void cmax(t&a,t b){a=b<a?a:b;}
template<class t> inline void cmin(t&a,t b){a=a<b?a:b;}
inline int qp(int a,int b,int p=mod){int res=1;while(b){if(b&1)res=1ll*res*a%p;a=1ll*a*a%p,b>>=1;}return res;}

int Cs;
int n,m;
int a[N],b[N],c[N];
deque<int> dq;
int dp[N][N];
vector<int> e,v;
vector<int> solve(int x,int d){
    if(x==1) return {};
    vector<int> ans;
    if(x%2==0){
        for(int i=1;i<=x/2;i++) ans.push_back(d);
        vector<int> tmp=solve(x/2,3-d);
        for(int i:tmp) ans.push_back(i);
    }else{
        for(int i=1;i<=x/2;i++) ans.push_back(d);
        ans.push_back(3-d),ans.push_back(d);
        vector<int> tmp=solve(x/2-1,3-d);
        for(int i:tmp) ans.push_back(i);
    }
    return ans;
}

void Main(){

    cin>>n>>m;
    for(int i=1;i<=n;i++) cin>>a[i];
    for(int i=1;i<=m;i++) cin>>b[i];
    if(Cs<=2){
        for(int i=0;i<(1<<n-m);i++){
            while(dq.size()) dq.pop_back();
            for(int j=1;j<=n;j++) dq.push_back(a[j]);
            for(int j=0;j<n-m;j++){
                int x,y;
                if(i>>j&1) x=dq.front(),dq.pop_front(),y=dq.front(),dq.pop_front(),dq.push_back(x^y);
                else x=dq.back(),dq.pop_back(),y=dq.back(),dq.pop_back(),dq.push_front(x^y);
            }
            for(int j=1;j<=m;j++) if(b[j]!=dq.front()) goto fail;else dq.pop_front();
            yes;
            for(int j=0;j<n-m;j++) cout<<((i>>j&1)?1:2)<<" ";
            cout<<endl;
            return;
            fail:;
        }
        no;
    }else if(Cs<=3){
        int ans=0;
        for(int i=1;i<=n;i++) ans^=a[i];
        if(ans!=b[1]) no;
        else{
            yes;
            for(int i=1;i<=n-m;i++) cout<<"1 ";
            cout<<endl;
        }
    }else{
        for(int i=4;i<=n;i++) c[i]=c[i-1]^a[i];
        for(int i=3;i<=n;i++) for(int j=3;j<=m;j++) dp[i][j]=0;
        dp[3][3]=-1;
        for(int i=4;i<=n;i++){
            for(int j=3;j<=m;j++){
                for(int k=i;k>=4;k--){
                    if((i-k)%3==0&&(c[i]^c[k-1])==b[j]&&dp[k-1][j-1]) dp[i][j]=k-1;
                }
            }
        }
        if(dp[n][m]){
            yes;
            e.clear(),v.clear();
            int cur=n;
            while(cur!=3){
                int x=cur-dp[cur][m];
                if(x%2==0){
                    for(int i=1;i<=x/2;i++) v.push_back(2);
                    e.push_back(x/2);
                }else{
                    for(int i=1;i<=x/2;i++) v.push_back(2);
                    v.push_back(1),v.push_back(2);
                    e.push_back(x/2-1);
                }
                cur=dp[cur][m],m--;
            }
            for(int i:v) cout<<i<<" ";
            reverse(alv(e));
            for(int i:e){
                vector<int> tmp=solve(i,1);
                for(int j:tmp) cout<<j<<" ";
            }
            cout<<endl;
        }else no;
    }

    return;
}
string RdFile="night";
signed main(){
    freopen((RdFile+".in").c_str(),"r",stdin);
    freopen((RdFile+".out").c_str(),"w",stdout);
    ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
    cin>>Cs>>Case;
    while(Case--) Main();
    return 0;
}
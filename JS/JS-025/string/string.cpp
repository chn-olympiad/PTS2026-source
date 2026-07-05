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
#define no cout<<"Impossible"<<endl,void()
int Case=1;
const int mod=998244353;
const int inf=1e9;
const double eps=1e-6;
const int N=2e3+17,M=1e5+17;
template<class t> inline void cmax(t&a,t b){a=b<a?a:b;}
template<class t> inline void cmin(t&a,t b){a=a<b?a:b;}
inline int qp(int a,int b,int p=mod){int res=1;while(b){if(b&1)res=1ll*res*a%p;a=1ll*a*a%p,b>>=1;}return res;}

int Cs;
int n,k;string s;
bool is(int d,int x){
    for(int i=0;i<min(d,n);i++){
        if((x>>i&1)<s[i]-'0') return 1;
        if((x>>i&1)>s[i]-'0') return 0;
    }
    return d<n;
}
bool sam(int x){
    for(int i=0;i<n;i++){
        if((x>>i&1)!=s[i]-'0') return 0;
    }
    return 1;
}
bool check(int d,int x){
    int cnt=0;
    for(int i=0;i<d;i++){
        for(int j=i;j<d;j++) cnt+=is(j-i+1,x>>i&((1<<j-i+1)-1));
    }
    for(int i=0;i+n<=d;i++){
        if(sam(x>>i&((1<<n)-1))) return cnt==k;
    }
    return 0;
}
int dif(int x){if(x<n) return (x+1)*x/2;return x*(n-1)-(n-2)*(n-1)/2;}
void print(int d,int x){
    for(int i=0;i<d;i++) cout<<(x>>i&1);
    cout<<endl;
}
arr(2) dp[N];
arr(5) dps[N][N][2][2];

void Main(){

    cin>>n>>k>>s;
    if(Cs<=3){
        for(int i=n;i<=15;i++){
            for(int j=0;j<(1<<i);j++){
                if(check(i,j)) return print(i,j);
            }
        }
        return no;
    }else if(Cs<=6){
        if(n==1) no;
        else{
            if((n+2)*(n-1)/2>k) return no;
            for(int i=1;i<N;i++) dp[i][0]=inf;
            for(int i=n;dif(i)<=k;i++) dp[dif(i)]={i+1,i};
            for(int i=1;i<=k;i++){
                for(int j=0;j+dif(i)<=k;j++){
                    int cst=dp[j][0]+i+1;
                    cmin(dp[j+dif(i)],{cst,i}); 
                }
            }
            string ans;
            while(k){
                ans.push_back('1');
                for(int i=1;i<=dp[k][1];i++) ans.push_back('0');
                k-=dif(dp[k][1]);
            }
            for(int i=1;i<ans.size();i++) cout<<ans[i];
            cout<<endl;
        }
    }else{
        for(int i=0;i<N;i++) for(int j=0;j<N;j++) for(int l:{0,1}) for(int m:{0,1}) dps[i][j][l][m]={inf,0,0};
        dps[0][0][0][0]=dps[0][0][0][1]={0,0,0};
        for(int i=0;i<=k;i++){
            for(int l=0;l<=k;l++) for(int m:{0,1}){
                for(int j=1;i+(j+1)*j/2+l*j<=k&&l+j<=k;j++){
                    arr(5) tmp=dps[i][l][m][1];
                    tmp[0]+=j,tmp[1]=j,tmp[2]=(j+1)*j/2+l*j,tmp[3]=j,tmp[4]=m;
                    cmin(dps[i+(j+1)*j/2+l*j][l+j][m][0],tmp);
                }
            }
            for(int l=0;l<=k;l++) if(l!=0||n!=1) for(int m:{0,1}){
                for(int j=1;i+dif(j)+l*j<=k&&l+min(n-1,j)<=k;j++){
                    arr(5) tmp=dps[i][l][m][0];
                    tmp[0]+=j,tmp[1]=j,tmp[2]=dif(j)+l*j,tmp[3]=min(n-1,j),tmp[4]=m;
                    cmin(dps[i+dif(j)+l*j][l+min(n-1,j)][m|(j>=n)][1],tmp);
                }
            }
        }
        arr(3) o={inf,0,0};
        for(int i=0;i<=k;i++) cmin(o,(arr(3)){dps[k][i][1][0][0],i,0}),cmin(o,(arr(3)){dps[k][i][1][1][0],i,1});
        if(o[0]==inf) return no;
        arr(4) tmp={k,o[1],1,o[2]};
        string ans;
        while(tmp[0]){
            for(int i=1;i<=dps[tmp[0]][tmp[1]][tmp[2]][tmp[3]][1];i++) ans.push_back('0'+tmp[3]);
            arr(4) tmp2;
            tmp2[0]=tmp[0]-dps[tmp[0]][tmp[1]][tmp[2]][tmp[3]][2];
            tmp2[1]=tmp[1]-dps[tmp[0]][tmp[1]][tmp[2]][tmp[3]][3];
            tmp2[2]=dps[tmp[0]][tmp[1]][tmp[2]][tmp[3]][4];
            tmp2[3]=tmp[3]^1;
            tmp=tmp2;
        }
        cout<<ans<<endl;
        // cout<<"OOO"<<endl;
    }

    return;
}
string RdFile="string";
signed main(){
    freopen((RdFile+".in").c_str(),"r",stdin);
    freopen((RdFile+".out").c_str(),"w",stdout);
    ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
    cin>>Cs>>Case;
    while(Case--) Main();
    return 0;
}
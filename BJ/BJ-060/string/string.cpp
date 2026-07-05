#include<bits/stdc++.h>
// #define int long long
using namespace std;
const int N=3007;
int n,k;
int b[N];
struct Stat{
    int L,C;
    bool B;
};
inline bool Sub(int S,int L){
    if(n>L)return 0;
    for(int j=0;j<L-n+1;j++){
        bool f=1;
        for(int k=1;k<=n;k++){
            if(b[k]!=((S>>j+k-1)&1)){f=0;break;}
        }if(f)return 1;
    }return 0;
}
inline bool ge(int S,int i,int j){
    for(int p=1;p<=min(n,j-i+1);p++){
        if(b[p]!=(S>>(p+i-1)&1))return b[p]>(S>>(p+i-1)&1);
    }return (n>j-i+1);
}
inline void slvA(){
    cin>>n>>k;
    for(int i=1;i<=n;i++){
        char t;cin>>t;
        b[i]=t-'0';
    }
    for(int L=n;L<=15;L++){
        for(int S=0;S<(1<<L);S++){
            if(!Sub(S,L))continue;
            int Ans=0;
            for(int i=0;i<L;i++)for(int j=i;j<L;j++){
                if(ge(S,i,j))Ans++;
            }
            if(Ans==k){
                for(int i=0;i<L;i++)cout<<(S>>i&1);
                cout<<endl;
                return;
            }
        }
    }
    cout<<"Impossible"<<endl;
    return;
}
int Ms[N<<1];
bool dp[4550][N][2];
Stat Pre[4550][N][2];
inline void slvB(){
    cin>>n>>k;
    for(int i=1;i<=n;i++){
        char t;cin>>t;
        b[i]=t-'0';
    }
    if(n==1){
        cout<<"Impossible"<<endl;
        return;
    }
    int U=k*3/2+2;
    for(int i=1;i<=U;i++){
        Ms[i]=0;
        for(int j=1;j<=min(i,n-1);j++)Ms[i]+=(i-j+1);
        if(Ms[i]>k){U=i;break;}
    }
    for(int i=0;i<=U*2+3;i++)for(int j=0;j<=k;j++)dp[i][j][0]=dp[i][j][1]=0;
    dp[0][0][0]=1;
    for(int p=1;p<U;p++){
        if(Ms[p]>k)continue;
        for(int i=0;i<=U*2+3-p-1;i++){
            for(int j=0;j<=k-Ms[p];j++){
                dp[i+p+1][j+Ms[p]][(p>=n)]|=dp[i][j][0];
                if(dp[i][j][0])Pre[i+p+1][j+Ms[p]][p>=n]=(Stat){i,j,0};
                dp[i+p+1][j+Ms[p]][1]|=dp[i][j][1];
                if(dp[i][j][1])Pre[i+p+1][j+Ms[p]][p>=n]=(Stat){i,j,1};
            }
        }
    }
    vector<int> Ans;
    for(int j=1;j<=U*2;j++){
        if(dp[j][k][1]){
            Stat t=(Stat){j,k,1};
            while(t.L!=0){
                if(t.L!=j)Ans.push_back(1);
                Stat P=Pre[t.L][t.C][t.B];
                for(int j=P.L+2;j<=t.L;j++)Ans.push_back(0);
                t=P;
            }
            for(auto x:Ans)cout<<x;
            cout<<endl;
            return;
        }
    }
    cout<<"Impossible"<<endl;
    return;
}
signed main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    int id,T;
    cin>>id>>T;
    if(id<=3){
        while(T--)slvA();
        return 0;
    }if(4<=id&&id<=6){
        while(T--)slvB();
        return 0;
    }
    return 0;
}
#include<bits/stdc++.h>
#define int long long
void read(int &x){
    x=0;char c=getchar();bool neg=0;
    for(;!isdigit(c);c=getchar())neg=(c=='-');
    for(;isdigit(c);c=getchar())x=(x<<1)+(x<<3)+(c^48);
    if(neg)x=-x;
}
#define read2(a,b) read(a),read(b)
#define read3(a,b,c) read2(a,b),read(c)
using namespace std;
struct solution1{
    int n,k;
    string s;
    bool chk(string t){
        bool sub=0;
        for(int i=0;i+s.size()<=t.size();i++){
            bool ok=1;
            for(int j=0;j<s.size();j++)if(s[j]!=t[i+j])ok=0;
            if(ok)sub=1;
        }
        if(!sub)return 0;
        int sum=0;
        for(int l=0;l<t.size();l++){
            string str;
            for(int r=l;r<t.size();r++){
                str.push_back(t[r]);
                if(str<s)sum++;
                else break;
            }
        }
        return sum==k;
    }
    void slv(){
        read2(n,k);
        cin>>s;
        for(int i=n;i<=15;i++)
        for(int S=0;S<(1<<i);S++){
            string t;
            for(int j=0;j<i;j++)putchar((S>>j&1)+'0');
            if(chk(t)){
                cout<<t<<endl;
                return;
            }
        }
        cout<<"Impossible"<<endl;
    }
};
struct solution2{
    int n,k;
    string s;
    int calc(int m){
        int res=0;
        for(int i=1;i<=min(n-1,m);i++)res+=m-i+1;
        return res;
    }
    int dp[2005],pre[2005];
    void prt(int p){
        if(p){
            prt(p-calc(pre[p]));
            while(pre[p]--)putchar('0');
            if(p==k)putchar('\n');
            else putchar('1');
        }

    }
    void slv(){
        read2(n,k);
        cin>>s;
        if(k<calc(n)){
            cout<<"Impossible"<<endl;
            return;
        }
        if(n==1&&k!=0){
            cout<<"Impossible"<<endl;
            return;
        }
        if(n==1){
            cout<<0<<endl;
            return;
        }
        memset(dp,0x3f,sizeof dp);
        dp[0]=0;
        for(int i=1;i<=k;i++){
            for(int j=1;j<=i;j++){
                int res=calc(j);
                if(res>i)break;
                dp[i]=(dp[i]>dp[i-calc(j)]+j+1)?(pre[i]=j,dp[i-calc(j)]+j+1):dp[i];
            }
        }
        prt(k);
    }
};
struct solution3{
    int n,k;
    string s;
    bitset<2005>dp[4005][55][2];
    void prt(int a,int b,int c,int d){
        if(a==0)return;
        if(b==n){
            putchar('1');
            if(dp[a-1][n][1][d-n+1])prt(a-1,n,1,d-n+1);
            else if(dp[a-1][n-1][1][d-n+1])prt(a-1,n-1,1,d-n+1);
            else prt(a-1,n-1,0,d-n+1);
            return;
        }
        if(b==0){
            putchar('0');
            for(int i=0;i<=n;i++)if(dp[a-1][i][c][d-a]){prt(a-1,i,c,d-a);return;}
            return;
        }
        putchar('1');
        prt(a-1,b-1,c,d-a);
    }
    int calc(int m){
        int res=0;
        for(int i=1;i<=min(n-1,m);i++)res+=m-i+1;
        return res;
    }
    void slv(){
        read2(n,k);
        cin>>s;
        dp[0][0][0][0]=1;
        for(int i=1;i<=k+k;i++){
            if(calc(i)>k){
                cout<<"Impossible"<<endl;
                return;
            }
            for(int j=1;j<n;j++){
                dp[i][0][0]|=(dp[i-1][j][0]<<i);
                dp[i][0][1]|=(dp[i-1][j][1]<<i);
                dp[i][j][0]|=(dp[i-1][j-1][0]<<i);
                dp[i][j][1]|=(dp[i-1][j-1][1]<<i);
            }
            dp[i][n][1]|=(dp[i-1][n-1][0]<<(n-1));
            dp[i][n][1]|=(dp[i-1][n-1][1]<<(n-1));
            dp[i][n][1]|=(dp[i-1][n][1]<<(n-1));
            dp[i][0][0]|=(dp[i-1][0][0]<<i);
            dp[i][0][1]|=(dp[i-1][0][1]<<i);
            dp[i][0][0]|=(dp[i-1][n][0]<<i);
            dp[i][0][1]|=(dp[i-1][n][1]<<i);
            for(int j=0;j<=n;j++){
                // for(int p=0;p<)
                if(dp[i][j][1][k]){
                    prt(i,j,1,k);
                    // cout<<"ok"<<endl;
                    return;
                }
            }
        }
                cout<<"Impossible"<<endl;
    }
};
signed main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    int c,t;read2(c,t);while(t--){
        if(c<=3)solution1().slv();
        else if(c<=6)solution2().slv();
        else if(c<=9)solution3().slv();
    }
    return 0;
}
//我常忆去，生瞬定在海。
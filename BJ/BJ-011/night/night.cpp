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
    int n,m,a[255],b[255];
    bool chk(int S){
        deque<int>q;
        for(int i=1;i<=n;i++)q.push_back(a[i]);
        for(int i=0;i<n-m;i++)if(S>>i&1){
            int x=q.back();q.pop_back();
            int y=q.back();q.pop_back();
            q.push_front(x^y);
        }
        else{
            int x=q.front();q.pop_front();
            int y=q.front();q.pop_front();
            q.push_back(x^y);
        }
        for(int i=1;i<=m;i++){
            if(b[i]!=q.front())return 0;
            q.pop_front();
        }
        return 1;
    }
    void slv(){
        read2(n,m);
        for(int i=1;i<=n;i++)read(a[i]);
        for(int i=1;i<=m;i++)read(b[i]);
        for(int S=0;S<(1<<n-m);S++){
            if(chk(S)){
                cout<<"Yes\n";
                for(int i=0;i<n-m;i++)cout<<(S>>i&1)+1<<" ";cout<<endl;
                return;
            }
        }
        cout<<"No\n";
    }
};struct solution2{
    int n,m,a[255],b[255];
    void slv(){
        read2(n,m);
        for(int i=1;i<=n;i++)read(a[i]);
        for(int i=1;i<=m;i++)read(b[i]);
        int sum=0;
        for(int i=1;i<=n;i++)sum^=a[i];
        if(sum!=b[1])cout<<"No\n";
        else{
            cout<<"Yes"<<endl;
            for(int i=1;i<=n-1;i++)cout<<1<<" ";cout<<endl;
        }
    }
};struct solution3{
    int n,m,a[255],b[255],dp[255][255],l;
    int pre[255][255];
    void prt(int x,int y){
        if(y<l)return;
        int cnt=x-pre[x][y];
        cnt/=3;
        for(int i=1;i<cnt;i++)cout<<"2 2 1 ";
        cout<<"2 2 ";
        prt(pre[x][y],y-1);
        cout<<"1 ";
    }
    void slv(){
        read2(n,m);
        for(int i=1;i<=n;i++)read(a[i]);
        for(int i=1;i<=m;i++)read(b[i]);
        if((n-m)%3){
            cout<<"No\n";
            return;
        }
        for(int i=1;i<=n-(n-m)/3*4;i++)if(a[i]!=b[i]){
            cout<<"No\n";
            return;
        }
        for(int i=1;i<=n;i++)a[i]^=a[i-1];
        l=max(n-(n-m)/3*4+1,4ll);
        dp[l-1][l-1]=1;
        for(int i=l;i<=n;i++){
            for(int j=l;j<=m;j++){
                for(int k=i-3;k>=l;k-=3){
                    if((a[i]^a[k-1])==b[j]){
                        dp[i][j]|=dp[k-1][j-1];
                        if(dp[k-1][j-1])pre[i][j]=k-1;
                    }
                }
            }
        }
        if(dp[n][m]){
            cout<<"Yes"<<endl;
            prt(n,m);
            putchar('\n');
        }
        else cout<<"No\n";
    }
};
signed main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    int c,t;read2(c,t);while(t--){
        if(c<=2)solution1().slv();
        else if(c<=3)solution2().slv();
        else if(c>=7&&c<=11)solution3().slv();
        else cout<<"No\n";
    }
    return 0;
}
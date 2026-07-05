#include<bits/stdc++.h>
using namespace std;
int n,k;
string s;
namespace baoli{
    bool check(int m,string t){
        int flag=0;
        for(int i=0;i+n-1<m;++i) if(t.substr(i,n)==s) flag=1;
        if(!flag) return 0;

        int num=0;
        for(int i=0;i<m;++i) {
            for(int j=1;i+j-1<m;++j) {
                if(t.substr(i,j)<s) num++;
            }
        }
        return num==k;
    }
    void solve(){
        cin>>n>>k>>s;
        int flag=0;
        for(int i=n;i<=15;++i) {
            for(int j=0;j<(1<<i);++j) {
                string t;
                for(int k=0;k<i;++k) t+='0'+((j>>k)&1);
                if(check(i,t)) {flag=1; cout<<t<<'\n';}
                if(flag) break;
            }
            if(flag) break;
        }
        if(flag==0) cout<<"Impossible\n";
    }
}
namespace subA{
    int dp[2005][2005][2];
    tuple<int,int,int> pre[2005][2005][2];
    void print(int k,int pos,int s){
        if(k==0) return;
        auto e=pre[k][pos][s]; 
        int x=get<0>(e),y=get<1>(e),z=get<2>(e);
        print(x,y,z);
        cout<<(pos==0?1:0);
    }
    void solve(){
        cin>>n>>k>>s;
        memset(dp,0x3f,sizeof(dp));
        dp[0][0][0]=0;
        for(int i=0;i<=k;++i) {
            for(int j=k;j>=0;--j) {
                int now=min(j+1,n-1);
                if(i+now<=k&&dp[i+now][j+1][(j+1>=n?1:0)]>dp[i][j][0]+1) {
                    dp[i+now][j+1][(j+1>=n?1:0)]=dp[i][j][0]+1;
                    pre[i+now][j+1][(j+1>=n?1:0)]=make_tuple(i,j,0);
                } 
                if(i+now<=k&&dp[i+now][j+1][1]>dp[i][j][1]+1) {
                    dp[i+now][j+1][1]=dp[i][j][1]+1;
                    pre[i+now][j+1][1]=make_tuple(i,j,1);
                }
                if(j==0) continue;
                if(dp[i][0][0]>dp[i][j][0]+1) {
                    dp[i][0][0]=dp[i][j][0]+1;
                    pre[i][0][0]=make_tuple(i,j,0);
                }
                if(dp[i][0][1]>dp[i][j][1]+1) {
                    dp[i][0][1]=dp[i][j][1]+1;
                    pre[i][0][1]=make_tuple(i,j,1);
                }
            }
        }
        int ans=1e9,pos=-1;
        for(int i=0;i<=k;++i) {
            if(dp[k][i][1]<ans) ans=dp[k][i][1],pos=i;
        }
        if(pos==-1) cout<<"Impossible\n";
        else {
            print(k,pos,1);
            cout<<'\n';
        }
    }
}
namespace subB{
    bitset<5500> dp[101][51][101];
    void print(int i,int j,int f,int num){
        if(i==0) return;
        int pref=f-(j==n?1:0);
        // assert(num>=f);
        if(j!=0&&dp[i-1][j-1][pref].test(num-f)) {
            print(i-1,j-1,pref,num-f);
            cout<<1;
            return;
        }
        if(j==n&&dp[i-1][j][pref].test(num-f)) {
            print(i-1,j,pref,num-f);
            cout<<1;
            return;
        }
        // assert(j==0);
        for(int prej=0;prej<=n;++prej) {
            if(dp[i-1][prej][f].test(num-f)) {
                print(i-1,prej,f,num-f);
                cout<<0;
                return;
            }
        }
        // assert(0);
    }
    void solve(){
        cin>>n>>k>>s;
        for(int i=0;i<=100;++i) for(int j=0;j<=n;++j) for(int f=0;f<=100;++f) dp[i][j][f].reset();
        dp[0][0][0].set(0);

        for(int i=0;i<100;++i) {
            // printf("i=%d\n",i);
            for(int j=0;j<=n;++j) {
                for(int f=0;f<=max(0,i-n+1);++f) {
                    int nxtf=f+(j+1>=n?1:0);
                    dp[i+1][min(j+1,n)][nxtf]|=(dp[i][j][f]<<nxtf); //1
                    dp[i+1][0][f]|=(dp[i][j][f]<<f); //0

                    // if(i<=20){
                    //     printf("dp[%d][%d][%d]\n",i,j,f);
                    //     for(int g=0;g<=100;++g) {
                        
                    //     if(dp[i][j][f].test(g)) printf("%d ",g);
                    //     }
                    //     printf("\n");
                    // }
                }
            }
        }
        int ii=-1,jj=-1,ff=-1,num=-1;
        for(int i=100;i>=n&&(i*(i+1)/2)>=k;--i) {
            for(int j=0;j<=n;++j) for(int f=1;f<=i-n+1;++f) {
                //     if(i==14) { printf("dp[%d][%d][%d]\n",i,j,f);
                //         for(int g=0;g<=100;++g) {
                        
                //         if(dp[i][j][f].test(g)) printf("%d ",g);
                //         }
                //         printf("\n"); }
                // if(i==14) printf("i=%d j=%d f=%d num=%d\n",i,j,f,i*(i+1)/2-k);
                if(dp[i][j][f].test(i*(i+1)/2-k)) {
                    ii=i; jj=j; ff=f; num=i*(i+1)/2-k;
                    // printf("i=%d j=%d f=%d test\n",i,j,f);
                }
            }
        }
        if(ii==-1) cout<<"Impossible\n";
        else {
            print(ii,jj,ff,num); 
            // printf("(%d,%d,%d) %d\n",ii,jj,ff,num);
            cout<<'\n';
        }
    }
}
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    // freopen("input.txt","r",stdin);
    // freopen("output.txt","w",stdout);
	ios_base::sync_with_stdio(false);
	cin.tie(0); cout.tie(0);
	int id,T; cin>>id>>T;
    while(T--) {
        if(id<=3) baoli::solve();
        if(4<=id&&id<=6) subA::solve();
        if(7<=id&&id<=9) subB::solve();
    }
	return 0;
}
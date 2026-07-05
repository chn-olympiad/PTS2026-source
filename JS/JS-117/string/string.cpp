#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef __int128 i128;
typedef pair<int,int> pii;
typedef pair<ll,ll> pll;
template<typename T>
void chmax(T &x,T y){
    if(x<y) x=y;
}
template<typename T>
void chmin(T &x,T y){
    if(x>y) x=y;
}
int C,T;
namespace Solve{
    const int N=205,K=3005;
    int n,k;
    string s;
namespace Solve1{
    unsigned int S;
    bool check(int len,unsigned int mask){
        bool flag=0;
        for(int i=0;i<len;i++){
            if(((mask>>i)&((1<<n)-1))==S){
                flag=1; break;
            }
        }
        if(!flag) return false;
        int cnt=0;
        for(int i=0;i<len;i++)
            for(int j=i;j<len;j++){
                int sub=(mask>>i)&((1<<(j-i+1))-1);
                bool flag=0;
                for(int k=0;k<j-i+1&&k<n;k++){
                    if((sub>>k&1)<(S>>k&1)){
                        cnt++; flag=1; break;
                    }
                    if((sub>>k&1)>(S>>k&1)){
                        flag=1;
                        break;
                    }
                }
                if(!flag&&j-i+1<n) cnt++;
            }
        return cnt==k;
    }
    void main(){//cout<<T<<' ';
        S=0;
        for(int i=0;i<n;i++){
            if(s[i]=='1') S|=(1<<i);
        }
        for(int len=n;len<=15;len++){
            for(int t=0;t<1<<len;t++){
                if(check(len,t)){
                    for(int i=0;i<len;i++)
                        cout<<(t>>i&1);
                    cout<<'\n';
                    return ;
                }
            }
        }
        cout<<"Impossible\n";
    }
}
//----------
    void main(){
        cin>>n>>k>>s;
        if(C<=3){
            Solve1::main();
            return ;
        }
        else if(C<=6){
            if(n==1||n*(n+1)/2-1>k){
                cout<<"Impossible\n";
                return ;
            }
            int sum=0;
            vector<int> len;
            for(int i=1;i<n&&k>=sum;i++){
                sum+=i;
                len.push_back(sum);
            }
            for(int i=n;k>=sum;i++){
                sum+=n-1;
                len.push_back(sum);
            }
            int m=len.size();
            vector<vector<int>> f(m+1,vector<int>(k+1,0x3f3f3f3f));
            f[m][0]=0;
            for(int i=m-1;i>=0;i--){
                for(int j=0;j<=k;j++){
                    f[i][j]=f[i+1][j];
                    if(j>=len[i]) chmin(f[i][j],f[i][j-len[i]]+i+2);
                }
            }
            int minn=0x3f3f3f3f,mins=-1,t1=-1;
            for(int s=n*(n+1)/2-1,t=n;s<=k;s+=n-1,t++)
                if(f[0][k-s]+t<minn) minn=f[0][k-s]+t,mins=k-s,t1=t;
            if(minn==0x3f3f3f3f){
                cout<<"Impossible\n";
                return ;
            }
            for(int u=0;u<t1;u++) cout<<"0";
            int i=0,j=mins;
            while(i<m){
                if(f[i+1][j]==f[i][j]) i++;
                else{
                    j-=len[i];
                    cout<<"1";
                    for(int u=0;u<=i;u++) cout<<"0";
                }
            }
            cout<<'\n';
            return ;
        }
        else if(C<=9){
        }
    }
}
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);
    cin>>C>>T;
    while(T--){
        Solve::main();
    }
    return 0;
}
#include<bits/stdc++.h>
using namespace std;
int C,T,n,k,t[100005],id,dp[100005],pre[100005];
char s[505],c[100005];
bool check(int x,int l){
    int len=strlen(s+1);
    for(int i=1;i<=l;i++)t[i]=(x>>i-1)&1;
    bool f=0;
    for(int i=1;i+len-1<=l;i++){
        bool fl=1;
        for(int j=1;j<=len;j++){
            if(t[i+j-1]!=s[j]-48)fl=0;
        }
        if(fl){
            f=1;
            break;
        }
    }
    
    if(!f)return false;
    // for(int i=1;i<=l;i++)cout<<t[i];cout<<endl;
    int sum=0;
    for(int i=1;i<=l;i++){
        for(int j=i,k=1;j<=l&&k<=len;j++,k++){
            if(s[k]-48!=t[j]){
                if(s[k]-48<t[j])break;
                sum+=l-j+1;
                break;
            }
            else if(k!=len)sum++;
        }
    }
    if(sum==k){
        for(int i=1;i<=l;i++)cout<<t[i];
        cout<<endl;
    }
    return sum==k;
    
}
bool solve(int x){
    for(int i=0;i<(1<<x);i++)if(check(i,x))return true;
    return false;
}
signed main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>C>>T;
    while(T--){
        cin>>n>>k;
        cin>>s+1;
        if(C>=4&&C<=6){
            dp[0]=0;
            for(int i=1;i<=2*n;i++)dp[i]=1e9;
            for(int i=1;i<=2*n;i++){
                for(int j=1;j<n;j++){
                    int v=(j+1)*j/2;
                    if(v<=i){
                        if(dp[i-v]+j+1<dp[i]){
                            dp[i]=dp[i-v]+j+1;
                            pre[i]=j;
                        }
                    }
                }
            }
            
            int len=strlen(s+1);int cnt=len;int sum=(len+1)*len/2-1;
            for(int i=1;i<=len;i++)c[i]=s[i];
            int p=len;
            while(sum<k){
                if(sum+2*min(p+1,len-1)<=k){
                    sum+=min(p+1,len-1);
                    c[++cnt]='0';
                    p++;
                }
                else {
                    int x=k-sum;
                    if(!(x-len+1<0||dp[x]<1+dp[x-len+1])){
                        x-=len-1;
                        c[++cnt]='0';
                    }
                    while(x){
                        c[++cnt]='1';
                        for(int i=1;i<=pre[x];i++)c[++cnt]='0';
                        x-=(pre[x]+1)*pre[x]/2;
                    }
                    sum=k;
                    break; 
                }
            }
            if(sum==k)for(int i=1;i<=cnt;i++)cout<<c[i];
            else cout<<"Impossible";
            cout<<endl;
            continue;
        }
        bool f=0;
        for(int len=strlen(s+1);len<=15;len++){
            if(solve(len)){
                f=1;
                break;
            }
        }
        if(!f)cout<<"Impossible"<<endl;
    }
    return 0;
}
/*
g++ test.cpp -o a -std=c++14 -O2 -static
./a < day1/string/string1.in > 1.out

diff 1.out day1/string/string1.ans -Bb
0 1
4 17
1100

4 1
7 2000
0000000
46 964
0000000000000000000000000000000000000000000000
6 2000
000000
47 296
00000000000000000000000000000000000000000000000
46 459
0000000000000000000000000000000000000000000000


*/

#include<bits/stdc++.h>
#define int long long
using namespace std;
int cc,tt,n;
string s;int k;
void work1(){
    for(int i=0;i<s.length();i++)s[i]-='0';
    for(int len=1;len<=15;len++){
        for(int p=0;p<(1<<len);p++){
            int cnt=0,flag=0;
            for(int i=0;i<len;i++){
                for(int j=i;j<len;j++){
                    if((1&(p>>j))==s[j-i]){
                        if(j-i==s.length()-1){
                            flag=1;
                            break;
                        }
                        else cnt++;
                    }
                    else if((1&(p>>j))<s[j-i]){
                        cnt+=len-j;
                        break;
                    }
                    else break;
                }
            }
            if(cnt==k&&flag){
                for(int i=0;i<len;i++){
                    cout<<((p>>i)&1);
                }cout<<'\n';
                return;
            }
        }
    }
    cout<<"Impossible\n";
}
int dp[2005],fm[2005];//use sum=k min cost
int val(int x){
    if(x<n)return x*(x+1)/2;
    return n*(n-1)/2+(n-1)*(x-n+1);
}
void check(string ans){
    int flag=0,cnt=0;
    for(int i=0;i<ans.size();i++){
        for(int j=i;j<ans.size();j++){
                if(ans[j]==s[j-i]){
                    if(j-i==s.length()-1){
                        flag=1;
                        break;
                    }
                    else cnt++;
                }
                else if(ans[j]<s[j-i]){
                    cnt+=ans.size()-j;
                    break;
                }
                else break;
        }
    }
    assert(flag&&cnt==k);
}
void work2(){
    if(k<n*(n+1)/2-1){
        cout<<"Impossible\n";
        return;
    }
    for(int i=0;i<=k;i++)dp[i]=1e18;
    for(int j=n;j<=k+1;j++)if(val(j)<=k)dp[val(j)]=j,fm[val(j)]=j;
    for(int i=1;i<=k;i++){
        for(int j=0;j+val(i)<=k;j++){
            if(dp[j]+i+1<dp[val(i)+j]){
                dp[val(i)+j]=dp[j]+i+1;fm[val(i)+j]=i;
            }
        }
    }
    int nw=k;
    string ans;
    while(1){
        if(val(fm[nw])==nw){
            while(fm[nw]--)ans+='0';
            break;
        }
        for(int i=1;i<=fm[nw];i++)ans+='0';ans+='1';nw-=val(fm[nw]);
    }
    cout<<ans<<'\n';
    //check(ans);
}
signed main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    cin>>cc>>tt;
    while(tt--){
        cin>>n>>k>>s;
        if(s=="0"){
            cout<<"Impossible\n";
            continue;
        }
        if(cc<=3)work1();
        else if(4<=cc&&cc<=6)work2();
        else{
            cout<<"Impossible\n";
            continue;
        }
    }
    return 0;
}

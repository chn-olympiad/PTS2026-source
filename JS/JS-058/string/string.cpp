#include <bits/stdc++.h>
using namespace std;
#define int long long
const int N=505,Mod=998244353;
string s;
int n,K,h[20];
bool f[20];
bool check(int k){
    int cnt=0;
    for(int i=15;i>=0;i--){
        if(cnt){f[cnt]=k&(1<<i);cnt++;}
        if(k&(1<<i) && cnt==0)cnt++;
    }
    int num=0;
    for(int i=1;i+n-1<=cnt;i++){
        for(int j=i;j<=i+n-1;j++){
            if(s[j-i]-'0'!=f[j])break;
            if(j==i+n-1)num++;
        }
    }
    if(!num)return 0;
    num=0;
    for(int i=1;i<=cnt;i++){
        for(int j=i;j<=cnt;j++){
            if(s[j-i]-'0'>f[j]){
                num+=cnt-j+1;
                break;
            }
            if(s[j-i]-'0'<f[j])break;
        }
    }
    if(num==K)return 1;
    return 0;
}
signed main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    ios::sync_with_stdio(0);
    int c,T;cin>>c>>T;
    while(T--){
        cin>>n>>K>>s;
        for(int i=1;i<=20;i++)s+=char('0'-1);
        int ans=0;
        for(int i=1;i<(1<<16);i++){
            if(check(i)){ans=i;break;}
        }
        if(ans==0)cout<<"Impossible"<<'\n';
        else{
            int cnt=0;
            for(int i=15;i>=0;i--){
                if(cnt)cout<<(ans&(1<<i));
                if(ans&(1<<i))cnt++;
            }
            cout<<'\n';
        }
    }
    return 0;
}


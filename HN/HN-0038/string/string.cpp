#include<bits/stdc++.h>
#define mk make_pair
using namespace std;
const int N=60,K=2e3+10;
bool p1;
int c,T,n,k,len_min;
struct fr{
    int j,k;
};
map<pair<int,pair<int,int> >,fr>mp;
bool dp[K][N*4][K*2];
bool p2;
string s,t,ans;
int check(string ss){
    int res=0,fl=-1;
    for(int i=0;i<ss.size();i++){
        for(int j=i;j<ss.size();j++){
            if(s[j-i]==ss[j]){
                if(j-i+1==n){
                    fl=1;
                    break;
                }
                else
                    res++;
            }
            else if(s[j-i]<ss[j])
                break;
            else{
                res+=ss.size()-j;
                break;
            }
        }
    }    
    return fl*res;
}
void dfs(int x,string str){
    if(x>len_min)
        return;
    if(check(str)==k){
        len_min=x-1;
        ans=str;
        return;
    }
    dfs(x+1,str+'0');
    dfs(x+1,str+'1');
    return;
}
void solve_all_zero(){
    int res=(n*(n-1))/2+n-1,fl=0,len=1;
    // memset(dp,0,sizeof dp);
    if(n==1&&k>0){
        cout<<-1<<'\n';
        return;
    }
    // for(int i=0;i<=ans.size();i++)
    //     for(int j=0;j<=N*4-1;j++)
    //         for(int p=0;p<=k;p++)
    //             dp[i][j][p]=0;
    ans="";
    if(res>k){
        cout<<"Impossible\n";
        return;
    }
    if(res==k){
        cout<<s<<'\n';
        return;
    }
    cout<<s;
    for(int i=1;i<=(k-res)/(n-1)-1;i++)
        cout<<'0';
    k-=res;
    // cout<<'\n'<<k<<' '<<n-1<<' '<<k%(n-1);
    if(k%(n-1)==0){
        cout<<"0\n";
        return;
    }
    int fll=0;
    len_min=20;
    if(k>=n*2-2){
        k%=n-1;
        k+=(n-1)*2;
        dfs(2,"1");
    }
    if(k>=n-1){
        k%=n-1;
        k+=n-1;
        dfs(2,"1");
    }
    fll=len_min;
    k%=n-1;
    dfs(2,"1");
    if(len_min==fll)
        cout<<ans<<'\n';
    else{
        cout<<0;
        cout<<ans<<'\n';
    }
    return;
}
signed main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    ios::sync_with_stdio(false);
    cin.tie(0);cout.tie(0);
    cin>>c>>T;
    while(T--){
        cin>>n>>k;
        cin>>s;
        if(c<=3){
            len_min=16;
            dfs(1,"");
            if(len_min>15)
                cout<<"Impossible\n";
            else
                cout<<ans<<'\n';
        }
        else if(c<=6)
            solve_all_zero();
    }
    return 0;
}/*
4 5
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
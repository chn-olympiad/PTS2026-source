#include<bits/stdc++.h>
using namespace std;
#define int long long
const int maxl=15;
const int maxn=205;
bool dp[maxn][maxn][maxn];
pair<int,pair<int,int> > g[maxn][maxn][maxn];
string ans,cur,s;
int len,c,t,n,k;
int check(string x){
    if(x.find(s)==string::npos)return -1;
    int res=0;
    for(int l=0;l<x.size();l++){
        for(int len=1;len+l<=x.size();len++){
            string str=x.substr(l,len);
            if(str<s){res++;}
        }
    }return res;
}
void dfs(int x){
    int sum=check(cur);
    if(sum==k){
        if(x<len)len=x,ans=cur;
        return;
    }
    if(x>=len)return;
    if(sum>k)return;
    if(x>maxl)return;
    cur.push_back('1');dfs(x+1);cur.pop_back();
    cur.push_back('0');dfs(x+1);cur.pop_back();
}
void solve(){
    len=INT_MAX;
    cin>>n>>k>>s;
    dfs(0);
    if(len==INT_MAX)cout<<"Impossible\n";
    else cout<<ans<<"\n";
}
int chk(int x){
    int sum=0;
    if(x-n+2<=0){
        for(int i=0;i<=min(x,n-2);i++)sum+=(n-2-i);
        if(sum==k)return -1;
        return sum>k;
    }
    sum=(x-n+2)*(n-1);
    for(int i=0;i<=n-2;i++)sum+=(n-2-i);
    if(sum==k)return -1;
    return sum>k;
}
int cal(int x){
    int sum=0;
    if(x-n+2<=0){
        for(int i=0;i<=min(x,n-2);i++)sum+=(n-2-i);
        return sum;
    }
    sum=(x-n+2)*(n-1);
    for(int i=0;i<=n-2;i++)sum+=(n-2-i);
    return sum;
}
void solve2(){
    cin>>n>>k>>s;
    int l=n,r=1e9;
    while(l<r){
        int mid=(l+r)/2;
        int res=chk(mid);
        if(res==-1){r=mid;break;}
        if(res==1)r=mid-1;
        else l=mid+1;
    }
    int rem=k-cal(r);
    int rem2=cal(r+1)-k;
    if(rem<0){cout<<"Impossible\n";return;}
    if(rem==0){for(int i=1;i<=r;i++)cout<<"0";return;}
    // cout<<"\n"<<r<<" ";
    // cout<<rem<<" ";
    // cout<<cal(341)-7-<<" "<<k<<" "<<r<<cal(r)<<"\n";
    //size=r-1
    //how to cal leaving thing?
    //use dp?
    //start statu is awful
    memset(dp,0,sizeof(dp));
    dp[1][rem][n+1]=1;
    //why i'm so weak /ll
    for(int i=1;i<=n;i++){
        for(int j=0;j<=rem;j++){
            for(int dis=0;dis<=n+1;dis++){
                //bool
                //n+1 equal to none
                if(!dp[i][j][dis])continue;
                int val=cal(dis);
                if(dis==n+1)val=0;
                if(j<val)continue;
                if(!dp[i+1][j-val][0])dp[i+1][j-val][0]=1,g[i+1][j-val][0]=make_pair(i,make_pair(j,dis));
                if(!dp[i+1][j][dis+1])dp[i+1][j][dis+1]=1,g[i+1][j][dis+1]=make_pair(i,make_pair(j,dis));
            }
            //how?
            //dp i j k is when position i and still have j ,and distance to last 1 is k
            //solution is card dp?
            //but what i'm dping?
            //dp i j is still have j and distance to last 1 is k
            // int val=cal(k);
            //i can use cal(k)
            //wow,it's amazing
            // dp[i-val][1]=min(dp[i-val][j],dp[i][j]);
            // if(dp[i-val][0]>dp[i][j])dp[i-val][0]=dp[i][j],g[i-val][0]=j;
            // if(dp[i][j+1]>dp[i][j])dp[i][j+1]=dp[i][j],g[i-val][0]=j;
            //now dp is done
            //how can i solve the ans?
            //plastic English
            //how to know the road?
            //we can use g to know where is it from
            //but 3-d dp is more easiler
        }
    }
    for(int i=1;i<=n;i++){
        for(int j=0;j<=rem;j++){
            for(int dis=0;dis<=n+1;dis++){
                cout<<g[i][j][dis].first<<" "<<g[i][j][dis].second.first<<" "<<g[i][j][dis].second.second<<" ";
            }cout<<"\n";
        }cout<<"\n\n";
    }
    int flag=0;
    pair<int,int>id;
    for(int i=1;i<=n;i++)for(int j=1;j<=n+1;j++)if(dp[i][0][j]){
        id=make_pair(i,j);
        break;
    }
    string ans;
    pair<int,pair<int,int> >cur;
    cur=make_pair(id.first,make_pair(0,id.second));
    while(cur!=make_pair((int)1,make_pair(rem,n+1))){
        if(id.second==0)ans+='1';
        else ans+='0';
        int x=cur.first;
        int y=cur.second.first;
        int z=cur.second.second;
        cur=g[x][y][z];
    }
    for(int i=1;i<=r;i++)cout<<"0";
    cout<<ans<<"\n";return;
}
signed main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    //I want to recall ,not ad-hoc
    //looks like dannyR search
    cin>>c>>t;
    if(c==4||c==5||c==6){while(t--)solve2();return 0;}
    else while(t--)solve();
}

/*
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
